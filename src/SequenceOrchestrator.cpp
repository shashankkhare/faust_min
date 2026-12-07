/*
 * Copyright (c) 2026 Shashank Khare
 * 
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 * 
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 * 
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

/**
 * @file SequenceOrchestrator.cpp
 * @brief Implementation file for SequenceOrchestrator
 * 
 * DESIGN: Acts as the 'Controller' in the Controller-Sink model. It manages the musical timeline (UML) and schedules events. It is synchronized with the hardware interrupt via the FaustMixer's pre-render callback.
 */

#include "SequenceOrchestrator.hpp"
#include "FaustMixer.hpp"
#include "UMLParser.hpp"
#include "InstrumentMapper.hpp"
#include "faust_min.h"
#include "FaustLog.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <sstream>
#if DEBUG_ORCHESTRATOR
#define TLOG(msg) do { \
    auto __now = std::chrono::steady_clock::now(); \
    auto __us = std::chrono::duration_cast<std::chrono::microseconds>(__now.time_since_epoch()).count(); \
    printf("[TIMESTAMP %ld] %s\n", __us, msg); fflush(stdout); \
} while(0)
#else
#define TLOG(msg) do {} while(0)
#endif

#include <faust/dsp/dsp.h>
#ifndef FAUST_DISABLE_INTERPRETER
#include <faust/dsp/interpreter-dsp.h>
#endif
#include <faust/gui/MapUI.h>
#include <algorithm>
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdio>
#include <cstring>
#include <chrono>
#ifndef _WIN32
#include <unistd.h>
#include <sys/stat.h>
#endif
#include <dirent.h>

#define DEBUG_ORCHESTRATOR 0

// Extremely fast, stateless deterministic hash to generate jitter for a given event index and instrument
inline long getDeterministicJitter(size_t eventIndex, int instID) {
    uint32_t hash = static_cast<uint32_t>(eventIndex ^ (instID << 8));
    hash = ((hash >> 16) ^ hash) * 0x45d9f3b;
    hash = ((hash >> 16) ^ hash) * 0x45d9f3b;
    hash = (hash >> 16) ^ hash;
    return static_cast<long>(hash % 961) - 480; // +/- 10ms at 48kHz
}

inline float getDeterministicVelocityJitter(size_t eventIndex, int instID) {
    uint32_t hash = static_cast<uint32_t>((eventIndex * 31) ^ (instID << 12));
    hash = ((hash >> 16) ^ hash) * 0x45d9f3b;
    hash = ((hash >> 16) ^ hash) * 0x45d9f3b;
    hash = (hash >> 16) ^ hash;
    // Map to [-0.05, 0.05] for +/- 5% jitter
    return (static_cast<float>(hash % 1001) / 1000.0f) * 0.10f - 0.05f;
}

SequenceOrchestrator::SequenceOrchestrator() {
}

SequenceOrchestrator::~SequenceOrchestrator() {
    stop();
    {
        std::lock_guard<std::mutex> lk(mPreRenderMutex);
        mPreRenderCancel.store(true, std::memory_order_release);
        mPreRenderRunning.store(false, std::memory_order_release);
        mHasPendingPreRender = false;
        mPendingPreRenderSeqs.clear();
    }
    mPreRenderCV.notify_all();
    if (mPreRenderThread.joinable()) {
        mPreRenderThread.join();
    }
    {
        std::lock_guard<std::mutex> lock(mStateMutex);
        mActiveSequences.clear();
    }
    // Release snapshot — shared_ptr ref count handles safe cleanup
    std::atomic_store(&mRenderSnapshot, std::shared_ptr<SnapshotVec>(nullptr));
}

void SequenceOrchestrator::setPreRenderMode(bool enabled) {
    mPreRenderMode.store(enabled, std::memory_order_release);
    if (enabled) {
        std::lock_guard<std::mutex> lk(mPreRenderMutex);
        if (!mPreRenderThread.joinable()) {
            mPreRenderRunning.store(true, std::memory_order_release);
            mPreRenderCancel.store(false, std::memory_order_release);
            mPreRenderThread = std::thread(&SequenceOrchestrator::preRenderLoop, this);
        }
    } else {
        cancelPreRender();
        std::lock_guard<std::mutex> lock(mStateMutex);
        for (auto& pair : mActiveSequences) {
            if (pair.second && pair.second->sequenceObj) {
                pair.second->sequenceObj->useCachedAudio.store(false, std::memory_order_release);
                pair.second->sequenceObj->cachePlaying.store(false, std::memory_order_release);
            }
        }
    }
    FM_LOGI("[Orchestrator] Pre-render mode set to %s", enabled ? "ON" : "OFF");
}


void SequenceOrchestrator::rebuildSnapshot() {
    // Must be called under mStateMutex from main thread only.
    auto next = std::make_shared<SnapshotVec>();
    next->reserve(mActiveSequences.size());
    for (auto& pair : mActiveSequences) {
        next->push_back(pair.second);
    }
    std::atomic_store(&mRenderSnapshot, next);
}

int SequenceOrchestrator::loadSequenceFromString(
    const std::string& usqContent,
    const std::string& fallbackPrefix,
    std::vector<std::string>* outLoadedNames
) {
    std::istringstream iss(usqContent);
    std::string line;
    std::string currentSeqBlock;
    bool inNotes = false;
    int subSeqIdx = 0;
    int loadedCount = 0;

    auto registerBlock = [&](const std::string& blockStr) {
        if (blockStr.empty()) return;
        std::string fallbackName = fallbackPrefix + "_" + std::to_string(subSeqIdx++);
        auto seq = std::make_shared<UMLSequence>(fallbackName, -1, blockStr);
        std::string regName = seq->name.empty() ? fallbackName : seq->name;
        if (addSequence(regName, seq) == 0) {
            if (outLoadedNames) outLoadedNames->push_back(regName);
            loadedCount++;
        }
    };

    while (std::getline(iss, line)) {
        bool isParam = false;
        std::string trimmed = line;
        auto firstPos = trimmed.find_first_not_of(" \t\r\n");
        if (firstPos != std::string::npos) {
            trimmed.erase(0, firstPos);
        } else {
            trimmed.clear();
        }
        if (!trimmed.empty() && trimmed.find("//") != 0) {
            if (trimmed.find(':') != std::string::npos) {
                isParam = true;
            } else {
                inNotes = true;
            }
        }

        if (isParam && inNotes) {
            registerBlock(currentSeqBlock);
            currentSeqBlock.clear();
            inNotes = false;
        }
        currentSeqBlock += line + "\n";
    }
    registerBlock(currentSeqBlock);
    return loadedCount;
}

int SequenceOrchestrator::loadSequence(
    const std::string& usqFilePath,
    std::vector<std::string>* outLoadedNames
) {
    std::string basePath = faust_min_get_asset_base_path() ? std::string(faust_min_get_asset_base_path()) : "";
    std::string fullPath = basePath.empty() ? usqFilePath : basePath + "/" + usqFilePath;

    std::ifstream infile(fullPath);
    if (!infile.is_open()) {
        infile.open(usqFilePath);
        if (!infile.is_open()) {
            FM_LOGE("[Orchestrator] Failed to open sequence file: %s", usqFilePath.c_str());
            return -1;
        }
    }

    std::stringstream buffer;
    buffer << infile.rdbuf();
    return loadSequenceFromString(buffer.str(), usqFilePath, outLoadedNames);
}

int SequenceOrchestrator::loadSong(const std::string& songDirectory) {
    std::string basePath = faust_min_get_asset_base_path() ? std::string(faust_min_get_asset_base_path()) : "";
    std::string fullDir = basePath.empty() ? songDirectory : basePath + "/" + songDirectory;
    DIR* dir = opendir(fullDir.c_str());
    if (!dir) {
        dir = opendir(songDirectory.c_str());
        if (!dir) {
            FM_LOGE("[Orchestrator] Failed to open song directory: %s", fullDir.c_str());
            return -1;
        }
        fullDir = songDirectory;
    }

    std::vector<std::string> usqFilePaths;
    std::vector<std::string> trkFilePaths;
    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        std::string filename = entry->d_name;
        if (filename.length() > 4 && filename.substr(filename.length() - 4) == ".usq") {
            usqFilePaths.push_back(fullDir + "/" + filename);
        } else if (filename.length() > 4 && filename.substr(filename.length() - 4) == ".trk") {
            trkFilePaths.push_back(fullDir + "/" + filename);
        }
    }
    closedir(dir);

    std::sort(usqFilePaths.begin(), usqFilePaths.end());
    std::sort(trkFilePaths.begin(), trkFilePaths.end());

    // Pass 1: Load all .usq sequences.
    std::vector<std::string> loadedSeqNames;
    for (const auto& usqPath : usqFilePaths) {
        loadSequence(usqPath, &loadedSeqNames);
    }

    {
        std::lock_guard<std::mutex> lock(mStateMutex);
        mSongRegistry[songDirectory] = loadedSeqNames;
    }

    // Pass 2: Load any .trk file(s) post-sequence loading.
    for (const auto& trkPath : trkFilePaths) {
        loadTrack(trkPath, songDirectory);
    }

    return static_cast<int>(loadedSeqNames.size());
}

std::shared_ptr<UMLSequence> SequenceOrchestrator::getSequence(const std::string& name) {
    std::lock_guard<std::mutex> lock(mStateMutex);
    auto it = mActiveSequences.find(name);
    if (it != mActiveSequences.end() && it->second) {
        return it->second->sequenceObj;
    }
    return nullptr;
}

int SequenceOrchestrator::loadTrack(const std::string& trkFilePath, const std::string& songKey) {
    std::string basePath = faust_min_get_asset_base_path() ? std::string(faust_min_get_asset_base_path()) : "";
    std::string fullPath = basePath.empty() ? trkFilePath : basePath + "/" + trkFilePath;

    std::ifstream infile(fullPath);
    if (!infile.is_open()) {
        infile.open(trkFilePath);
        if (!infile.is_open()) {
            FM_LOGE("[Orchestrator] Failed to open track file: %s", trkFilePath.c_str());
            return -1;
        }
    }

    std::stringstream buffer;
    buffer << infile.rdbuf();
    return loadTrackFromString(buffer.str(), songKey);
}

int SequenceOrchestrator::loadTrackFromString(const std::string& trkContent, const std::string& songKey) {
    auto trim = [](std::string s) {
        auto start = s.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) return std::string();
        auto end = s.find_last_not_of(" \t\r\n");
        return s.substr(start, end - start + 1);
    };
    auto toLower = [](std::string s) {
        std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return s;
    };
    auto splitFloats = [&](const std::string& val) {
        std::vector<float> out;
        std::stringstream ss(val);
        std::string item;
        while (std::getline(ss, item, ',')) {
            std::string t = trim(item);
            if (!t.empty()) {
                try { out.push_back(std::stof(t)); } catch (...) {}
            }
        }
        return out;
    };

    struct ParsedTrack {
        std::string name;
        float weight = 1.0f;
        bool hasReverb = false;
        float reverb = 0.0f;
        bool hasEcho = false;
        float echoSend = 0.0f, echoFeedback = 0.0f, echoDelay = 0.25f;
        bool hasEq = false;
        float eqBass = 0.0f, eqTreble = 0.0f;
        bool hasMid = false;
        float midDb = 0.0f, midFreq = 1000.0f, midQ = 1.0f;
        bool muted = false;
        std::vector<std::string> sequences;
    };

    bool hasFxReturn = false;
    float fxReturn = 1.0f;
    bool hasMasterGain = false;
    float masterGain = 1.0f;
    int finalWeightMode = 1; // DYNAMIC by default

    std::vector<ParsedTrack> tracks;
    ParsedTrack* currentTrack = nullptr;

    std::istringstream iss(trkContent);
    std::string rawLine;
    while (std::getline(iss, rawLine)) {
        // Strip inline comments
        auto commentPos = rawLine.find("//");
        if (commentPos != std::string::npos) {
            rawLine = rawLine.substr(0, commentPos);
        }
        std::string line = trim(rawLine);
        if (line.empty()) continue;

        auto colonPos = line.find(':');
        if (colonPos == std::string::npos) continue;

        std::string key = toLower(trim(line.substr(0, colonPos)));
        std::string val = trim(line.substr(colonPos + 1));

        if (key == "track") {
            tracks.emplace_back();
            currentTrack = &tracks.back();
            currentTrack->name = val;
        } else if (currentTrack == nullptr) {
            if (key == "fx_return" || key == "fxreturn") {
                try { fxReturn = std::stof(val); hasFxReturn = true; } catch (...) {}
            } else if (key == "master_gain" || key == "mastergain") {
                try { masterGain = std::stof(val); hasMasterGain = true; } catch (...) {}
            } else if (key == "weight_mode" || key == "weightmode") {
                std::string lv = toLower(val);
                if (lv == "static" || lv == "0") finalWeightMode = 0;
                else finalWeightMode = 1;
            }
        } else {
            if (key == "weight" || key == "volume") {
                try { currentTrack->weight = std::stof(val); } catch (...) {}
            } else if (key == "reverb" || key == "reverb_send") {
                try { currentTrack->reverb = std::stof(val); currentTrack->hasReverb = true; } catch (...) {}
            } else if (key == "echo") {
                auto vals = splitFloats(val);
                if (vals.size() >= 3) {
                    currentTrack->echoSend = vals[0];
                    currentTrack->echoFeedback = vals[1];
                    currentTrack->echoDelay = vals[2];
                    currentTrack->hasEcho = true;
                }
            } else if (key == "eq") {
                auto vals = splitFloats(val);
                if (vals.size() >= 2) {
                    currentTrack->eqBass = vals[0];
                    currentTrack->eqTreble = vals[1];
                    currentTrack->hasEq = true;
                }
            } else if (key == "mid") {
                auto vals = splitFloats(val);
                if (vals.size() >= 3) {
                    currentTrack->midDb = vals[0];
                    currentTrack->midFreq = vals[1];
                    currentTrack->midQ = vals[2];
                    currentTrack->hasMid = true;
                }
            } else if (key == "muted") {
                std::string lv = toLower(val);
                currentTrack->muted = (lv == "true" || lv == "1" || lv == "yes");
            } else if (key == "sequences" || key == "sequence") {
                std::stringstream ss(val);
                std::string item;
                while (std::getline(ss, item, ',')) {
                    std::string seqName = trim(item);
                    if (!seqName.empty()) {
                        currentTrack->sequences.push_back(seqName);
                    }
                }
            }
        }
    }

    FaustMixer& mixer = FaustMixer::getInstance();
    mixer.setWeightMode(0); // STATIC during track configuration

    std::vector<int> tracksToUnmute;
    std::vector<SongTrackBinding> bindings;

    for (const auto& pt : tracks) {
        int trackId = pt.name.empty() ? -1 : mixer.getTrackIdByName(pt.name);
        bool ownedTrack = false;
        if (trackId == -1) {
            trackId = mixer.addTrack(pt.weight, pt.name);
            ownedTrack = true;
        } else {
            mixer.setTrackWeight(trackId, pt.weight);
        }

        if (pt.hasReverb) {
            mixer.setTrackReverbSend(trackId, pt.reverb);
        }
        if (pt.hasEcho) {
            mixer.setTrackEcho(trackId, pt.echoSend, pt.echoFeedback, pt.echoDelay);
            mixer.setTrackBypassEcho(trackId, false);
        } else {
            mixer.setTrackBypassEcho(trackId, true);
        }
        if (pt.hasEq) {
            mixer.setTrackEQ(trackId, pt.eqBass, pt.eqTreble);
            mixer.setTrackBypassEQ(trackId, false);
        }
        if (pt.hasMid) {
            mixer.setTrackMid(trackId, pt.midDb, pt.midFreq, pt.midQ);
        }
        if (pt.muted) {
            mixer.muteTrack(trackId);
        } else {
            tracksToUnmute.push_back(trackId);
        }

        SongTrackBinding binding;
        binding.trackId = trackId;
        binding.ownedTrack = ownedTrack;

        for (const auto& seqName : pt.sequences) {
            auto seq = getSequence(seqName);
            if (!seq) {
                FM_LOGW("[Orchestrator] WARNING: loadTrack — sequence '%s' is not loaded (referenced by track '%s'); skipping.",
                        seqName.c_str(), pt.name.c_str());
                continue;
            }
            mixer.addSequenceToTrack(trackId, seq.get());
            binding.sequences.push_back(seq.get());
        }

        bindings.push_back(std::move(binding));
    }

    if (hasFxReturn) {
        mixer.setFXReturnWeight(fxReturn);
    }
    if (hasMasterGain) {
        mixer.setMasterGain(masterGain);
    }
    if (!tracksToUnmute.empty()) {
        mixer.unmuteTracks(tracksToUnmute.data(), static_cast<int>(tracksToUnmute.size()));
    }
    mixer.setWeightMode(finalWeightMode);

    if (!songKey.empty()) {
        std::lock_guard<std::mutex> lock(mStateMutex);
        auto& existing = mSongTrackRegistry[songKey];
        existing.insert(existing.end(), bindings.begin(), bindings.end());
    }

    FM_LOGI("[Orchestrator] loadTrack configured %zu track(s)", tracks.size());
    return static_cast<int>(tracks.size());
}

void SequenceOrchestrator::unloadSong(const std::string& songDirectory) {
    std::vector<SongTrackBinding> tracksToClean;
    {
        std::lock_guard<std::mutex> lock(mStateMutex);
        auto trkIt = mSongTrackRegistry.find(songDirectory);
        if (trkIt != mSongTrackRegistry.end()) {
            tracksToClean = std::move(trkIt->second);
            mSongTrackRegistry.erase(trkIt);
        }
    }

    // Detach sequences from FaustMixer before releasing sequence shared_ptrs.
    FaustMixer& mixer = FaustMixer::getInstance();
    for (const auto& b : tracksToClean) {
        for (UMLSequence* seqPtr : b.sequences) {
            mixer.removeSequenceFromTrack(b.trackId, seqPtr);
        }
        if (b.ownedTrack) {
            mixer.removeTrack(b.trackId);
        }
    }

    std::lock_guard<std::mutex> lock(mStateMutex);
    if (mSongRegistry.count(songDirectory)) {
        for (const auto& seqName : mSongRegistry[songDirectory]) {
            mActiveSequences.erase(seqName);
            // also remove from pending play if it's there
            mPendingPlay.erase(std::remove(mPendingPlay.begin(), mPendingPlay.end(), seqName), mPendingPlay.end());
        }
        mSongRegistry.erase(songDirectory);
    }
    rebuildSnapshot();
}

void SequenceOrchestrator::playSong(const std::string& songDirectory) {
    std::lock_guard<std::mutex> lock(mStateMutex);
    if (mSongRegistry.count(songDirectory)) {
        for (const auto& seqName : mSongRegistry[songDirectory]) {
            if (mActiveSequences.count(seqName)) {
                if (std::find(mPendingPlay.begin(), mPendingPlay.end(), seqName) == mPendingPlay.end()) {
                    if (mActiveSequences[seqName]->sequenceObj) {
                        mActiveSequences[seqName]->sequenceObj->prepare();
                    }
                    mPendingPlay.push_back(seqName);
                }
            }
        }
    }
}

void SequenceOrchestrator::stopSong(const std::string& songDirectory) {
    std::lock_guard<std::mutex> lock(mStateMutex);
    if (mSongRegistry.count(songDirectory)) {
        for (const auto& seqName : mSongRegistry[songDirectory]) {
            mPendingPlay.erase(std::remove(mPendingPlay.begin(), mPendingPlay.end(), seqName), mPendingPlay.end());
            if (mActiveSequences.count(seqName)) {
                mActiveSequences[seqName]->state = SequenceState::STOPPED;
                mActiveSequences[seqName]->playbackSampleIndex = 0;
            }
        }
    }
}

int SequenceOrchestrator::addSequence(const std::string& name, const std::shared_ptr<UMLSequence>& sequence) {
    if (!sequence || sequence->instrumentID == -1) {
        printf("[Native Error] Failed to add sequence '%s': Invalid Instrument ID\n", name.c_str());
        fflush(stdout);
        return -1;
    }

    std::lock_guard<std::mutex> lock(mStateMutex);

    if (mActiveSequences.count(name)) {
        printf("[Native Error] Failed to add sequence '%s': Name already exists\n", name.c_str());
        fflush(stdout);
        return -2;
    }

    printf("[Native] Adding Sequence Object: %s (InstID: %d)\n", name.c_str(), sequence->instrumentID);
    fflush(stdout);
    
    auto seqWrapper = std::make_shared<ActiveSequence>();
    seqWrapper->sequenceObj = sequence;
    seqWrapper->currentSample = 0;
    seqWrapper->nextEventIndex = 0;
    seqWrapper->isPlaying = false;
    
    mActiveSequences[name] = seqWrapper;

    if (name.length() > 4 && name.substr(name.length() - 4) == "_ext") {
        mPendingExtensions.push_back(name);
        printf("[Native] Sequence '%s' marked as extension. Awaiting linkage.\n", name.c_str());
    }
    
    // Ensure audio engine is armed and running (lazy init)
    // REMOVED: Hardware control should be explicit via FaustMixer class.
    
    // Registration with FaustMixer is now handled explicitly by the caller (Bridge/Dart)
    // to maintain strict decoupling between Orchestration and Rendering.
    
    rebuildSnapshot();
    return 0;
}

void SequenceOrchestrator::linkExtensions() {
    std::lock_guard<std::mutex> lock(mStateMutex);
    for (const auto& extName : mPendingExtensions) {
        if (!mActiveSequences.count(extName)) continue;
        
        std::string baseName = extName.substr(0, extName.length() - 4);
        if (mActiveSequences.count(baseName)) {
            auto baseSeq = mActiveSequences[baseName]->sequenceObj;
            auto extSeq = mActiveSequences[extName]->sequenceObj;
            
            extSeq->setFaustInstrument(baseSeq->getFaustInstrumentShared());
            printf("[Native] Linked extension '%s' to base sequence '%s' DSP instance.\n", extName.c_str(), baseName.c_str());
        } else {
            printf("[Native Error] Base sequence '%s' not found for extension '%s'.\n", baseName.c_str(), extName.c_str());
        }
    }
    mPendingExtensions.clear();
}

void SequenceOrchestrator::play(const std::string& name) {
    mIsPaused = false;
    std::lock_guard<std::mutex> lock(mStateMutex);
    if (mActiveSequences.count(name)) {
        printf("[Native] Starting Playback: %s\n", name.c_str());
        fflush(stdout);
        
        auto seqWrapper = mActiveSequences[name];
        if (seqWrapper && seqWrapper->sequenceObj) {
            seqWrapper->sequenceObj->prepare();
            auto inst = seqWrapper->sequenceObj->getFaustInstrument();
            if (inst) {
                // Initialize the instrument frequency immediately to the first note's frequency
                // to prevent high-pitched slides from the default 440Hz when starting.
                for (const auto& ev : seqWrapper->sequenceObj->events) {
                    if (ev.type == UMLEventType::NoteOn && ev.frequency > 0.0f) {
                        inst->setFrequencyImmediate(ev.frequency);
                        break;
                    }
                }
            }
        }

        mPendingPlay.push_back(name);
        if (mPreRenderMode.load(std::memory_order_acquire) && seqWrapper && seqWrapper->sequenceObj) {
            auto seqObj = seqWrapper->sequenceObj;
            if (seqObj->cacheDirty || !std::atomic_load(&seqObj->cachedPcm)) {
                seqObj->useCachedAudio.store(true, std::memory_order_release);
                seqObj->cachePlaying.store(false, std::memory_order_release);
                enqueuePreRenderLocked({seqObj});
            } else {
                seqObj->useCachedAudio.store(true, std::memory_order_release);
                seqObj->cacheReadPos.store(0, std::memory_order_release);
            }
        } else if (seqWrapper && seqWrapper->sequenceObj) {
            seqWrapper->sequenceObj->useCachedAudio.store(false, std::memory_order_release);
        }
        rebuildSnapshot();
    } else {
        printf("[Native] ERROR: Sequence not found: %s\n", name.c_str());
        fflush(stdout);
    }
}

void SequenceOrchestrator::playSequences(const std::vector<std::string>& names) {
    mIsPaused = false;
    std::lock_guard<std::mutex> lock(mStateMutex);
    const bool preRender = mPreRenderMode.load(std::memory_order_acquire);
    std::vector<std::shared_ptr<UMLSequence>> dirtySeqs;

    for (const auto& name : names) {
        if (mActiveSequences.count(name)) {
            printf("[Native] Starting Playback (Batch): %s\n", name.c_str());
            fflush(stdout);
            
            auto seqWrapper = mActiveSequences[name];
            if (seqWrapper && seqWrapper->sequenceObj) {
                auto seqObj = seqWrapper->sequenceObj;
                seqObj->prepare();
                auto inst = seqObj->getFaustInstrument();
                if (inst) {
                    for (const auto& ev : seqObj->events) {
                        if (ev.type == UMLEventType::NoteOn && ev.frequency > 0.0f) {
                            inst->setFrequencyImmediate(ev.frequency);
                            break;
                        }
                    }
                }
                if (preRender) {
                    seqObj->useCachedAudio.store(true, std::memory_order_release);
                    seqObj->cachePlaying.store(false, std::memory_order_release);
                    if (seqObj->cacheDirty || !std::atomic_load(&seqObj->cachedPcm)) {
                        dirtySeqs.push_back(seqObj);
                    } else {
                        seqObj->cacheReadPos.store(0, std::memory_order_release);
                    }
                } else {
                    seqObj->useCachedAudio.store(false, std::memory_order_release);
                }
            }

            mPendingPlay.push_back(name);
        } else {
            printf("[Native] ERROR: Sequence not found: %s\n", name.c_str());
            fflush(stdout);
        }
    }
    if (!dirtySeqs.empty()) {
        enqueuePreRenderLocked(dirtySeqs);
    }
    rebuildSnapshot();
}

void SequenceOrchestrator::clearSequences() {
    stop();
    {
        std::lock_guard<std::mutex> lock(mStateMutex);
        mActiveSequences.clear();
        rebuildSnapshot();
    }
    printf("[Native] Sequence Orchestrator cleared.\n");
    fflush(stdout);
}

void SequenceOrchestrator::clearSequence(const std::string& name) {
    stop();
    {
        std::lock_guard<std::mutex> lock(mStateMutex);
        mPendingPlay.erase(std::remove(mPendingPlay.begin(), mPendingPlay.end(), name), mPendingPlay.end());
        mPendingExtensions.erase(std::remove(mPendingExtensions.begin(), mPendingExtensions.end(), name), mPendingExtensions.end());
        mActiveSequences.erase(name);
        for (auto it = mSongRegistry.begin(); it != mSongRegistry.end();) {
            auto& seqs = it->second;
            seqs.erase(std::remove(seqs.begin(), seqs.end(), name), seqs.end());
            if (seqs.empty()) {
                it = mSongRegistry.erase(it);
            } else {
                ++it;
            }
        }
        rebuildSnapshot();
    }
    printf("[Native] Sequence cleared: %s\n", name.c_str());
    fflush(stdout);
}

void SequenceOrchestrator::stop() {
    mIsPaused = false;
    cancelPreRender();
    std::lock_guard<std::mutex> lock(mStateMutex);
    mPendingPlay.clear();
    for (auto& pair : mActiveSequences) {
        if (pair.second) {
            pair.second->isPlaying = false;
            if (pair.second->sequenceObj) {
                pair.second->sequenceObj->cachePlaying.store(false, std::memory_order_release);
                auto inst = pair.second->sequenceObj->getFaustInstrument();
                if (inst) inst->noteOff();
            }
        }
    }
}

void SequenceOrchestrator::pause() { 
    mIsPaused = true; 
    std::lock_guard<std::mutex> lock(mStateMutex);
    for (auto& pair : mActiveSequences) {
        if (pair.second && pair.second->sequenceObj) {
            pair.second->sequenceObj->cachePlaying.store(false, std::memory_order_release);
            auto inst = pair.second->sequenceObj->getFaustInstrument();
            if (inst) inst->noteOff();
        }
    }
}
void SequenceOrchestrator::resume() {
    mIsPaused = false;
    std::lock_guard<std::mutex> lock(mStateMutex);
    for (auto& pair : mActiveSequences) {
        if (pair.second && pair.second->isPlaying.load(std::memory_order_acquire) && pair.second->sequenceObj) {
            if (pair.second->sequenceObj->useCachedAudio.load(std::memory_order_acquire)) {
                pair.second->sequenceObj->cachePlaying.store(true, std::memory_order_release);
            }
        }
    }
}

void SequenceOrchestrator::seek(long sampleOffset) {
    std::lock_guard<std::mutex> lock(mStateMutex);
    mMasterSampleCount = sampleOffset;
    if (mMasterSampleCount < 0) mMasterSampleCount = 0;
    
    for (auto& pair : mActiveSequences) {
        auto seqWrapper = pair.second;
        if (seqWrapper && seqWrapper->sequenceObj) {
            long totalDur = seqWrapper->sequenceObj->totalDurationSamples;
            if (totalDur > 0) {
                seqWrapper->currentSample = mMasterSampleCount % totalDur;
                seqWrapper->sequenceObj->cacheReadPos.store(
                    static_cast<size_t>(seqWrapper->currentSample) * 2,
                    std::memory_order_release);
                seqWrapper->nextEventIndex = 0;
                auto& events = seqWrapper->sequenceObj->events;
                while (seqWrapper->nextEventIndex < events.size() && 
                       events[seqWrapper->nextEventIndex].sampleOffset <= seqWrapper->currentSample) {
                    seqWrapper->nextEventIndex++;
                }
            }
        }
    }
}

void SequenceOrchestrator::muteSequence(const std::string& name, bool mute) {
    std::lock_guard<std::mutex> lock(mStateMutex);
    if (mActiveSequences.count(name)) {
        mActiveSequences[name]->isMuted.store(mute);
        auto seq = mActiveSequences[name]->sequenceObj;
        if (seq) {
            seq->cacheMuted.store(mute, std::memory_order_release);
            auto* inst = seq->getFaustInstrument();
            if (inst) {
                inst->setMuted(mute);
            }
        }
        rebuildSnapshot();
        printf("[Native] Sequence '%s' mute state set to: %s\n", name.c_str(), mute ? "true" : "false");
        // Dump all mute states for debugging
        printf("[Native] --- All mute states ---\n");
        for (auto& pair : mActiveSequences) {
            auto seq = pair.second->sequenceObj;
            bool muted = false;
            if (seq) {
                auto* inst = seq->getFaustInstrument();
                if (inst) muted = inst->isMuted();
            }
            printf("[Native]   %s: %s\n", pair.first.c_str(), muted ? "MUTED" : "unmuted");
        }
        printf("[Native] ------------------------\n");
        fflush(stdout);
    }
}

void SequenceOrchestrator::setWeight(const std::string& name, float weight) {
    std::lock_guard<std::mutex> lock(mStateMutex);
    if (mActiveSequences.count(name) && mActiveSequences[name]->sequenceObj) {
        auto inst = mActiveSequences[name]->sequenceObj->getFaustInstrument();
        if (inst) inst->setParameter("gain", weight);
    }
}

void SequenceOrchestrator::setParameter(const std::string& name, const std::string& param, float value) {
    std::lock_guard<std::mutex> lock(mStateMutex);
    if (mActiveSequences.count(name) && mActiveSequences[name]->sequenceObj) {
        if (param == "bpm") {
            mActiveSequences[name]->sequenceObj->setBpm(value);
        } else if (param == "basefreq") {
            mActiveSequences[name]->sequenceObj->setBaseFrequency(value);
        } else {
            auto inst = mActiveSequences[name]->sequenceObj->getFaustInstrument();
            if (inst) inst->setParameter(param.c_str(), value);
        }
    }
}

int SequenceOrchestrator::updateTimeline(int numFrames) {
#if DEBUG_ORCHESTRATOR
    if (mIsPaused.load(std::memory_order_relaxed)) {
        static bool pausedWarned = false;
        if (!pausedWarned) { printf("[DEBUG_ORCHESTRATOR] updateTimeline: PAUSED\n"); fflush(stdout); pausedWarned = true; }
        return numFrames;
    }

    static int timelineCount = 0;
    if (++timelineCount % 500 == 0) {
        printf("[DEBUG_ORCHESTRATOR] updateTimeline #%d alive, masterSample=%ld\n", timelineCount, (long)mMasterSampleCount);
        fflush(stdout);
    }
#else
    if (mIsPaused.load(std::memory_order_relaxed)) return numFrames;
#endif

    // In SYNC mode, hold the entire timeline (and signal FaustMixer to hold
    // envelopes/live tracks) while dirty sequences are pre-rendering in the background.
    if (mPreRenderInProgress.load(std::memory_order_acquire) &&
        mSyncMode.load(std::memory_order_acquire)) {
        return 0;
    }

    // Check if any sequence is currently playing before adding new ones
    bool anyPlaying = false;
    auto snapshot = getRenderSnapshot();
    if (snapshot) {
        for (auto& seqWrapper : *snapshot) {
            if (seqWrapper->isPlaying.load(std::memory_order_acquire)) {
                anyPlaying = true;
                break;
            }
        }
    }

    if (!anyPlaying) {
        mMasterSampleCount = 0;
    }

    // 1. Process any pending play requests first
    std::vector<std::shared_ptr<ActiveSequence>> toStart;
    {
        std::lock_guard<std::mutex> lock(mStateMutex);
        if (!mPendingPlay.empty()) {
            TLOG("updateTimeline: processing pending play requests");
            for (const auto& name : mPendingPlay) {
                if (mActiveSequences.count(name)) {
                    toStart.push_back(mActiveSequences[name]);
                }
            }
            mPendingPlay.clear();
            rebuildSnapshot();
        }
    }

    for (auto& seqWrapper : toStart) {
        TLOG("updateTimeline: starting sequence, isPlaying=true");
        seqWrapper->isPlaying.store(true, std::memory_order_release);
        if (mMasterSampleCount == 0) {
            seqWrapper->currentSample = 0;
            seqWrapper->nextEventIndex = 0;
        } else {
            seqWrapper->currentSample = mMasterSampleCount % seqWrapper->sequenceObj->totalDurationSamples;
            seqWrapper->nextEventIndex = 0;
            auto& events = seqWrapper->sequenceObj->events;
            while (seqWrapper->nextEventIndex < events.size() && 
                   events[seqWrapper->nextEventIndex].sampleOffset < seqWrapper->currentSample) {
                seqWrapper->nextEventIndex++;
            }
        }
        if (seqWrapper->sequenceObj && seqWrapper->sequenceObj->useCachedAudio.load(std::memory_order_acquire)) {
            seqWrapper->sequenceObj->cacheReadPos.store(
                static_cast<size_t>(seqWrapper->currentSample) * 2,
                std::memory_order_release);
            seqWrapper->sequenceObj->cacheMuted.store(
                seqWrapper->isMuted.load(std::memory_order_acquire),
                std::memory_order_release);
            if (std::atomic_load(&seqWrapper->sequenceObj->cachedPcm)) {
                seqWrapper->sequenceObj->cachePlaying.store(true, std::memory_order_release);
            }
        }
    }
    
    // Reload snapshot to include the newly started sequences
    snapshot = getRenderSnapshot();
    if (!snapshot || snapshot->empty()) return numFrames;

    long maxSongSamples = 0;
    bool allLooping = mSongLooping.load(std::memory_order_relaxed);
    if (snapshot) {
        for (auto& seqWrapper : *snapshot) {
            if (seqWrapper->sequenceObj) {
                if (seqWrapper->sequenceObj->totalDurationSamples > maxSongSamples) {
                    maxSongSamples = seqWrapper->sequenceObj->totalDurationSamples;
                }
                if (!mSongLooping.load(std::memory_order_relaxed) && !seqWrapper->sequenceObj->loop) {
                    allLooping = false;
                }
            }
        }
    }

    if (mMasterSampleCount == 0 && anyPlaying) {
        notifyFinished("PLAY_START");
        if (mTickCallback) {
            mTickCallback(0, -1, "PLAY_START", mTickUserData);
        }
    }

    if (maxSongSamples > 0 && mMasterSampleCount + numFrames >= maxSongSamples) {
        if (!allLooping) {
#if DEBUG_ORCHESTRATOR
            printf("[DEBUG_ORCHESTRATOR] END OF SONG (non-looping). masterSample=%ld maxSamples=%ld\n",
                   (long)mMasterSampleCount, (long)maxSongSamples);
            fflush(stdout);
#endif
            // Reached the end of the song and not all sequences are looping. Stop playback.
            mMasterSampleCount = maxSongSamples;
            
            // Note off everything
            for (auto& seqWrapper : *snapshot) {
                if (seqWrapper->isPlaying.load(std::memory_order_acquire)) {
                    if (seqWrapper->sequenceObj) {
                        seqWrapper->sequenceObj->cachePlaying.store(false, std::memory_order_release);
                        auto inst = seqWrapper->sequenceObj->getFaustInstrument();
                        if (inst) inst->noteOff();
                    }
                    seqWrapper->isPlaying.store(false, std::memory_order_release);
                }
            }
            // Signal play end
            notifyFinished("PLAY_END");
            if (mTickCallback) {
                mTickCallback(maxSongSamples, -1, "PLAY_END", mTickUserData);
            }
            return numFrames;
        } else {
            // All sequences are looping! Synchronize reset to 0.
            mMasterSampleCount = 0;
            for (auto& seqWrapper : *snapshot) {
                if (seqWrapper->sequenceObj) {
                    seqWrapper->currentSample = 0;
                    seqWrapper->nextEventIndex = 0;
                    if (seqWrapper->sequenceObj->useCachedAudio.load(std::memory_order_acquire)) {
                        seqWrapper->sequenceObj->cacheReadPos.store(0, std::memory_order_release);
                    }
                    // Fire noteOffs to clear any lingering hung notes from the previous loop run
                    auto inst = seqWrapper->sequenceObj->getFaustInstrument();
                    if (inst) inst->noteOff();
                }
            }
            // Signal play end BEFORE play start!
            notifyFinished("PLAY_END");
            if (mTickCallback) {
                mTickCallback(maxSongSamples, -1, "PLAY_END", mTickUserData);
            }
#if DEBUG_ORCHESTRATOR
            printf("[DEBUG_ORCHESTRATOR] LOOP BOUNDARY. Resetting masterSample=0\n");
            fflush(stdout);
#endif
            TLOG("updateTimeline: Loop boundary reached. Fired PLAY_END and PLAY_START.");
            // Signal global loop restart
            notifyFinished("PLAY_START");
            if (mTickCallback) {
                mTickCallback(0, -1, "PLAY_START", mTickUserData);
            }
            // Continue processing from 0; we do not zero numFrames so time continues flowing
        }
    }

    for (auto& seqWrapper : *snapshot) {
        if (!seqWrapper->isPlaying.load(std::memory_order_acquire)) {
            continue;
        }
        auto seq = seqWrapper->sequenceObj;
        if (seq && seq->useCachedAudio.load(std::memory_order_acquire)) {
            // Audio is served from sequence's cachedPcm; advance currentSample
            // in lockstep so tick/note callbacks and finish/loop detection stay exact.
            seqWrapper->currentSample += numFrames;
            continue;
        }
        advanceSequence(seqWrapper, numFrames);
    }
    // Fire tick callback with playhead position + active raw note index
    if (mTickCallback) {
        snapshot = getRenderSnapshot();
        if (snapshot) {
            static bool firstTick = true;
            for (auto& seqWrapper : *snapshot) {
                if (seqWrapper->isPlaying.load(std::memory_order_acquire)) {
                    if (firstTick) {
                        TLOG("FIRST TICK fired - cursor starts moving");
                        firstTick = false;
                    }
                    auto seq = seqWrapper->sequenceObj;
                    int activeNote = -1;
                    if (seq && seq->bpm > 0.0) {
                        double samplesPerBeat = (60.0 / seq->bpm)
                                              * InstrumentMapper::DEFAULT_SAMPLE_RATE;
                        double currentBeat = static_cast<double>(seqWrapper->currentSample)
                                           / samplesPerBeat;
                        for (int i = 0; i < static_cast<int>(seq->rawNotes.size()); ++i) {
                            const auto& rn = seq->rawNotes[i];
                            if (currentBeat >= rn.startBeat &&
                                currentBeat < rn.startBeat + rn.durationBeats) {
                                activeNote = i;
                                break;
                            }
                        }
                    }
                    mTickCallback(
                        seqWrapper->currentSample,
                        activeNote,
                        seq ? seq->name.c_str() : "",
                        mTickUserData
                    );
                }
            }
        }
    }

    mMasterSampleCount += numFrames;
    return numFrames;
}

void SequenceOrchestrator::advanceSequence(std::shared_ptr<ActiveSequence> seqWrapper, int numFrames) {
    auto seq = seqWrapper->sequenceObj;
    if (!seq || seq->totalDurationSamples <= 0) return;

    long framesRemaining = numFrames;
    FaustInstrument* inst = seq->getFaustInstrument();
    if (!inst) return;

    auto& events = seq->events;

    while (framesRemaining > 0) {
        long framesToProcess = framesRemaining;

        while (seqWrapper->isPlaying && seqWrapper->nextEventIndex < events.size()) {
            auto& ev = events[seqWrapper->nextEventIndex];

            long effectiveOffset = ev.sampleOffset;
            if (mHumanize.load(std::memory_order_relaxed)) {
                effectiveOffset += getDeterministicJitter(seqWrapper->nextEventIndex, seqWrapper->sequenceObj->instrumentID);
            }

            if (effectiveOffset <= seqWrapper->currentSample + framesToProcess) {
                if (ev.type == UMLEventType::PhonemeOn) {
                    seqWrapper->currentPhoneme = ev.note;
                } else if (ev.type == UMLEventType::NoteOn) {
                    updateDSPParams(seqWrapper, ev.frequency, ev.velocity, ev.strikeVal, ev.note);
                    if (inst) {
                        float durationSec = static_cast<float>(ev.durationSamples) / inst->getSampleRate();

                        float baseVelocity = inst->getDefaultVelocity();
                        if (seqWrapper->sequenceObj->initialParams.count("velocity")) {
                            baseVelocity = seqWrapper->sequenceObj->initialParams["velocity"];
                        }

                        float dynamicVelocity;
                        if (ev.velocity >= 0.0f) {
                            dynamicVelocity = ev.velocity;
                        } else if (seqWrapper->sequenceObj->initialParams.count("velocity")) {
                            dynamicVelocity = baseVelocity;
                        } else {
                            float r = std::min(durationSec / 0.5f, 1.0f);
                            dynamicVelocity = baseVelocity + (1.0f - baseVelocity) * (1.0f - r);
                        }

                        if (mHumanize.load(std::memory_order_relaxed)) {
                            float vJitter = getDeterministicVelocityJitter(seqWrapper->nextEventIndex, seqWrapper->sequenceObj->instrumentID);
                            dynamicVelocity *= (1.0f + vJitter);
                            if (dynamicVelocity > 1.0f) dynamicVelocity = 1.0f;
                            if (dynamicVelocity < 0.0f) dynamicVelocity = 0.0f;
                        }

                        float baseGlide = inst->getDSPGlideParam();
                        if (seqWrapper->sequenceObj->initialParams.count("glide")) {
                            baseGlide = seqWrapper->sequenceObj->initialParams["glide"];
                        }

                        float tenPercentTime = durationSec * 0.10f;
                        float dynamicGlide = baseGlide;
                        if (dynamicGlide > tenPercentTime) {
                            dynamicGlide = tenPercentTime;
                        }

                        inst->setParamImmediate("glide", dynamicGlide, -1);
                        inst->setParamImmediate("vibrato", 0.0f);
                        inst->setParamImmediate("vibrato_depth", 0.0f);
                        inst->setParamImmediate("vibrato_rate", 0.0f);
                        if (seqWrapper->sequenceObj->initialParams.count("chikari_freq")) {
                            inst->setParamImmediate("chikari_freq", seqWrapper->sequenceObj->initialParams["chikari_freq"], -1);
                        }
                        if (seqWrapper->sequenceObj->initialParams.count("chikari_freq1")) {
                            inst->setParamImmediate("chikari_freq1", seqWrapper->sequenceObj->initialParams["chikari_freq1"], -1);
                        }
                        if (seqWrapper->sequenceObj->initialParams.count("chikari_freq2")) {
                            inst->setParamImmediate("chikari_freq2", seqWrapper->sequenceObj->initialParams["chikari_freq2"], -1);
                        }
                        if (seqWrapper->sequenceObj->initialParams.count("freq_right")) {
                            inst->setParamImmediate("freq_right", seqWrapper->sequenceObj->initialParams["freq_right"], -1);
                        }
                        if (seqWrapper->sequenceObj->initialParams.count("pressure")) {
                            inst->setParamImmediate("pressure", seqWrapper->sequenceObj->initialParams["pressure"], -1);
                        }
                        if (seqWrapper->sequenceObj->initialParams.count("reed_octaves")) {
                            inst->setParamImmediate("reed_octaves", seqWrapper->sequenceObj->initialParams["reed_octaves"], -1);
                        }
                        if (seqWrapper->sequenceObj->initialParams.count("jawari")) {
                            inst->setParamImmediate("jawari", seqWrapper->sequenceObj->initialParams["jawari"], -1);
                        } else if (seqWrapper->sequenceObj->baseFreq > 0 && seqWrapper->sequenceObj->instrumentID == 44) {
                            inst->setParamImmediate("freq_right", seqWrapper->sequenceObj->baseFreq * 1.5f, -1);
                        }
                        {
                            inst->noteOn(ev.frequency, dynamicVelocity, ev.strikeVal);
#if DEBUG_ORCHESTRATOR
                            printf("[DEBUG_ORCHESTRATOR] noteOn freq=%.2f vel=%.2f strike=%.1f seq=%s\n",
                                   ev.frequency, dynamicVelocity, ev.strikeVal, seqWrapper->sequenceObj->name.c_str());
                            fflush(stdout);
#endif
                        }
                    }
                } else if (ev.type == UMLEventType::NoteOff) {
                    if (inst) {
                        if (inst->isLegato()) {
                            inst->noteOff();
                        } else if (ev.frequency > 0.0f) {
                            inst->noteOffTargetFreq(ev.frequency);
                        } else {
                            inst->noteOff();
                        }
                    }
                } else if (ev.type == UMLEventType::FreqGlide) {
                    if (inst) {
                        float durSec = static_cast<float>(ev.durationSamples) / inst->getSampleRate();
                        if (ev.targetFrequency > 0.0f) inst->frequencyGlide(ev.targetFrequency, durSec, ev.strikeVal > 0.5f);
                    }
                } else if (ev.type == UMLEventType::VelGlide) {
                    if (inst) {
                        float durSec = static_cast<float>(ev.durationSamples) / inst->getSampleRate();
                        if (ev.targetVelocity >= 0.0f) inst->velocityGlide(ev.targetVelocity, durSec);
                    }
                } else if (ev.type == UMLEventType::VibratoOn) {
                    if (inst) {
                        float vMaster = 0.6f;
                        float vDepth = 0.03f;
                        float vRate = 5.5f;
                        if (seqWrapper->sequenceObj->initialParams.count("vibrato")) {
                            vMaster = seqWrapper->sequenceObj->initialParams["vibrato"];
                        }
                        if (seqWrapper->sequenceObj->initialParams.count("vibrato_depth")) {
                            vDepth = seqWrapper->sequenceObj->initialParams["vibrato_depth"];
                        }
                        if (seqWrapper->sequenceObj->initialParams.count("vibrato_rate")) {
                            vRate = seqWrapper->sequenceObj->initialParams["vibrato_rate"];
                        }

                        if (mHumanize.load(std::memory_order_relaxed)) {
                            float jitterOffset = ((float)rand() / RAND_MAX - 0.5f) * 0.05f;
                            vDepth += vDepth * jitterOffset;

                            float rateJitter = ((float)rand() / RAND_MAX - 0.5f) * 0.1f;
                            vRate += vRate * rateJitter;
                        }

                        inst->setParam("vibrato", vMaster);
                        inst->setParam("vibrato_depth", vDepth);
                        inst->setParam("vibrato_rate", vRate);
                    }
                } else if (ev.type == UMLEventType::PhonemeGlide) {
                    if (inst) {
                        seqWrapper->inPhonemeGlide = true;

                        std::string tNote = ev.targetNote;
                        if (UMLParser::vowelValues.count(tNote)) {
                            float val = UMLParser::vowelValues.at(tNote);
                            if (val == 0.0f) tNote = "aa";
                            else if (val == 1.0f) tNote = "ee";
                            else if (val == 2.0f) tNote = "ii";
                            else if (val == 3.0f) tNote = "oo";
                            else if (val == 4.0f) tNote = "uu";
                        }

                        seqWrapper->targetPhoneme = tNote;
                        seqWrapper->phonemeGlideSamples = ev.durationSamples;
                        seqWrapper->phonemeGlideSamplesElapsed = 0;

                        if (mVoiceMatrix.count({seqWrapper->currentPhoneme, seqWrapper->targetPhoneme})) {
                            seqWrapper->currentTransition = mVoiceMatrix[{seqWrapper->currentPhoneme, seqWrapper->targetPhoneme}];
                        } else if (mVoiceMatrix.count({tNote, "NONE"})) {
                            seqWrapper->currentTransition = mVoiceMatrix[{tNote, "NONE"}];
                            seqWrapper->currentTransition.bez_p1x = 0.33f;
                            seqWrapper->currentTransition.bez_p1y = 0.33f;
                            seqWrapper->currentTransition.bez_p2x = 0.66f;
                            seqWrapper->currentTransition.bez_p2y = 0.66f;
                        }

                        seqWrapper->startParams.clear();
                        for (const auto& kv : seqWrapper->currentTransition.targetParams) {
                            float val = inst->getParam(kv.first.c_str());
                            seqWrapper->startParams[kv.first] = val;
                        }
                    }
                }
                seqWrapper->nextEventIndex++;
            } else {
                break;
            }
        }

        if (seqWrapper->isPlaying && seqWrapper->inPhonemeGlide) {
            processPhonemeGlide(seqWrapper, framesToProcess);
        }

        seqWrapper->currentSample += framesToProcess;
        framesRemaining -= framesToProcess;
    }
}

void SequenceOrchestrator::cancelPreRender() {
    mPreRenderGen.fetch_add(1, std::memory_order_acq_rel);
    mPreRenderCancel.store(true, std::memory_order_release);
    std::lock_guard<std::mutex> lk(mPreRenderMutex);
    mHasPendingPreRender = false;
    mPendingPreRenderSeqs.clear();
}

void SequenceOrchestrator::enqueuePreRenderLocked(const std::vector<std::shared_ptr<UMLSequence>>& seqs) {
    if (seqs.empty()) return;
    const uint64_t gen = mPreRenderGen.fetch_add(1, std::memory_order_acq_rel) + 1;
    mPreRenderCancel.store(false, std::memory_order_release);
    mPreRenderInProgress.store(true, std::memory_order_release);
    {
        std::lock_guard<std::mutex> lk(mPreRenderMutex);
        if (!mPreRenderThread.joinable()) {
            mPreRenderRunning.store(true, std::memory_order_release);
            mPreRenderThread = std::thread(&SequenceOrchestrator::preRenderLoop, this);
        }
        mPendingPreRenderSeqs = seqs;
        mPendingPreRenderGen = gen;
        mHasPendingPreRender = true;
    }
    mPreRenderCV.notify_one();
}

bool SequenceOrchestrator::renderSingleSequenceOffline(
    std::shared_ptr<UMLSequence> seqObj,
    std::vector<float>& outPcm)
{
    outPcm.clear();
    if (!seqObj || seqObj->totalDurationSamples <= 0) return true;

    if (seqObj->isDirty) {
        seqObj->prepare();
    }
    FaustInstrument* inst = seqObj->getFaustInstrument();
    if (!inst) return true;

    const size_t totalFrames = static_cast<size_t>(seqObj->totalDurationSamples);
    outPcm.assign(totalFrames * 2, 0.0f);

    inst->clearVoices();

    auto tempSeq = std::make_shared<ActiveSequence>();
    tempSeq->sequenceObj = seqObj;
    tempSeq->isPlaying.store(true, std::memory_order_relaxed);
    tempSeq->currentSample = 0;
    tempSeq->nextEventIndex = 0;

    constexpr int kChunk = 512;
    float chunkBuf[kChunk * 2];

    size_t rendered = 0;
    while (rendered < totalFrames) {
        if (mPreRenderCancel.load(std::memory_order_acquire)) {
            inst->clearVoices();
            outPcm.clear();
            return false;
        }
        const int n = static_cast<int>(std::min<size_t>(kChunk, totalFrames - rendered));
        advanceSequence(tempSeq, n);
        std::memset(chunkBuf, 0, static_cast<size_t>(n) * 2 * sizeof(float));
        inst->processRealtimeStream(chunkBuf, n);
        std::memcpy(outPcm.data() + rendered * 2, chunkBuf, static_cast<size_t>(n) * 2 * sizeof(float));
        rendered += static_cast<size_t>(n);
    }

    inst->clearVoices();
    return !mPreRenderCancel.load(std::memory_order_acquire);
}

void SequenceOrchestrator::preRenderLoop() {
    while (true) {
        std::vector<std::shared_ptr<UMLSequence>> seqs;
        uint64_t gen = 0;
        {
            std::unique_lock<std::mutex> lk(mPreRenderMutex);
            mPreRenderCV.wait(lk, [this]() {
                return mHasPendingPreRender || !mPreRenderRunning.load(std::memory_order_acquire);
            });
            if (!mPreRenderRunning.load(std::memory_order_acquire)) break;
            seqs = std::move(mPendingPreRenderSeqs);
            gen = mPendingPreRenderGen;
            mHasPendingPreRender = false;
        }

        const bool isSync = mSyncMode.load(std::memory_order_acquire);
        auto t0 = std::chrono::steady_clock::now();
        bool cancelled = false;

        std::vector<std::pair<std::shared_ptr<UMLSequence>, std::shared_ptr<const std::vector<float>>>> batch;
        if (isSync) batch.reserve(seqs.size());

        for (auto& seqObj : seqs) {
            if (mPreRenderCancel.load(std::memory_order_acquire) ||
                mPreRenderGen.load(std::memory_order_acquire) != gen) {
                cancelled = true;
                break;
            }
            std::vector<float> pcm;
            if (!renderSingleSequenceOffline(seqObj, pcm) ||
                mPreRenderGen.load(std::memory_order_acquire) != gen) {
                cancelled = true;
                break;
            }
            auto pcmPtr = std::make_shared<const std::vector<float>>(std::move(pcm));
            if (isSync) {
                batch.emplace_back(seqObj, std::move(pcmPtr));
            } else {
                std::atomic_store(&seqObj->cachedPcm, pcmPtr);
                seqObj->cacheDirty = false;
                seqObj->cacheReadPos.store(0, std::memory_order_release);
                seqObj->cachePlaying.store(true, std::memory_order_release);
            }
        }

        if (!cancelled && isSync && mPreRenderGen.load(std::memory_order_acquire) == gen) {
            for (auto& entry : batch) {
                std::atomic_store(&entry.first->cachedPcm, entry.second);
                entry.first->cacheDirty = false;
                entry.first->cacheReadPos.store(0, std::memory_order_release);
            }
        }

        auto t1 = std::chrono::steady_clock::now();
        double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        FM_LOGI("[Orchestrator] Pre-rendered %zu sequences (%s) in %.0f ms%s",
                seqs.size(), isSync ? "SYNC" : "ASYNC", ms,
                cancelled ? " (cancelled)" : "");

        if (mPreRenderGen.load(std::memory_order_acquire) == gen) {
            mPreRenderInProgress.store(false, std::memory_order_release);
        }
    }
}

void SequenceOrchestrator::processBuffer(std::shared_ptr<ActiveSequence> seqWrapper, float* output, int numFrames) {
    // This is now a legacy stub if anyone still calls it directly
}

void SequenceOrchestrator::updateDSPParams(std::shared_ptr<ActiveSequence> seqWrapper, float freq, float vel, float strikeVal, const std::string& note) {
    if (!seqWrapper || !seqWrapper->sequenceObj) return;
    auto inst = seqWrapper->sequenceObj->getFaustInstrument();
    if (!inst) return;
    // freq, velocity, and strikeVal are handled per-voice inside FaustInstrument::noteOn
}

void SequenceOrchestrator::updateDSPParamsVoice(std::shared_ptr<ActiveSequence> seqWrapper, float freq, float vel, float vowelVal) {
    if (!seqWrapper || !seqWrapper->sequenceObj) return;
    auto inst = seqWrapper->sequenceObj->getFaustInstrument();
    if (!inst) return;

    if (vowelVal >= 0.0f) inst->setParam("vowel",  vowelVal);
}

void SequenceOrchestrator::enableDiagnostics(bool enable) {
    std::lock_guard<std::mutex> lock(mStateMutex);
    for (auto& pair : mActiveSequences) {
        if (pair.second && pair.second->sequenceObj) {
            auto inst = pair.second->sequenceObj->getFaustInstrument();
            if (inst) inst->enableDiagnostics(enable);
        }
    }
}

void SequenceOrchestrator::dumpInstrumentDiagnostics() {
    std::lock_guard<std::mutex> lock(mStateMutex);
    for (auto& pair : mActiveSequences) {
        if (pair.second && pair.second->sequenceObj) {
            auto inst = pair.second->sequenceObj->getFaustInstrument();
            if (inst) inst->dumpDiagnostics();
        }
    }
}

// 1D Bezier curve evaluator (we assume x and y are the same mapping since time is linear)
// For animation curves, usually x is time, y is progress.
// Here we map progress t (0 to 1) to y value directly.
float SequenceOrchestrator::cubicBezier(float t, float p0, float p1, float p2, float p3) {
    float u = 1.0f - t;
    float tt = t * t;
    float uu = u * u;
    float uuu = uu * u;
    float ttt = tt * t;

    float p = uuu * p0; 
    p += 3.0f * uu * t * p1; 
    p += 3.0f * u * tt * p2; 
    p += ttt * p3; 
    return p;
}

void SequenceOrchestrator::processPhonemeGlide(std::shared_ptr<ActiveSequence> seqWrapper, int framesToProcess) {
    if (!seqWrapper || seqWrapper->phonemeGlideSamples <= 0) return;
    
    seqWrapper->phonemeGlideSamplesElapsed += framesToProcess;
    
    float t = static_cast<float>(seqWrapper->phonemeGlideSamplesElapsed) / static_cast<float>(seqWrapper->phonemeGlideSamples);
    if (t > 1.0f) {
        t = 1.0f;
        seqWrapper->inPhonemeGlide = false;
        seqWrapper->currentPhoneme = seqWrapper->targetPhoneme;
    }
    
    // Evaluate Bezier progression
    float progress = cubicBezier(t, 0.0f, seqWrapper->currentTransition.bez_p1y, seqWrapper->currentTransition.bez_p2y, 1.0f);
    
    auto inst = seqWrapper->sequenceObj->getFaustInstrument();
    if (inst) {
        for (const auto& kv : seqWrapper->currentTransition.targetParams) {
            float startVal = seqWrapper->startParams[kv.first];
            float endVal = kv.second;
            float currentVal = startVal + progress * (endVal - startVal);
            inst->setParamImmediate(kv.first.c_str(), currentVal, -1);
        }
    }
}
