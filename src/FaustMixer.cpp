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
 * @file FaustMixer.cpp
 * @brief Implementation file for FaustMixer
 * 
 * DESIGN: Acts as the 'Sink' in the Controller-Sink model. It manages a persistent thread pool to render multiple Faust instruments in parallel. It is hardware-agnostic and provides a generic callback hook for timeline synchronization.
 */

#include "FaustMixer.hpp"
#include "UMLSequence.hpp"

#ifndef INTERP_LINEAR
#define INTERP_LINEAR 0
#endif
#ifndef INTERP_EXPONENTIAL
#define INTERP_EXPONENTIAL 1
#endif
#ifndef INTERP_S_CURVE
#define INTERP_S_CURVE 2
#endif

#include <faust/gui/MapUI.h>
#include <iostream>
#include <chrono>

#include "FaustLog.hpp"

#define TLOG(msg) do { \
    auto __now = std::chrono::steady_clock::now(); \
    auto __us = std::chrono::duration_cast<std::chrono::microseconds>(__now.time_since_epoch()).count(); \
    FM_LOG_ALWAYS("[TIMESTAMP %ld] %s\n", __us, msg); \
} while(0)

#define DEBUG_MIXER 0

// --- Cross-platform audio worker thread priority elevation ---
// Called once at the start of each worker thread before entering the loop.
//
// Android : SCHED_FIFO real-time scheduler (same as Oboe callback thread),
//           set one notch below the hardware callback so it can still
//           preempt our workers if needed.
// iOS/macOS: QOS_CLASS_USER_INTERACTIVE — safe on App Store, no entitlements
//           required. AudioWorkgroup (iOS 16+/macOS 12+) is the future
//           upgrade path for deadline-aware co-scheduling.
// Linux   : SCHED_FIFO — same as Android path, desktop only.
// Platform-specific includes for thread priority APIs
#if defined(__APPLE__)
#include <pthread.h>  // pthread_set_qos_class_self_np
#endif
#if defined(__linux__) || defined(__ANDROID__)
#include <pthread.h>
#include <sched.h>    // SCHED_FIFO, sched_get_priority_max
#include <sys/resource.h>
#include <unistd.h>
#endif
#if defined(__ANDROID__)
#include <dlfcn.h>    // Runtime ADPF (APerformanceHintManager) lookup for API 33+ without breaking minSdk 24
#endif
#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>  // SetThreadPriority
#endif

#if defined(__ANDROID__)
// Runtime-loaded Android ADPF (APerformanceHintManager) bindings.
// Safe no-op on Android < 13 (API < 33) or devices without PerformanceHint HAL.
namespace {
struct AdpfApi {
    using GetManagerFn = void* (*)();
    using CreateSessionFn = void* (*)(void*, const int32_t*, size_t, int64_t);
    using ReportDurationFn = int (*)(void*, int64_t);
    using CloseSessionFn = void (*)(void*);

    GetManagerFn getManager = nullptr;
    CreateSessionFn createSession = nullptr;
    ReportDurationFn reportDuration = nullptr;
    CloseSessionFn closeSession = nullptr;
    bool loaded = false;

    static const AdpfApi& get() {
        static AdpfApi api = []() {
            AdpfApi a;
            void* lib = dlopen("libandroid.so", RTLD_NOW | RTLD_LOCAL);
            if (!lib) return a;
            a.getManager = reinterpret_cast<GetManagerFn>(dlsym(lib, "APerformanceHint_getManager"));
            a.createSession = reinterpret_cast<CreateSessionFn>(dlsym(lib, "APerformanceHint_createSession"));
            a.reportDuration = reinterpret_cast<ReportDurationFn>(dlsym(lib, "APerformanceHint_reportActualWorkDuration"));
            a.closeSession = reinterpret_cast<CloseSessionFn>(dlsym(lib, "APerformanceHint_closeSession"));
            a.loaded = (a.getManager && a.createSession && a.reportDuration && a.closeSession);
            return a;
        }();
        return api;
    }
};
} // namespace

void FaustMixer::initAdpfSessionIfReady(int numFrames) {
    if (mAdpfInitAttempted.load(std::memory_order_acquire)) return;

    const int count = std::min(mWorkerCount, MAX_ADPF_WORKERS);
    for (int i = 0; i < count; ++i) {
        if (mWorkerTids[i].load(std::memory_order_acquire) <= 0) {
            return; // Wait until all worker threads have published their TIDs
        }
    }

    if (mAdpfInitAttempted.exchange(true, std::memory_order_acq_rel)) return;

    const auto& api = AdpfApi::get();
    if (!api.loaded) {
        FM_LOGI("[Mixer] ADPF unavailable on this Android API level (skipping)");
        return;
    }

    void* mgr = api.getManager();
    if (!mgr) {
        FM_LOGI("[Mixer] ADPF manager returned null (skipping)");
        return;
    }

    int32_t tids[MAX_ADPF_WORKERS + 1];
    size_t tidCount = 0;
    tids[tidCount++] = static_cast<int32_t>(gettid());
    for (int i = 0; i < count; ++i) {
        int32_t wt = mWorkerTids[i].load(std::memory_order_acquire);
        if (wt > 0) tids[tidCount++] = wt;
    }

    const double sr = (mSampleRate > 0.0f) ? static_cast<double>(mSampleRate) : 48000.0;
    int64_t targetNs = static_cast<int64_t>((static_cast<double>(numFrames) / sr) * 1e9 * 0.85);
    if (targetNs < 1000000LL) targetNs = 1000000LL; // >= 1ms safety floor

    mAdpfSession = api.createSession(mgr, tids, tidCount, targetNs);
    if (mAdpfSession) {
        FM_LOGI("[Mixer] ADPF session created: threads=%zu targetNs=%lld", tidCount, (long long)targetNs);
    } else {
        FM_LOGI("[Mixer] ADPF createSession returned null (non-fatal)");
    }
}

void FaustMixer::closeAdpfSession() {
    if (mAdpfSession) {
        const auto& api = AdpfApi::get();
        if (api.loaded) {
            api.closeSession(mAdpfSession);
        }
        mAdpfSession = nullptr;
    }
    mAdpfInitAttempted.store(false, std::memory_order_release);
    for (int i = 0; i < MAX_ADPF_WORKERS; ++i) {
        mWorkerTids[i].store(0, std::memory_order_release);
    }
}
#endif

// --- Cross-platform audio worker thread priority elevation ---
static void elevateWorkerThreadPriority() {
#if defined(__ANDROID__)
    // Elevate Android process priority to THREAD_PRIORITY_URGENT_AUDIO (-19)
    setpriority(PRIO_PROCESS, gettid(), -19);
    FM_LOGI("[Worker] Priority set to THREAD_PRIORITY_URGENT_AUDIO (-19)");

    struct sched_param sp;
    sp.sched_priority = sched_get_priority_max(SCHED_FIFO) - 1;
    if (pthread_setschedparam(pthread_self(), SCHED_FIFO, &sp) == 0) {
        FM_LOGI("[Worker] SCHED_FIFO real-time elevation succeeded");
    }
#elif defined(__APPLE__)
    pthread_set_qos_class_self_np(QOS_CLASS_USER_INTERACTIVE, 0);
#elif defined(__linux__)
    struct sched_param sp;
    sp.sched_priority = sched_get_priority_max(SCHED_FIFO) - 1;
    pthread_setschedparam(pthread_self(), SCHED_FIFO, &sp);
#elif defined(_WIN32) || defined(_WIN64)
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);
#endif
}

#if 0 // USE MINIAUDIO FOR ANDROID
#include <oboe/Oboe.h>
class MixerOboeCallback : public oboe::AudioStreamDataCallback {
public:
    void* mUserData = nullptr;
    oboe::DataCallbackResult onAudioReady(oboe::AudioStream* audioStream, void* audioData, int32_t numFrames) override {
        FaustMixer::hardwareCallback(audioData, (int)numFrames, mUserData);
        return oboe::DataCallbackResult::Continue;
    }
};
#else
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
void mixerMaCallback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount) {
    static bool printed = false;
    if (!printed) {
        printf("[Native Trace] miniaudio callback frameCount: %u\n", frameCount);
        fflush(stdout);
        printed = true;
    }
    FaustMixer::hardwareCallback(pOutput, (int)frameCount, pDevice->pUserData);
}

void mixerMaStopCallback(ma_device* pDevice) {
    printf("[ERROR] miniaudio DEVICE STOPPED!\n");
    fflush(stdout);
}
#endif



FaustMixer::FaustMixer() 
    : mSampleRate(48000.0f), 
      mStreamDevice(nullptr), mIsStreamActive(false),
      mMasterSampleTime(0), mMasterGain(0.95f), mLimiterGain(1.0f), mFXReturnWeight(1.0f), mScratchBuffer(nullptr), mMaxFrames(0),
      mReverbInL(nullptr), mReverbInR(nullptr), mReverbOutL(nullptr), mReverbOutR(nullptr),
      mIsHardwareStarted(false) { memset(mInstrumentBuffers, 0, sizeof(mInstrumentBuffers)); }

FaustMixer::~FaustMixer() {
    stop();
    close();
    if (mScratchBuffer) delete[] mScratchBuffer;
    if (mReverbInL) delete[] mReverbInL;
    if (mReverbInR) delete[] mReverbInR;
    if (mReverbOutL) delete[] mReverbOutL;
    if (mReverbOutR) delete[] mReverbOutR;
    for (int i = 0; i < MAX_INSTRUMENTS; i++) {
        if (mInstrumentBuffers[i]) delete[] mInstrumentBuffers[i];
        mInstrumentBuffers[i] = nullptr;
    }
}

void FaustMixer::setPerformanceProfile(int profile) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    if (profile != 0 && profile != 1) {
        FM_LOGI("[Mixer] setPerformanceProfile(%d) ignored: unsupported profile (expected 0=low_latency or 1=conservative)", profile);
        return;
    }
    mPerformanceProfile = profile;
    if (mIsHardwareStarted) {
        FM_LOGI("[Mixer] setPerformanceProfile(%s) ignored for active stream; will apply on next init()",
                mPerformanceProfile == 0 ? "low_latency" : "conservative");
    } else {
        FM_LOGI("[Mixer] Performance profile set to %s",
                mPerformanceProfile == 0 ? "low_latency" : "conservative");
    }
}

void FaustMixer::init(float sampleRate) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    if (mIsHardwareStarted) return;
    mSampleRate = sampleRate;

    // Pre-allocate thread pool intermediate buffers (Interleaved Stereo)
    for (int i = 0; i < MAX_INSTRUMENTS; i++) {
        if (!mInstrumentBuffers[i]) {
            mInstrumentBuffers[i] = new float[InstrumentMapper::MAX_FRAMES_PER_BUFFER * 2];
        }
    }

    if (!mMasterReverbDSP) {
        mMasterReverbDSP.reset(new FaustMasterReverbDSP());
        mMasterReverbDSP->init(static_cast<int>(mSampleRate));
    }

    // Tracks created before init() had no sample rate yet; arm their FX DSP now.
    for (auto& pair : mTracks) {
        auto& track = pair.second;
        if (!track->fxDSP) {
            track->fxDSP.reset(new FaustTrackFxDSP());
            track->fxDSP->init(static_cast<int>(mSampleRate));
            track->fxUI.reset(new MapUI());
            track->fxDSP->buildUserInterface(track->fxUI.get());
        }
    }

    if (!mWorkerRunning.load()) {
        int hwCores = static_cast<int>(std::thread::hardware_concurrency());
        mWorkerCount = std::max(4, hwCores - 2);
        startWorkers();
        FM_LOGI("[Mixer] persistent thread pool fully armed: %d workers", mWorkerCount);
    }

#if 0 // USE MINIAUDIO FOR ANDROID
    oboe::AudioStreamBuilder builder;
    static MixerOboeCallback cb;
    cb.mUserData = this;
    oboe::AudioStreamBuilder* b = &builder;
    b->setDirection(oboe::Direction::Output)
     ->setPerformanceMode(oboe::PerformanceMode::None)
     ->setUsage(oboe::Usage::Media)
     ->setFormat(oboe::AudioFormat::Float)
     ->setChannelCount(oboe::ChannelCount::Stereo)
     ->setChannelConversionAllowed(true)
     ->setSampleRate((int32_t)mSampleRate)
     ->setSampleRateConversionQuality(oboe::SampleRateConversionQuality::Medium)
     ->setAudioApi(oboe::AudioApi::AAudio)
     ->setBufferCapacityInFrames(8192)
     ->setDataCallback(&cb);
    oboe::AudioStream* stream = nullptr;
    if (builder.openStream(&stream) == oboe::Result::OK) {
        mStreamDevice = stream;
        mIsHardwareStarted = true;
        FM_LOGI("[Mixer] Oboe stream opened OK, SR=%d", (int)mSampleRate);
    } else {
        FM_LOGE("[Mixer] Oboe stream FAILED to open");
    }
#else
    ma_device_config config = ma_device_config_init(ma_device_type_playback);
    config.playback.format = ma_format_f32;
    config.playback.channels = 2;
    config.sampleRate = (ma_uint32)mSampleRate;
    config.periodSizeInMilliseconds = 40; // Replaces periodSizeInFrames to allow safe negotiation of a large buffer
    //config.periodSizeInFrames = 2048;
    //config.periods = 4;
    config.performanceProfile = (mPerformanceProfile == 0)
        ? ma_performance_profile_low_latency
        : ma_performance_profile_conservative;
    config.dataCallback = mixerMaCallback;
    config.stopCallback = mixerMaStopCallback;
    config.pUserData = this;

    ma_device* device = new ma_device();

    // iOS: the host app (audio_session plugin) owns the AVAudioSession. Build an
    // explicit miniaudio context that does NOT reconfigure the category (default
    // would be PlayAndRecord -> earpiece) and does NOT (de)activate the session,
    // so the live route/format is never swapped under the running AudioUnit.
    // The session must be configured + active by the host BEFORE mixer init.
    ma_context* deviceContext = nullptr;
#if defined(__APPLE__) && defined(TARGET_OS_IPHONE) && TARGET_OS_IPHONE
    {
        ma_context* ctx = new ma_context();
        ma_context_config ctxConfig = ma_context_config_init();
        ctxConfig.coreaudio.sessionCategory = ma_ios_session_category_none;
        ctxConfig.coreaudio.noAudioSessionActivate = MA_TRUE;
        ctxConfig.coreaudio.noAudioSessionDeactivate = MA_TRUE;
        if (ma_context_init(NULL, 0, &ctxConfig, ctx) == MA_SUCCESS) {
            deviceContext = ctx;
        } else {
            delete ctx;
        }
    }
#endif

    ma_result res = ma_device_init(deviceContext, &config, device);
    if (res == MA_SUCCESS) {
        mStreamDevice = device;
        mContext = deviceContext;
        mIsHardwareStarted = true;
        ma_backend backend = device->pContext ? device->pContext->backend : ma_backend_null;
        const char* profStr = (mPerformanceProfile == 0) ? "low_latency" : "conservative";
        if (backend == ma_backend_jack || backend == ma_backend_webaudio || backend == ma_backend_null) {
            FM_LOGI("[Mixer] performanceProfile=%s ignored: backend '%s' does not support latency profiles",
                    profStr, ma_get_backend_name(backend));
        } else {
            FM_LOGI("[Mixer] miniaudio initialized: backend=%s SR=%d profile=%s",
                    ma_get_backend_name(backend), config.sampleRate, profStr);
        }
    } else {
        delete device;
        if (deviceContext) {
            ma_context_uninit(deviceContext);
            delete deviceContext;
        }
        printf("[Native Trace] ERROR: Failed to init miniaudio (ma_result=%d). Entering Headless Mode.\n", res);
        mIsHardwareStarted = true; // Fallback to headless
    }
#endif
    fflush(stdout);
}

bool FaustMixer::start() {
    std::unique_lock<std::recursive_mutex> lock(mRegistryMutex);
    
    // Fallback lazy initialization if not already done
    if (!mIsHardwareStarted) {
        float rate = mSampleRate;
        lock.unlock();
        init(rate);
        lock.lock();
    }

    if (!mStreamDevice) {
        return false;
    }

    if (!mIsStreamActive) {
        mIsStreamActive = true;
        lock.unlock(); // Unlock before starting hardware to avoid deadlock with the callback thread!
#if 0 // USE MINIAUDIO FOR ANDROID
        oboe::AudioStream* stream = static_cast<oboe::AudioStream*>(mStreamDevice);
        auto result = stream->requestStart();
        FM_LOGI("[Mixer] requestStart result=%d", static_cast<int>(result));
#else
        ma_device* device = static_cast<ma_device*>(mStreamDevice);
        ma_device_start(device);
#endif
    }
    return true;
}

void FaustMixer::stop() {
    stopWorkers();

    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    if (!mIsHardwareStarted || !mStreamDevice) return;

#if 0 // USE MINIAUDIO FOR ANDROID
    oboe::AudioStream* stream = static_cast<oboe::AudioStream*>(mStreamDevice);
    if (mIsStreamActive) {
        stream->requestPause();
    }
    stream->close();
#else
    ma_device* device = static_cast<ma_device*>(mStreamDevice);
    if (mIsStreamActive) {
        ma_device_stop(device);
    }
    ma_device_uninit(device);
    delete device;
    if (mContext) {
        ma_context_uninit(static_cast<ma_context*>(mContext));
        delete static_cast<ma_context*>(mContext);
        mContext = nullptr;
    }
#endif
    mStreamDevice = nullptr;
    mIsStreamActive = false;
    mIsHardwareStarted = false;
#if defined(__ANDROID__)
    closeAdpfSession();
#endif
}

void FaustMixer::setPreRenderCallback(PreRenderCallback callback, void* userData) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    mPreRenderCallback = callback;
    mPreRenderUserData = userData;
    printf("[Native Trace] CALLBACK REGISTERED: Ptr=%p | UserData=%p\n", (void*)callback, userData);
    fflush(stdout);
}

void FaustMixer::setWaveformCallback(WaveformCallback callback, void* userData) {
    mWaveformCallback = callback;
    mWaveformUserData = userData;
}

void FaustMixer::close() {
    stop();
    stopWorkers();
    
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    if (mStreamDevice) {
#if 0 // USE MINIAUDIO FOR ANDROID
        oboe::AudioStream* stream = static_cast<oboe::AudioStream*>(mStreamDevice);
        stream->close();
#else
        ma_device* device = static_cast<ma_device*>(mStreamDevice);
        ma_device_uninit(device);
        delete device;
#endif
        mStreamDevice = nullptr;
    }
    if (mContext) {
        ma_context_uninit(static_cast<ma_context*>(mContext));
        delete static_cast<ma_context*>(mContext);
        mContext = nullptr;
    }
    mIsHardwareStarted = false;
}

void FaustMixer::startWorkers() {
    mWorkerRunning.store(true, std::memory_order_release);
    mWorkerThreads.resize(mWorkerCount);
    for (int i = 0; i < mWorkerCount; i++) {

        mWorkerThreads[i] = std::thread(&FaustMixer::workerLoop, this, i);
    }
}

void FaustMixer::stopWorkers() {
    {
        std::lock_guard<std::mutex> lk(mWorkMutex);
        mWorkerRunning.store(false, std::memory_order_release);
        mDispatchEpoch++; // bump so workers wake and see mWorkerRunning==false
    }
    mWorkCV.notify_all();
    for (auto& t : mWorkerThreads) {
        if (t.joinable()) t.join();
    }
    mWorkerThreads.clear();
}

/**
 * @brief Persistent worker thread loop.
 * 
 * Workers sleep on mWorkCV (0% CPU idle). The main audio thread wakes them
 * by bumping mDispatchEpoch and calling mWorkCV.notify_all(). When all work
 * is done the last worker signals mMainCV to unblock the audio callback.
 */
void FaustMixer::workerLoop(int workerID) {
    // Elevate this thread to audio-class priority on all supported platforms.
    // This minimises OS scheduler preemption from other apps during audio blocks.
    elevateWorkerThreadPriority();
#if defined(__ANDROID__)
    if (workerID >= 0 && workerID < MAX_ADPF_WORKERS) {
        mWorkerTids[workerID].store(static_cast<int32_t>(gettid()), std::memory_order_release);
    }
#endif

    uint64_t myEpoch = 0;
    static std::atomic<int> workDispatchCount{0};
    // Per-worker scratch buffer for parallel single-voice DSP computation (zero-alloc on hot path)
    std::vector<float> workerScratch(static_cast<size_t>(InstrumentMapper::MAX_FRAMES_PER_BUFFER) * 2, 0.0f);
    while (true) {
        // --- Sleep on condition variable until a new dispatch epoch arrives ---
        {
            std::unique_lock<std::mutex> lk(mWorkMutex);
            mWorkCV.wait(lk, [&] {
                return mDispatchEpoch != myEpoch || !mWorkerRunning.load(std::memory_order_relaxed);
            });
            if (!mWorkerRunning.load(std::memory_order_relaxed)) break;
            myEpoch = mDispatchEpoch;
        }

        // --- Steal and process work items ---
        int total = mWorkCount.load(std::memory_order_acquire);
        int idx;
        bool notifyMain = false;
        while ((idx = mWorkHead.fetch_add(1, std::memory_order_acq_rel)) < total) {
            WorkItem& item = mWorkQueue[idx];
            if (item.valid) {
                float* buf = mInstrumentBuffers[item.bufferSlot];
                if (item.voiceIndex >= 0 && item.inst) {
                    item.inst->renderSingleVoiceParallel(
                        item.voiceIndex, buf, workerScratch.data(), item.numFrames);
                } else {
                    std::fill(buf, buf + item.numFrames * 2, 0.0f);
                    if (item.seq) {
                        item.seq->renderBlock(buf, item.numFrames);
                    } else if (item.inst) {
                        item.inst->processRealtimeStream(buf, item.numFrames);
                    }
                }
            }
            if (mPendingTasks.fetch_sub(1, std::memory_order_acq_rel) == 1) {
                notifyMain = true;
            }
        }

        // --- Only the worker that finished the last task wakes the main audio thread & any teardown waiters ---
        if (notifyMain) {
            std::lock_guard<std::mutex> lk(mWorkMutex);
            mMainCV.notify_all();
        }
    }
}

void FaustMixer::waitForWorkersIdle() {
    if (!mWorkerRunning.load(std::memory_order_acquire)) return;
    std::unique_lock<std::mutex> lk(mWorkMutex);
    mMainCV.wait(lk, [this]() {
        return mPendingTasks.load(std::memory_order_acquire) == 0 ||
               !mWorkerRunning.load(std::memory_order_acquire);
    });
}

int FaustMixer::addTrack(float initialWeight, const std::string& name) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    int id = mNextTrackID++;
    mTracks[id] = std::make_shared<InstrumentTrack>();
    auto& track = mTracks[id];
    track->trackID = id;
    track->assignedWeight = initialWeight;
    track->dynamicWeight = initialWeight;
    if (!name.empty()) {
        mTrackNameToID[name] = id;
    }
    if (mSampleRate > 0.0f) {
        track->fxDSP.reset(new FaustTrackFxDSP());
        track->fxDSP->init(static_cast<int>(mSampleRate));
        track->fxUI.reset(new MapUI());
        track->fxDSP->buildUserInterface(track->fxUI.get());
    }
    recalculateWeights();
    FM_LOGI("[Mixer] Added Track ID: %d (name='%s') with Weight: %.2f", id, name.c_str(), initialWeight);
    return id;
}

int FaustMixer::getTrackIdByName(const std::string& name) {
    if (name.empty()) return -1;
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    auto it = mTrackNameToID.find(name);
    if (it != mTrackNameToID.end() && mTracks.count(it->second)) {
        return it->second;
    }
    return -1;
}

void FaustMixer::removeTrack(int trackID) {
    {
        std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
        mTracks.erase(trackID);
        for (auto it = mTrackNameToID.begin(); it != mTrackNameToID.end(); ) {
            if (it->second == trackID) {
                it = mTrackNameToID.erase(it);
            } else {
                ++it;
            }
        }
        recalculateWeights();
        FM_LOGI("[Mixer] Removed Track ID: %d", trackID);
    }
    waitForWorkersIdle();
}

void FaustMixer::addInstrumentToTrack(int trackID, FaustInstrument* inst, float instWeight) {
    if (!inst) return;
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    if (mTracks.count(trackID) && mTracks[trackID]->getType() == TrackType::INSTRUMENT) {
        auto* insts = static_cast<std::vector<TrackInstrument>*>(mTracks[trackID]->getSource());
        insts->push_back({inst, instWeight, 1.0f});
        recalculateWeights();
        FM_LOGI("[Mixer] Added Instrument ptr: %p to Track ID: %d with Weight: %.2f", (void*)inst, trackID, instWeight);
    }
}

void FaustMixer::removeInstrumentFromTrack(int trackID, FaustInstrument* inst) {
    if (!inst) return;
    {
        std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
        if (mTracks.count(trackID) && mTracks[trackID]->getType() == TrackType::INSTRUMENT) {
            auto* insts = static_cast<std::vector<TrackInstrument>*>(mTracks[trackID]->getSource());
            insts->erase(std::remove_if(insts->begin(), insts->end(),
                [inst](const TrackInstrument& ti) { return ti.instrument == inst; }), insts->end());
            recalculateWeights();
        }
    }
    waitForWorkersIdle();
}

void FaustMixer::addSequenceToTrack(int trackID, UMLSequence* seq) {
    if (!seq) return;
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    auto it = mTracks.find(trackID);
    if (it == mTracks.end() || !it->second || it->second->getType() != TrackType::INSTRUMENT) return;

    auto* itrack = static_cast<InstrumentTrack*>(it->second.get());
    if (std::find(itrack->sequences.begin(), itrack->sequences.end(), seq) == itrack->sequences.end()) {
        itrack->sequences.push_back(seq);
    }
    recalculateWeights();
    FM_LOGI("[Mixer] Added Sequence ptr: %p to Track ID: %d", (void*)seq, trackID);
}

void FaustMixer::removeSequenceFromTrack(int trackID, UMLSequence* seq) {
    if (!seq) return;
    {
        std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
        auto it = mTracks.find(trackID);
        if (it != mTracks.end() && it->second && it->second->getType() == TrackType::INSTRUMENT) {
            auto* itrack = static_cast<InstrumentTrack*>(it->second.get());
            itrack->sequences.erase(std::remove(itrack->sequences.begin(), itrack->sequences.end(), seq), itrack->sequences.end());
            recalculateWeights();
        }
    }
    waitForWorkersIdle();
}

void FaustMixer::clearAll() {
    {
        std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
        mTracks.clear();
        mTrackNameToID.clear();
        mNextTrackID = 1;
    }
    waitForWorkersIdle();
}

void FaustMixer::setTrackEnvelope(int trackID, const float* times, const float* values, const uint8_t* interpTypes, int numPoints) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    if (!mTracks.count(trackID)) return;
    auto& track = mTracks[trackID];
    track->envelopeStartSample = mMasterSampleTime;
    auto& env = track->envelope;
    env.clear();
    env.reserve(numPoints);
    for (int i = 0; i < numPoints; i++) {
        env.push_back({ times[i], values[i], interpTypes[i] });
    }
    mTracks[trackID]->fadeGain = env.empty() ? 1.0f : env[0].value;
}

void FaustMixer::processEnvelopes(long currentS) {
    for (auto& pair : mTracks) {
        auto& track = pair.second;
        auto& env = track->envelope;
        if (env.empty()) { track->fadeGain = 1.0f; continue; }

        float timeSec = (float)(currentS - track->envelopeStartSample) / mSampleRate;

        if ((int)env.size() == 1) { track->fadeGain = env[0].value; continue; }

        if (timeSec <= env[0].timeSec) {
            track->fadeGain = env[0].value;
            continue;
        }

        if (timeSec >= env.back().timeSec) {
            track->fadeGain = env.back().value;
            continue;
        }

        for (int j = 0; j < (int)env.size() - 1; j++) {
            const auto& p0 = env[j];
            const auto& p1 = env[j + 1];
            if (timeSec >= p0.timeSec && timeSec < p1.timeSec) {
                float span = p1.timeSec - p0.timeSec;
                float t = (span > 0.0f) ? (timeSec - p0.timeSec) / span : 0.0f;
                float v0 = p0.value;
                float v1 = p1.value;
                switch (p0.interpType) {
                    case INTERP_EXPONENTIAL: t = t * t; break;
                    case INTERP_S_CURVE: t = t * t * (3.0f - 2.0f * t); break;
                    default: break; // LINEAR
                }
                track->fadeGain = v0 + (v1 - v0) * t;
                break;
            }
        }
    }
}

void FaustMixer::setInstrumentWeight(FaustInstrument* inst, float weight) {
    if (!inst) return;
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    for (auto& [id, track] : mTracks) {
        if (track->getType() == TrackType::INSTRUMENT) {
            auto* insts = static_cast<std::vector<TrackInstrument>*>(track->getSource());
            for (auto& ti : *insts) {
                if (ti.instrument == inst) {
                    ti.instrumentWeight = weight;
                }
            }
        }
    }
    recalculateWeights();
}

void FaustMixer::setWeightMode(int mode) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    mWeightMode = (mode == 0) ? MixerWeightMode::STATIC_WEIGHTS : MixerWeightMode::DYNAMIC_WEIGHTS;
}

void FaustMixer::setTrackWeight(int trackID, float dynamicWeight) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    if (mTracks.count(trackID)) {
        float newWeight = std::max(0.0f, std::min(1.0f, dynamicWeight));
        
        if (mWeightMode == MixerWeightMode::DYNAMIC_WEIGHTS) {
            float sOthers = 0.0f;
            int numOthers = 0;
            for (auto& pair : mTracks) {
                if (pair.first != trackID && !pair.second->muted) {
                    sOthers += pair.second->dynamicWeight;
                    numOthers++;
                }
            }
            
            float sNew = std::max(0.0f, std::min(1.0f, 1.0f - newWeight));
            
            for (auto& pair : mTracks) {
                if (pair.first != trackID && !pair.second->muted) {
                    if (sOthers > 0.0f) {
                        pair.second->dynamicWeight = pair.second->dynamicWeight * (sNew / sOthers);
                    } else if (numOthers > 0) {
                        pair.second->dynamicWeight = sNew / static_cast<float>(numOthers);
                    }
                }
            }
        }
        
        mTracks[trackID]->dynamicWeight = newWeight;
        mTracks[trackID]->renderWeight = newWeight;
        recalculateWeights();
    }
}

float FaustMixer::getTrackWeight(int trackID) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    if (!mTracks.count(trackID)) return 0.0f;

    if (mWeightMode == MixerWeightMode::DYNAMIC_WEIGHTS) {
        float totalTrackWeight = 0.0f;
        for (auto& pair : mTracks) {
            if (!pair.second->muted) {
                totalTrackWeight += pair.second->dynamicWeight;
            }
        }
        float trackMultiplier = (totalTrackWeight > 0.0f) ? (1.0f / totalTrackWeight) : 1.0f;
        return mTracks[trackID]->dynamicWeight * trackMultiplier;
    }

    return mTracks[trackID]->dynamicWeight;
}

void FaustMixer::muteTrack(int trackID) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    if (mTracks.count(trackID)) {
        mTracks[trackID]->muted = true;
    }
}

void FaustMixer::unmuteTrack(int trackID) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    if (mTracks.count(trackID)) {
        mTracks[trackID]->muted = false;
    }
}

bool FaustMixer::isTrackMuted(int trackID) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    return mTracks.count(trackID) ? mTracks[trackID]->muted : false;
}

void FaustMixer::setTrackReverbSend(int trackID, float send) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    if (mTracks.count(trackID)) {
        mTracks[trackID]->reverbSend = std::max(0.0f, std::min(1.0f, send));
    }
}

void FaustMixer::setTrackEcho(int trackID, float send, float feedback, float delaySec) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    if (!mTracks.count(trackID)) return;
    auto& track = mTracks[trackID];
    if (!track->fxUI) return;
    track->fxUI->setParamValue("echo_mix", std::max(0.0f, std::min(1.0f, send)));
    track->fxUI->setParamValue("echo_feedback", std::max(0.0f, std::min(0.95f, feedback)));
    track->fxUI->setParamValue("echo_time", std::max(0.01f, std::min(1.0f, delaySec)));
}

void FaustMixer::setTrackEQ(int trackID, float bassDb, float trebleDb) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    if (!mTracks.count(trackID)) return;
    auto& track = mTracks[trackID];
    if (!track->fxUI) return;
    track->fxUI->setParamValue("bass_db", std::max(-18.0f, std::min(18.0f, bassDb)));
    track->fxUI->setParamValue("treble_db", std::max(-18.0f, std::min(18.0f, trebleDb)));
}

void FaustMixer::setTrackMid(int trackID, float midDb, float midFreq, float midQ) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    if (!mTracks.count(trackID)) return;
    auto& track = mTracks[trackID];
    if (!track->fxUI) return;
    track->fxUI->setParamValue("mid_db", std::max(-18.0f, std::min(18.0f, midDb)));
    track->fxUI->setParamValue("mid_freq", std::max(20.0f, std::min(20000.0f, midFreq)));
    track->fxUI->setParamValue("mid_q", std::max(0.1f, std::min(18.0f, midQ)));
}

void FaustMixer::setTrackBypassEQ(int trackID, bool bypass) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    if (!mTracks.count(trackID)) return;
    auto& track = mTracks[trackID];
    if (track->fxUI) track->fxUI->setParamValue("bypass_eq", bypass ? 1.0f : 0.0f);
}

void FaustMixer::setTrackBypassEcho(int trackID, bool bypass) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    if (!mTracks.count(trackID)) return;
    auto& track = mTracks[trackID];
    if (track->fxUI) track->fxUI->setParamValue("bypass_echo", bypass ? 1.0f : 0.0f);
}

void FaustMixer::setFXReturnWeight(float weight) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    mFXReturnWeight = weight;
}

void FaustMixer::masterFadeIn(float durationSeconds) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    mMasterGain = 0.0f;
    mMasterSweep.isActive = true;
    mMasterSweep.startGain = 0.0f;
    mMasterSweep.targetGain = 1.0f;
    mMasterSweep.startSample = mMasterSampleTime;
    mMasterSweep.durationSamples = static_cast<long>(durationSeconds * mSampleRate);
}

void FaustMixer::masterFadeOut(float durationSeconds) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    mMasterSweep.isActive = true;
    mMasterSweep.startGain = mMasterGain;
    mMasterSweep.targetGain = 0.0f;
    mMasterSweep.startSample = mMasterSampleTime;
    mMasterSweep.durationSamples = static_cast<long>(durationSeconds * mSampleRate);
}

void FaustMixer::setMasterGain(float gain) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    mMasterGain = gain;
    mMasterSweep.isActive = false;
}

void FaustMixer::mixRawSignals(int numTracks, const int* trackIDs, const float* trackGains, const float* const* channelInL, const float* const* channelInR, float* stereoOut, int numFrames) {}

void FaustMixer::recalculateWeights() {
    float totalTrackWeight = 0.0f;
    for (auto& pair : mTracks) {
        if (!pair.second->muted) {
            totalTrackWeight += pair.second->dynamicWeight;
        }
    }
    float trackMultiplier = 1.0f;
    if (mWeightMode == MixerWeightMode::DYNAMIC_WEIGHTS) {
        trackMultiplier = (totalTrackWeight > 0.0f) ? (1.0f / totalTrackWeight) : 1.0f;
    }

    for (auto& pair : mTracks) {
        float normalizedTrackWeight = pair.second->dynamicWeight * trackMultiplier;
        
        if (pair.second->getType() == TrackType::INSTRUMENT) { auto* insts = static_cast<std::vector<TrackInstrument>*>(pair.second->getSource()); for (auto& tInst : *insts) {
            // Ignored instrument weight entirely as requested. Raw summation hits the AGC!
            tInst.effectiveWeight = normalizedTrackWeight;
        }
        }
    }
}

inline float FaustMixer::computeAutoRecalibrationMultiplier() {
    float totalDynamicWeight = 0.0f;
    for (auto& pair : mTracks) {
        if (!pair.second->muted) {
            totalDynamicWeight += pair.second->dynamicWeight;
        }
    }
    return (totalDynamicWeight > 0.0f) ? (1.0f / totalDynamicWeight) : 1.0f;
}


inline void FaustMixer::enqueueInstrumentTrack(void* source, int numFrames, int& workCount, std::vector<int>& slotToTrackMap) {
    auto* instruments = static_cast<std::vector<TrackInstrument>*>(source);
    for (auto& tInst : *instruments) {
        if (workCount >= MAX_INSTRUMENTS) break;
        mWorkQueue[workCount] = WorkItem(tInst.instrument, workCount, numFrames, true);
        slotToTrackMap.push_back(workCount);
        workCount++;
    }
}

inline void FaustMixer::accumulateInstrumentWorkerResults(void* source, int trackID, int numFrames, int workCount, const std::vector<int>& slotToTrackMap) {
    // This is handled centrally in accumulateAllChannels for efficiency
}

inline void FaustMixer::accumulateFileTrack(void* source, float* renderBuf, int numFrames) {
    auto* ringBuffer = static_cast<AudioRingBuffer*>(source);
    ringBuffer->read(renderBuf, numFrames);
}

inline void FaustMixer::accumulateMemoryTrack(void* source, float* renderBuf, int numFrames) {
    auto* memTrack = static_cast<MemoryTrack*>(source);
    // Simple copy...
}

/**
 * @brief Renders all active mixer tracks into stereoOutput for one audio callback block.
 *
 * Central real-time rendering pipeline executed on the audio thread (inside onAudioReady)
 * after mPreRenderCallback (SequenceOrchestrator) has scheduled all events for this block.
 *
 * ARCHITECTURE — VOICE-LEVEL PARALLELISM:
 * ---------------------------------------
 * Previously, each instrument/sequence was dispatched as a single WorkItem. That created
 * a severe single-core critical-path bottleneck whenever a heavy polyphonic instrument
 * (e.g. Guzheng with 8 active arpeggio voices, or Piano/Guitar with 6 voices) ran all of
 * its voices serially on one worker thread while other worker threads finished monophonic
 * instruments and sat idle — causing underruns on throttled mobile background cores.
 *
 * Instead, this function distributes DSP work at the **individual voice** granularity
 * across the persistent worker thread pool (mWorkerThreads) with zero extra heap
 * allocations:
 *
 *   Phase 1 — Queueing & Voice-Level Splitting (Audio Thread):
 *     - Monophonic instruments (1 voice) and cached/pre-rendered UMLSequences become
 *       a single WorkItem each (voiceIndex == -1).
 *     - Live polyphonic instruments (canParallelizeVoices() == true, e.g. Guzheng 8,
 *       Piano 6, Guitar 6, Harmonium 6, Santoor 6, Tanpura 4, Bass 4) are split via
 *       tryEnqueueParallelInstrument():
 *         1. Reserves one `baseSlot` in the pre-allocated mInstrumentBuffers[MAX_INSTRUMENTS]
 *            pool and maps slotToTrackMap[baseSlot] = trackID.
 *         2. Calls beginParallelVoiceBlock() on the audio thread to drain any 1-sample
 *            queued parameter/note events, advance internal glides, and compute the
 *            bitmask of currently active (non-silent) voices.
 *         3. For each active voice bit `v`, reserves a contiguous `vSlot` with
 *            slotToTrackMap[vSlot] = -1 (excluded from direct track summing) and pushes
 *            a WorkItem(inst, vSlot, remaining, true, v) onto mWorkQueue.
 *         4. Records a ParallelInstGroup linking `baseSlot` to its voice slots.
 *     - If remaining slots/queue capacity cannot fit all voices of an instrument
 *       (MAX_INSTRUMENTS == 128), falls back cleanly to a single whole-instrument WorkItem.
 *
 *   Phase 2 — Lock-Free Worker Pool Dispatch (mWorkerThreads):
 *     - Bumps mDispatchEpoch and wakes all workers via mWorkCV.notify_all().
 *     - Workers dynamically steal WorkItems using atomic mWorkHead.fetch_add(1).
 *       Because every polyphonic voice is an independent item, an 8-voice Guzheng +
 *       3 monophonic instruments yields 11 fine-grained tasks balanced evenly across
 *       all cores instead of 1 heavy task + 3 light tasks.
 *     - For voice items (voiceIndex >= 0), each worker calls renderSingleVoiceParallel()
 *       using its own per-thread reusable workerScratch buffer. Each voice owns an
 *       independent Faust dsp* instance and strictly voice-indexed energy/silence state
 *       (mVoiceEnergies[v], mVoiceSilentBlocks[v]), so no locks are held during compute().
 *     - Audio thread waits on mMainCV until mPendingTasks reaches 0.
 *
 *   Phase 2b — Polyphonic Voice Reduction & Per-Instrument AGC (Audio Thread):
 *     - For each ParallelInstGroup, calls endParallelVoiceBlock(), which sums all
 *       rendered voice buffers into mInstrumentBuffers[baseSlot] + framesProcessed * 2,
 *       runs the instrument's single normalizeBuffer() AGC pass (bit-exact with serial
 *       rendering), updates elapsed note frames, and applies mIsMuted.
 *
 *   Phase 3 — Track Accumulation, Per-Track FX & Master Reverb (Audio Thread):
 *     - Sums every slot whose slotToTrackMap[slot] == trackID into track->renderBuf
 *       (automatically picking up each polyphonic instrument's combined baseSlot and
 *       skipping intermediate voice slots marked -1).
 *     - Applies trackWeight (renderWeight * balanceMultiplier * fadeGain), optional
 *       per-track EQ/Echo FX, and accumulates post-fader reverb sends into the master
 *       reverb bus (auto-gated after 25 silent blocks).
 *
 * THREAD-SAFETY INVARIANTS:
 *   - SequenceOrchestrator event scheduling runs synchronously before accumulateAllChannels()
 *     on the same audio thread, so no sequence events mutate voices during Phase 2.
 *   - Track/instrument teardown paths (removeTrack, unregisterInstrument) call
 *     waitForWorkersIdle() before freeing any FaustInstrument or UMLSequence.
 */
inline void FaustMixer::accumulateAllChannels(float* stereoOutput, int numFrames, float balanceMultiplier) {
    if (numFrames > mMaxFrames) {
        if (mScratchBuffer) delete[] mScratchBuffer;
        if (mReverbInL) delete[] mReverbInL;
        if (mReverbInR) delete[] mReverbInR;
        if (mReverbOutL) delete[] mReverbOutL;
        if (mReverbOutR) delete[] mReverbOutR;

        mMaxFrames = numFrames;
        mScratchBuffer = new float[mMaxFrames * 2]();
        mReverbInL = new float[mMaxFrames]();
        mReverbInR = new float[mMaxFrames]();
        mReverbOutL = new float[mMaxFrames]();
        mReverbOutR = new float[mMaxFrames]();
    }

    struct ParallelInstGroup {
        FaustInstrument* inst;
        int baseSlot;
        int framesProcessed;
        int remaining;
        int firstVoiceSlot;
        int voiceSlotCount;
    };

    int workCount = 0;
    int nextSlot = 0;
    std::vector<int> slotToTrackMap;
    slotToTrackMap.reserve(MAX_INSTRUMENTS);
    std::vector<ParallelInstGroup> parallelGroups;
    parallelGroups.reserve(16);

    auto tryEnqueueParallelInstrument = [&](FaustInstrument* inst, int trackID) -> bool {
        if (!inst || !inst->canParallelizeVoices()) return false;
        const int maxVoices = std::min(inst->getNumVoices(), 32);
        if (nextSlot + 1 + maxVoices > MAX_INSTRUMENTS || workCount + maxVoices > MAX_INSTRUMENTS) {
            return false;
        }

        int baseSlot = nextSlot++;
        slotToTrackMap.push_back(trackID);

        int framesProcessed = 0;
        int remaining = 0;
        uint32_t mask = inst->beginParallelVoiceBlock(
            mInstrumentBuffers[baseSlot], numFrames, framesProcessed, remaining);

        int firstVoiceSlot = nextSlot;
        int voiceSlotCount = 0;
        if (mask != 0 && remaining > 0) {
            for (int v = 0; v < maxVoices; ++v) {
                if (mask & (1u << v)) {
                    int vSlot = nextSlot++;
                    slotToTrackMap.push_back(-1); // combined into baseSlot in endParallelVoiceBlock
                    mWorkQueue[workCount++] = WorkItem(inst, vSlot, remaining, true, v);
                    voiceSlotCount++;
                }
            }
            parallelGroups.push_back({inst, baseSlot, framesProcessed, remaining, firstVoiceSlot, voiceSlotCount});
        }
        return true;
    };

    std::vector<std::shared_ptr<MixerTrack>> activeTracks;
    {
        std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
        activeTracks.reserve(mTracks.size());
        for (auto& pair : mTracks) {
            if (pair.second) {
                activeTracks.push_back(pair.second);
                MixerTrack* track = pair.second.get();
                
                if (track->muted) continue;
                
                if (track->getType() == TrackType::INSTRUMENT) {
                    auto* itrack = static_cast<InstrumentTrack*>(track);
                    for (auto& tInst : itrack->instruments) {
                        if (nextSlot >= MAX_INSTRUMENTS || workCount >= MAX_INSTRUMENTS) break;
                        if (tryEnqueueParallelInstrument(tInst.instrument, track->trackID)) {
                            continue;
                        }
                        int slot = nextSlot++;
                        mWorkQueue[workCount++] = WorkItem(tInst.instrument, slot, numFrames, true);
                        slotToTrackMap.push_back(track->trackID);
                    }
                    for (auto* seq : itrack->sequences) {
                        if (nextSlot >= MAX_INSTRUMENTS || workCount >= MAX_INSTRUMENTS) break;
                        if (!seq) continue;
                        const bool isLiveSeq = !seq->useCachedAudio.load(std::memory_order_acquire);
                        if (isLiveSeq && tryEnqueueParallelInstrument(seq->getFaustInstrument(), track->trackID)) {
                            continue;
                        }
                        int slot = nextSlot++;
                        mWorkQueue[workCount++] = WorkItem(seq, slot, numFrames, true);
                        slotToTrackMap.push_back(track->trackID);
                    }
                }
            }
        }
    }

    // 2. Dispatch Workers
    if (workCount > 0) {
        {
            std::lock_guard<std::mutex> lk(mWorkMutex);
            mWorkHead.store(0, std::memory_order_release);
            mWorkCount.store(workCount, std::memory_order_release);
            mPendingTasks.store(workCount, std::memory_order_release);
            mDispatchEpoch++;
        }
        mWorkCV.notify_all();
        {
            std::unique_lock<std::mutex> lk(mWorkMutex);
            mMainCV.wait(lk, [this]() {
                return mPendingTasks.load(std::memory_order_acquire) == 0;
            });
        }
    }

    // 2b. Combine parallel polyphonic voice outputs into each instrument's baseSlot & run AGC
    for (const auto& grp : parallelGroups) {
        grp.inst->endParallelVoiceBlock(
            mInstrumentBuffers[grp.baseSlot],
            &mInstrumentBuffers[grp.firstVoiceSlot],
            grp.voiceSlotCount,
            grp.framesProcessed,
            grp.remaining);
    }

    // 3. Accumulate everything safely
    bool anyReverbSend = false;
    for (auto& trackPtr : activeTracks) {
        MixerTrack* track = trackPtr.get();
        if (track->muted) continue;
        
        track->renderBuf.assign(numFrames * 2, 0.0f);
        
        if (track->getType() == TrackType::INSTRUMENT) {
            for (int slot = 0; slot < nextSlot; slot++) {
                if (slotToTrackMap[slot] == track->trackID) {
                    for (int i = 0; i < numFrames * 2; i++) {
                        track->renderBuf[i] += mInstrumentBuffers[slot][i];
                    }
                }
            }
        } else if (track->getType() == TrackType::FILE) {
            accumulateFileTrack(track->getSource(), track->renderBuf.data(), numFrames);
        } else if (track->getType() == TrackType::MEMORY) {
            accumulateMemoryTrack(track->getSource(), track->renderBuf.data(), numFrames);
        }

        // Apply weights and sum to master (mMasterGain is applied once in applyMasterGainAndLimiter)
        float trackWeight = track->renderWeight * balanceMultiplier * track->fadeGain;
        
        if (track->fxDSP && track->hasActiveFX()) {
            if (static_cast<int>(track->fxInL.size()) < numFrames) {
                track->fxInL.resize(numFrames);
                track->fxInR.resize(numFrames);
                track->fxOutL.resize(numFrames);
                track->fxOutR.resize(numFrames);
            }
            for (int i = 0; i < numFrames; i++) {
                track->fxInL[i] = track->renderBuf[i * 2] * trackWeight;
                track->fxInR[i] = track->renderBuf[i * 2 + 1] * trackWeight;
            }
            float* fxIn[2] = { track->fxInL.data(), track->fxInR.data() };
            float* fxOut[2] = { track->fxOutL.data(), track->fxOutR.data() };
            track->fxDSP->compute(numFrames, fxIn, fxOut);
                
            for (int i = 0; i < numFrames; i++) {
                stereoOutput[i * 2] += track->fxOutL[i];
                stereoOutput[i * 2 + 1] += track->fxOutR[i];
            }
            
            if (mMasterReverbDSP && track->reverbSend > 0.0f && mFXReturnWeight > 0.0f) {
                anyReverbSend = true;
                float sendVol = track->reverbSend;
                for (int i = 0; i < numFrames; i++) {
                    mReverbInL[i] += track->fxOutL[i] * sendVol;
                    mReverbInR[i] += track->fxOutR[i] * sendVol;
                }
            }
        } else {
            // Fast path (no active per-track EQ/Echo)
            for (int i = 0; i < numFrames * 2; i++) {
                stereoOutput[i] += track->renderBuf[i] * trackWeight;
            }
            if (mMasterReverbDSP && track->reverbSend > 0.0f && mFXReturnWeight > 0.0f) {
                anyReverbSend = true;
                float sendVol = trackWeight * track->reverbSend;
                for (int i = 0; i < numFrames; i++) {
                    mReverbInL[i] += track->renderBuf[i * 2] * sendVol;
                    mReverbInR[i] += track->renderBuf[i * 2 + 1] * sendVol;
                }
            }
        }
    }

    if (anyReverbSend) {
        mReverbIdleBlocks = 0;
    } else if (mReverbIdleBlocks < 25) {
        mReverbIdleBlocks++;
    }

    if (mMasterReverbDSP && mFXReturnWeight > 0.0f && (anyReverbSend || mReverbIdleBlocks < 25)) {
        float* revIn[2] = { mReverbInL, mReverbInR };
        float* revOut[2] = { mReverbOutL, mReverbOutR };
        mMasterReverbDSP->compute(numFrames, revIn, revOut);
            
        for (int i = 0; i < numFrames; i++) {
            stereoOutput[i * 2] += mReverbOutL[i] * mFXReturnWeight;
            stereoOutput[i * 2 + 1] += mReverbOutR[i] * mFXReturnWeight;
            mReverbInL[i] = 0.0f;
            mReverbInR[i] = 0.0f;
        }
    }
}
bool FaustMixer::setTrackPlaybackFile(int trackID, const char* wavPath) {
    if (!wavPath) return false;
    clearTrackPlaybackFile(trackID);
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    
    if (mTracks.count(trackID) == 0) return false;

    float oldWeight = mTracks[trackID]->assignedWeight;
    auto ft = std::make_shared<FileTrack>();
    ft->trackID = trackID;
    ft->assignedWeight = oldWeight;
    ft->dynamicWeight = oldWeight;

    if (mSampleRate > 0.0f) {
        ft->fxDSP.reset(new FaustTrackFxDSP());
        ft->fxDSP->init(static_cast<int>(mSampleRate));
        ft->fxUI.reset(new MapUI());
        ft->fxDSP->buildUserInterface(ft->fxUI.get());
    }

    ft->playbackRing.init(FM_IO_RING_CAPACITY_FRAMES);
    if (!ft->playbackRing.openFile(wavPath)) {
        return false;
    }

    mTracks[trackID] = std::move(ft);
    return true;
}

void FaustMixer::clearTrackPlaybackFile(int trackID) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    if (mTracks.count(trackID) == 0) return;
    
    if (mTracks[trackID]->getType() == TrackType::FILE) {
        float oldWeight = mTracks[trackID]->assignedWeight;
        mTracks[trackID] = std::make_shared<InstrumentTrack>();
        auto& t = mTracks[trackID];
        t->trackID = trackID;
        t->assignedWeight = oldWeight;
        t->dynamicWeight = oldWeight;

        if (mSampleRate > 0.0f) {
            t->fxDSP.reset(new FaustTrackFxDSP());
            t->fxDSP->init(static_cast<int>(mSampleRate));
            t->fxUI.reset(new MapUI());
            t->fxDSP->buildUserInterface(t->fxUI.get());
        }
    }
}

void FaustMixer::recordTracks(const char* baseDir) {} // Stub for demo
void FaustMixer::stopRecordingAllTracks() {} // Stub for demo
void FaustMixer::playRecordedTracks(const char* baseDir) {} // Stub for demo
void FaustMixer::resetTrackPlayback() {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    for (auto& pair : mTracks) {
        if (pair.second->getType() == TrackType::FILE) {
            auto* ring = static_cast<AudioRingBuffer*>(pair.second->getSource());
            ring->resetPlayback();
        }
    }
}
void FaustMixer::purgeAllTracks(const char* baseDir) {} // Stub for demo

void FaustMixer::ioThreadLoop() {
    while (mIORunning.load(std::memory_order_relaxed)) {
        std::vector<MixerTrack*> activeTracks;
        {
            std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
            activeTracks.reserve(mTracks.size());
            for (auto& pair : mTracks) {
                if (pair.second) activeTracks.push_back(pair.second.get());
            }
        }
        for (MixerTrack* track : activeTracks) {
            if (track->getType() == TrackType::FILE) {
                auto* ring = static_cast<AudioRingBuffer*>(track->getSource());
                ring->serviceIO();
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

float FaustMixer::getMasterSampleRate() const {
    return mSampleRate;
}

void FaustMixer::processMasterSweep(long currentS) {
    if (mMasterSweep.isActive) {
        long elapsed = currentS - mMasterSweep.startSample;
        if (elapsed >= mMasterSweep.durationSamples) {
            mMasterGain = mMasterSweep.targetGain;
            mMasterSweep.isActive = false;
        } else {
            float t = (float)elapsed / mMasterSweep.durationSamples;
            mMasterGain = mMasterSweep.startGain + t * (mMasterSweep.targetGain - mMasterSweep.startGain);
        }
    }
}

void FaustMixer::onAudioReady(float* stereoOutput, int numFrames) {
    if (!stereoOutput || numFrames <= 0) return;

#if defined(__ANDROID__)
    const auto adpfStart = std::chrono::steady_clock::now();
    if (!mAdpfInitAttempted.load(std::memory_order_acquire)) {
        initAdpfSessionIfReady(numFrames);
    }
#endif

    if (!mFirstCallbackFired.exchange(true)) {
        FM_LOGI("[Mixer] FIRST onAudioReady() CALLBACK FIRED - audio pipeline is live, frames=%d", numFrames);
    }

#if DEBUG_MIXER
    static int audioCbCount = 0;
    if (++audioCbCount % 1000 == 0) {
        printf("[DEBUG_MIXER] onAudioReady #%d alive\n", audioCbCount);
        fflush(stdout);
    }
#endif

    std::memset(stereoOutput, 0, sizeof(float) * numFrames * 2);

    int framesProcessed = 0;
    while (framesProcessed < numFrames) {
        int framesRemaining = numFrames - framesProcessed;
        int framesThisSubBlock = framesRemaining;

        // 1. Query Orchestrator for event boundaries
        if (mPreRenderCallback) {
            // We use the callback to find the next event offset within the remaining frames
            // In our system, the callback now handles both event dispatching and boundary detection.
            // For now, we'll keep it simple: the orchestrator will return the safe frames to render.
            // (Architecture note: we'll refine this interface further)
        }

        // 2. Perform the actual sub-block accumulation
        float* subOutput = stereoOutput + (framesProcessed * 2);
        
        std::unique_lock<std::recursive_mutex> lock(mRegistryMutex);

        // Tick the timeline first so that events are applied immediately before rendering.
        // If the controller returns 0 (e.g. SYNC mode waiting for sequence pre-render),
        // hold envelopes, live workers, and mMasterSampleTime on this block (outputting silence).
        if (mPreRenderCallback) {
            int readyFrames = mPreRenderCallback(framesThisSubBlock, mPreRenderUserData);
            if (readyFrames <= 0) {
                lock.unlock();
                break;
            }
        }

        processMasterSweep(mMasterSampleTime);
        processEnvelopes(mMasterSampleTime);

        float balanceMultiplier = computeAutoRecalibrationMultiplier();
        lock.unlock(); // Release before worker dispatch/wait so Dart calls don't stall audio
        accumulateAllChannels(subOutput, framesThisSubBlock, balanceMultiplier);

        mMasterSampleTime += framesThisSubBlock;
        framesProcessed += framesThisSubBlock;
    }

    applyMasterGainAndLimiter(stereoOutput, numFrames);



    // Fire waveform callback with RMS and peak of final output
    if (mWaveformCallback) {
        float sumSq = 0.0f;
        float peakVal = 0.0f;
        for (int i = 0; i < numFrames * 2; i++) {
            float s = stereoOutput[i];
            sumSq += s * s;
            float absS = fabsf(s);
            if (absS > peakVal) peakVal = absS;
        }
        float rms = sqrtf(sumSq / (numFrames * 2));
        mWaveformCallback(rms, peakVal, mWaveformUserData);
    }

#if defined(__ANDROID__)
    if (mAdpfSession) {
        const auto adpfEnd = std::chrono::steady_clock::now();
        const int64_t actualNs = std::chrono::duration_cast<std::chrono::nanoseconds>(adpfEnd - adpfStart).count();
        if (actualNs > 0) {
            AdpfApi::get().reportDuration(mAdpfSession, actualNs);
        }
    }
#endif
}

inline void FaustMixer::applyMasterGainAndLimiter(float* stereoOutput, int numFrames) {
    if (mMasterGain != 1.0f) {
        for (int i = 0; i < numFrames * 2; ++i) stereoOutput[i] *= mMasterGain;
    }
    
    applyMasterLimiter(stereoOutput, numFrames * 2);
}

inline void FaustMixer::applyMasterLimiter(float* buffer, int totalSamples) {
    for (int i = 0; i < totalSamples; ++i) {
        // Smooth mathematical soft-clipper to prevent digital clipping
        // and eliminate low-frequency envelope modulation distortion (crackling).
        if (buffer[i] != 0.0f) {
            buffer[i] = std::tanh(buffer[i]);
        }
    }
}


void FaustMixer::unmuteTracks(const int* trackIDs, int count) {
    std::lock_guard<std::recursive_mutex> lock(mRegistryMutex);
    for (int i = 0; i < count; i++) {
        int trackID = trackIDs[i];
        if (mTracks.count(trackID)) {
            mTracks[trackID]->muted = false;
        }
    }
}
