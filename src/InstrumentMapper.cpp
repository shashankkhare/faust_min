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
 * @file InstrumentMapper.cpp
 * @brief Implementation file for InstrumentMapper
 * 
 * DESIGN: Factory utility that maps UML instrument identifiers to concrete C++ classes. It ensures that the orchestrator can instantiate instruments without direct coupling.
 */

#include "InstrumentMapper.hpp"
#include "faust_min.h"

#include <algorithm>

constexpr float InstrumentMapper::DEFAULT_SAMPLE_RATE;
constexpr int InstrumentMapper::MAX_INSTRUMENTS;
constexpr int InstrumentMapper::MAX_FRAMES_PER_BUFFER;

std::string InstrumentMapper::getNameFromID(int id) {
    switch (id) {
        case 0:  return "dayan";
        case 1:  return "bayan";
        case 2:  return "kick";
        case 3:  return "snare";
        case 4:  return "hihat";
        case 5:  return "tom";
        case 6:  return "ride";
        case 7:  return "bell";
        case 8:  return "bowl";
        case 9:  return "sitar";
        case 10: return "flute";
        case 11: return "tanpura";
        case 12: return "piano";
        case 13: return "sax";
        case 14: return "cowbell";
        case 15: return "trumpet";
        case 16: return "shakuhachi";
        case 17: return "bansuri";
        case 18: return "violin";
        case 19: return "rainmaker";
        case 20: return "churchbell";
        case 21: return "acousticguitar";
        case 22: return "electricguitar";
        case 23: return "bass";
        case 24: return "cello";
        case 25: return "cricket";
        case 26: return "cuckoo";
        case 27: return "waterfall";
        case 28: return "djembe";
        case 29: return "marimba";
        case 30: return "conga";
        case 31: return "bongo";
        case 32: return "voice";
        case 33: return "shaker";
        case 34: return "seawave";
        case 35: return "chougong";
        case 36: return "lagnga";
        case 37: return "dholak";
        case 38: return "dhol";
        case 39: return "guzheng";
        case 40: return "erhu";
        case 41: return "wind";
        case 42: return "thunder";
        case 43: return "dagu";
        case 44: return "sarod";
        case 45: return "santoor";
        case 46: return "tumbi";
        case 47: return "tibetanbowl";
        case 48: return "ngachen";
        case 49: return "mridangam";
        case 50: return "ghatam";
        case 51: return "panflute";
        case 52: return "nativeamericanflute";
        case 53: return "dizi";
        case 54: return "harmonium";
        case 55: return "harmonica";
        case 56: return "dholak_bayan";
        case 57: return "dholak_dayan";
        case 58: return "ghungroo";
        case 59: return "benjo";
        case 60: return "whistle";
        case 61: return "clap";
        case 62: return "shehnai";
        case 63: return "mandolin";
        case 64: return "sarangi";
        case 65: return "ektara";
        case 66: return "manjira";
        case 67: return "kartal";
        default: return "dayan";
    }
}

int InstrumentMapper::getIDFromName(const std::string& name) {
    if (name.empty()) return -1;
    
    // Support direct numeric string checks
    if (std::all_of(name.begin(), name.end(), ::isdigit)) {
        return std::stoi(name);
    }

    std::string lowerName = name;
    std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);

    if (lowerName == "da" || lowerName == "dy" || lowerName == "dayan") return 0;
    if (lowerName == "ba" || lowerName == "bayan") return 1;
    if (lowerName == "kick") return 2;
    if (lowerName == "snare") return 3;
    if (lowerName == "hihat") return 4;
    if (lowerName == "tom") return 5;
    if (lowerName == "ride") return 6;
    if (lowerName == "be" || lowerName == "bell") return 7;
    if (lowerName == "bo" || lowerName == "bowl") return 8;
    if (lowerName == "si" || lowerName == "sitar") return 9;
    if (lowerName == "fl" || lowerName == "flute") return 10;
    if (lowerName == "ta" || lowerName == "tanpura") return 11;
    if (lowerName == "pi" || lowerName == "piano") return 12;
    if (lowerName == "sx" || lowerName == "sax") return 13;
    if (lowerName == "cb" || lowerName == "cowbell") return 14;
    if (lowerName == "tr" || lowerName == "trumpet") return 15;
    if (lowerName == "sh" || lowerName == "shakuhachi") return 16;
    if (lowerName == "bn" || lowerName == "bansuri") return 17;
    if (lowerName == "vi" || lowerName == "violin") return 18;
    if (lowerName == "rm" || lowerName == "rainmaker") return 19;
    if (lowerName == "ch" || lowerName == "churchbell") return 20;
    if (lowerName == "ag" || lowerName == "acousticguitar" || lowerName == "acoustic_guitar") return 21;
    if (lowerName == "eg" || lowerName == "electricguitar" || lowerName == "electric_guitar") return 22;
    if (lowerName == "bs" || lowerName == "bass" || lowerName == "bassguitar" || lowerName == "bass_guitar") return 23;
    if (lowerName == "ce" || lowerName == "cello") return 24;
    if (lowerName == "cr" || lowerName == "cricket") return 25;
    if (lowerName == "cu" || lowerName == "cuckoo") return 26;
    if (lowerName == "wf" || lowerName == "waterfall") return 27;
    if (lowerName == "dj" || lowerName == "djembe") return 28;
    if (lowerName == "ma" || lowerName == "marimba") return 29;
    if (lowerName == "cg" || lowerName == "conga") return 30;
    if (lowerName == "bg" || lowerName == "bongo" || lowerName == "bonga") return 31;
    if (lowerName == "vo" || lowerName == "voice" || lowerName == "vocals" || lowerName == "singing") return 32;
    if (lowerName == "sk" || lowerName == "shaker") return 33;
    if (lowerName == "sw" || lowerName == "seawave" || lowerName == "wave" || lowerName == "ocean") return 34;
    if (lowerName == "chougong" || lowerName == "chou_gong" || lowerName == "gong") return 35;
    if (lowerName == "ln" || lowerName == "lagnga" || lowerName == "lag_nga" || lowerName == "lag nga") return 36;
    if (lowerName == "dk" || lowerName == "dholak") return 37;
    if (lowerName == "dh" || lowerName == "dhol") return 38;
    if (lowerName == "tb" || lowerName == "tibetanbowl" || lowerName == "tibetan_bowl") return 47;
    if (lowerName == "nc" || lowerName == "ngachen" || lowerName == "nga_chen" || lowerName == "nga chen") return 48;
    if (lowerName == "gz" || lowerName == "guzheng" || lowerName == "gu_zheng") return 39;
    if (lowerName == "eh" || lowerName == "erhu" || lowerName == "er_hu") return 40;
    if (lowerName == "wd" || lowerName == "wind") return 41;
    if (lowerName == "th" || lowerName == "thunder") return 42;
    if (lowerName == "dg" || lowerName == "dagu" || lowerName == "da_gu") return 43;
    if (lowerName == "sr" || lowerName == "sarod") return 44;
    if (lowerName == "st" || lowerName == "santoor") return 45;
    if (lowerName == "tu" || lowerName == "tumbi") return 46;
    if (lowerName == "mg" || lowerName == "mridangam") return 49;
    if (lowerName == "gh" || lowerName == "ghatam") return 50;
    if (lowerName == "pf" || lowerName == "panflute" || lowerName == "pan_flute") return 51;
    if (lowerName == "nf" || lowerName == "naf" || lowerName == "nativeamericanflute" || lowerName == "native_american_flute") return 52;
    if (lowerName == "dz" || lowerName == "dizi") return 53;
    if (lowerName == "hm" || lowerName == "harmonium") return 54;
    if (lowerName == "ho" || lowerName == "harmonica" || lowerName == "mouthorgan" || lowerName == "mouth_organ") return 55;
    if (lowerName == "dkb" || lowerName == "dholak_bayan" || lowerName == "dholakbayan") return 56;
    if (lowerName == "dkd" || lowerName == "dholak_dayan" || lowerName == "dholakdayan") return 57;
    if (lowerName == "gh" || lowerName == "ghungroo" || lowerName == "ghungru") return 58;
    if (lowerName == "bj" || lowerName == "benjo" || lowerName == "indian_benjo" || lowerName == "indian_banjo" || lowerName == "bulbul_tarang") return 59;
    if (lowerName == "wh" || lowerName == "whistle" || lowerName == "whistling") return 60;
    if (lowerName == "cl" || lowerName == "clap" || lowerName == "handclap") return 61;
    if (lowerName == "sh" || lowerName == "shehnai" || lowerName == "shehnahi" || lowerName == "shenai") return 62;
    if (lowerName == "md" || lowerName == "mandolin") return 63;
    if (lowerName == "sr" || lowerName == "sarangi") return 64;
    if (lowerName == "ek" || lowerName == "ektara" || lowerName == "gopichand") return 65;
    if (lowerName == "mj" || lowerName == "manjira" || lowerName == "manjeera" || lowerName == "jalra") return 66;
    if (lowerName == "kt" || lowerName == "kartal" || lowerName == "khartal") return 67;

    return -1;
}

bool InstrumentMapper::isPercussionID(int id) {
    return isMembraneophone(id) || isIdiophone(id);
}

bool InstrumentMapper::isMembraneophone(int id) {
    return id == 0 || id == 1 || id == 2 || id == 3 || id == 5
        || id == 28 || id == 30 || id == 31 || id == 36 || id == 37 || id == 56 || id == 57 || id == 58
        || id == 38 || id == 43 || id == 48 || id == 49;
}

bool InstrumentMapper::isIdiophone(int id) {
    return id == 4 || id == 6 || id == 7 || id == 8 || id == 14
        || id == 20 || id == 29 || id == 33 || id == 35 || id == 47 || id == 50
        || id == 61 || id == 66 || id == 67;
}

int InstrumentMapper::getPolyphonyVoices(int id) {
    switch (id) {
        case 11: return 4; // Tanpura
        case 12: return 6; // Piano
        case 21: return 6; // Acoustic Guitar
        case 22: return 6; // Electric Guitar
        case 23: return 4; // Bass
        case 39: return 8; // Guzheng
        case 45: return 6; // Santoor
        case 54: return 6; // Harmonium
        case 55: return 4; // Harmonica (supports chords/double-stops & clean transitions)
        case 59: return 4; // Indian Benjo (supports fast runs & natural ring-out)
        case 63: return 6; // Mandolin (supports fast tremolo & chords)
        case 65: return 2; // Ektara (overlapping rhythmic drone plucks)
        default: return 1; // Monophonic by default
    }
}

bool InstrumentMapper::isSelfDecaying(int id) {
    // Plucked/struck polyphonic/drone instruments that suppress note-off between
    // consecutive strikes (self-decaying strings). Gate-sustained polyphonic
    // instruments like Piano (12) and Harmonium (54) MUST return false here so
    // each note receives its scheduled NoteOff instead of holding voices open.
    switch (id) {
        case 11: return true; // Tanpura — drone, 4 voices
        case 21: return true; // Acoustic Guitar
        case 22: return true; // Electric Guitar
        case 39: return true; // Guzheng
        case 44: return true; // Sarod — drone, let strings ring into next pluck
        case 45: return true; // Santoor — 100-string dulcimer, courses ring across bridges
        default: return false;
    }
}

bool InstrumentMapper::isLegato(int id) {
    // Sustained monophonic instruments: consecutive notes connect without
    // re-articulating the gate (no click between transitions).
    switch (id) {
        case 10: return true;  // Flute
        case 16: return true;  // Shakuhachi
        case 17: return true;  // Bansuri
        case 18: return true;  // Violin
        case 24: return true;  // Cello
        case 40: return true;  // Erhu
        case 51: return true;  // Panflute
        case 52: return true;  // Native American Flute
        case 53: return true;  // Dizi
        case 60: return true;  // Whistle
        case 62: return true;  // Shehnai
        case 64: return true;  // Sarangi
        default: return false;
    }
}

std::string InstrumentMapper::getInstrumentClass(int id) {
    if (id == 7 || id == 8 || id == 11 || id == 20 || id == 47) return "Drone";
    if (isPercussionID(id)) return "Percussion";
    if (id == 19 || id == 25 || id == 26 || id == 27 || id == 32 || id == 34 || id == 41 || id == 42) return "Ambience";
    return "Melody";
}

std::string InstrumentMapper::getInstrumentOrigin(int id) {
    // Indian
    if (id == 0 || id == 1 || id == 9 || id == 10 || id == 11 || id == 17 || id == 36 || id == 37 || id == 38 || id == 44 || id == 45 || id == 46 || id == 49 || id == 50 || id == 54 || id == 56 || id == 57 || id == 58 || id == 59 || id == 62 || id == 64 || id == 65 || id == 66 || id == 67) return "Indian";
    // Chinese / East Asian
    if (id == 35 || id == 39 || id == 40 || id == 43 || id == 53) return "Chinese";
    // Japanese
    if (id == 16) return "Japanese";
    // Tibetan
    if (id == 8 || id == 47 || id == 48) return "Tibetan";
    // Native American
    if (id == 51 || id == 52) return "Native American";
    // Arabic/African/Latin
    if (id == 28 || id == 30 || id == 31) return "World";
    // Ambience — no regional category
    if (id == 19 || id == 25 || id == 26 || id == 27 || id == 34 || id == 41 || id == 42) return "Ambience";
    
    // Default to Western for standard drum kit and orchestral/band instruments
    return "Western";
}

std::string InstrumentMapper::getDSPPathForID(int id, const std::string& assetBasePath) {
    // Shared base path is owned by FaustEngine (faust_min.cpp global).
    std::string effectiveBase = !assetBasePath.empty() ? assetBasePath
                               : (faust_min_get_asset_base_path() ? std::string(faust_min_get_asset_base_path()) : "");
    std::string base = effectiveBase.empty() ? DEFAULT_DSP_DIR : (effectiveBase + "/dsp/");
    switch (id) {
        case 0:  return base + "dayan.dsp";
        case 1:  return base + "bayan.dsp";
        case 2:  return base + "kick.dsp";
        case 3:  return base + "snare.dsp";
        case 4:  return base + "hihat.dsp";
        case 5:  return base + "tom.dsp";
        case 6:  return base + "ride.dsp";
        case 7:  return base + "bell.dsp";
        case 8:  return base + "bowl.dsp";
        case 9:  return base + "sitar.dsp";
        case 10: return base + "flute.dsp";
        case 11: return base + "tanpura.dsp";
        case 12: return base + "piano.dsp";
        case 13: return base + "sax.dsp";
        case 14: return base + "cowbell.dsp";
        case 15: return base + "trumpet.dsp";
        case 16: return base + "shakuhachi.dsp";
        case 17: return base + "bansuri.dsp";
        case 18: return base + "violin.dsp";
        case 19: return base + "rainmaker.dsp";
        case 20: return base + "churchbell.dsp";
        case 21: return base + "acoustic_guitar.dsp";
        case 22: return base + "electric_guitar.dsp";
        case 23: return base + "bass.dsp";
        case 24: return base + "cello.dsp";
        case 25: return base + "cricket.dsp";
        case 26: return base + "cuckoo.dsp";
        case 27: return base + "waterfall.dsp";
        case 28: return base + "djembe.dsp";
        case 29: return base + "marimba.dsp";
        case 30: return base + "conga.dsp";
        case 31: return base + "bongo.dsp";
        case 32: return base + "voice.dsp";
        case 33: return base + "shaker.dsp";
        case 34: return base + "seawave.dsp";
        case 35: return base + "chougong.dsp";
        case 36: return base + "lagnga.dsp";
        case 37: return base + "dholak.dsp";
        case 38: return base + "dhol.dsp";
        case 39: return base + "guzheng.dsp";
        case 40: return base + "erhu.dsp";
        case 41: return base + "wind.dsp";
        case 42: return base + "thunder.dsp";
        case 43: return base + "dagu.dsp";
        case 44: return base + "sarod.dsp";
        case 45: return base + "santoor.dsp";
        case 46: return base + "tumbi.dsp";
        case 47: return base + "tibetanbowl.dsp";
        case 48: return base + "ngachen.dsp";
        case 49: return base + "mridangam.dsp";
        case 50: return base + "ghatam.dsp";
        case 51: return base + "panflute.dsp";
        case 52: return base + "nativeamericanflute.dsp";
        case 53: return base + "dizi.dsp";
        case 54: return base + "harmonium.dsp";
        case 55: return base + "harmonica.dsp";
        case 56: return base + "dholak_bayan.dsp";
        case 57: return base + "dholak_dayan.dsp";
        case 58: return base + "ghungroo.dsp";
        case 59: return base + "benjo.dsp";
        case 60: return base + "whistle.dsp";
        case 61: return base + "clap.dsp";
        case 62: return base + "shehnai.dsp";
        case 63: return base + "mandolin.dsp";
        case 64: return base + "sarangi.dsp";
        case 65: return base + "ektara.dsp";
        case 66: return base + "manjira.dsp";
        case 67: return base + "kartal.dsp";
        default: return base + "dayan.dsp";
    }
}

float InstrumentMapper::getMeasureStart(int id) {
    switch (id) {
        case 0:  return 0.050f; // Dayan — Tun rings ~1.75s
        case 1:  return 0.050f; // Bayan — Open ring ~1.5s
        case 2:  return 0.030f; // Kick — Fast decay
        case 3:  return 0.005f; // Snare — Shell 100ms + wires 400ms
        case 4:  return 0.020f; // HiHat — Closed 60-250ms
        case 5:  return 0.030f; // Tom — Default 0.5s decay
        case 6:  return 0.050f; // Ride — Ping 41ms + shimmer 450ms
        case 7:  return 0.200f; // Bell — ring_time default 2.0s
        case 8:  return 0.200f; // Bowl — 5-15s ring
        case 9:  return 0.020f; // Sitar — 5s sustain
        case 10: return 0.050f; // Flute — 30ms release
        case 11: return 0.200f; // Tanpura — 36s sustain
        case 12: return 0.020f; // Piano — 0.5-2s released
        case 13: return 0.100f; // Sax — 200ms release
        case 14: return 0.020f; // Cowbell — 300ms decay
        case 15: return 0.100f; // Trumpet — 200ms release
        case 16: return 0.050f; // Shakuhachi — 30ms release
        case 17: return 0.050f; // Bansuri — 40ms release
        case 18: return 0.050f; // Violin — 30ms release
        case 19: return 3.000f; // Rainmaker — 5s attack
        case 20: return 0.200f; // ChurchBell — 10s hum T60
        case 21: return 0.020f; // AcGuitar — 2-6s sustain
        case 22: return 0.020f; // ElGuitar — 2-5s sustain
        case 23: return 0.020f; // Bass — 1-3s sustain
        case 24: return 0.050f; // Cello — 30ms release
        case 25: return 0.050f; // Cricket — 133ms chirp
        case 26: return 0.050f; // Cuckoo — 700ms call
        case 27: return 3.000f; // Waterfall — Continuous, slow LFO
        case 28: return 0.050f; // Djembe — 0.3-1.5s ring
        case 29: return 0.030f; // Marimba — Fast body
        case 30: return 0.050f; // Conga — 75ms-500ms
        case 31: return 0.020f; // Bongo — 20-200ms
        case 32: return 0.100f; // Voice — 60ms release
        case 33: return 0.020f; // Shaker — 60ms body
        case 34: return 3.000f; // Seawave — 2s attack
        case 35: return 0.100f; // ChouGong — 1.5s bloom
        case 36: return 0.100f; // LagNga — 0.85s T60
        case 37: return 0.050f; // Dholak — Bass 0.9s
        case 38: return 0.050f; // Dhol — Bass 1.4s
        case 39: return 0.020f; // Guzheng — 3-10s sustain
        case 40: return 0.100f; // Erhu — 300ms ADSR release
        case 41: return 3.000f; // Wind — 1s fade, continuous
        case 42: return 0.100f; // Thunder — 4.5s rumble
        case 43: return 0.050f; // Dagu — 100-500ms ring
        case 44: return 0.020f; // Sarod — 2.3-4.0s freq-dep
        case 45: return 0.020f; // Santoor — 2-5s sustain
        case 46: return 0.020f; // Tumbi — 5-10s sustain
        case 47: return 0.200f; // TibetanBowl — 8-20s ring
        case 48: return 0.100f; // Ngachen — 3.5s T60
        case 49: return 0.050f; // Mridangam — 2.45s max T60
        case 50: return 0.050f; // Ghatam — Shell 800ms
        case 51: return 0.050f; // PanFlute — 40ms release
        case 52: return 0.050f; // NAF — 40ms release
        case 53: return 0.050f; // Dizi — 80ms burst release
        case 54: return 0.100f; // Harmonium — 200ms ASR release
        case 55: return 0.050f; // Harmonica — 90ms ASR release
        case 56: return 0.050f; // Dholak Bayan — 0.78s bass + meend
        case 57: return 0.040f; // Dholak Dayan — 0.34s crisp treble
        case 58: return 0.030f; // Ghungroo — 0.15s metallic shimmer
        case 59: return 0.040f; // Indian Benjo — snappy plucked steel strings
        case 60: return 0.400f; // Whistle — sustained breathy tone
        case 61: return 0.040f; // Clap — short percussive burst + echo
        case 62: return 0.450f; // Shehnai — sustained quadruple-reed wind
        case 63: return 0.040f; // Mandolin — plucked double-course strings
        case 64: return 0.500f; // Sarangi — sustained bowed gut string + taraf
        case 65: return 0.040f; // Ektara — plucked gourd folk lute
        case 66: return 0.030f; // Manjira — ringing bronze hand cymbals
        case 67: return 0.030f; // Kartal — wood clapper + brass jingles
        default: return 0.020f;
    }
}

float InstrumentMapper::getMeasureDuration(int id) {
    switch (id) {
        case 0:  return 0.800f; // Dayan
        case 1:  return 0.800f; // Bayan
        case 2:  return 0.250f; // Kick
        case 3:  return 0.300f; // Snare
        case 4:  return 0.150f; // HiHat
        case 5:  return 0.400f; // Tom
        case 6:  return 0.400f; // Ride
        case 7:  return 2.000f; // Bell
        case 8:  return 3.000f; // Bowl
        case 9:  return 2.000f; // Sitar
        case 10: return 0.600f; // Flute
        case 11: return 5.000f; // Tanpura
        case 12: return 1.500f; // Piano
        case 13: return 0.800f; // Sax
        case 14: return 0.200f; // Cowbell
        case 15: return 0.800f; // Trumpet
        case 16: return 0.600f; // Shakuhachi
        case 17: return 0.600f; // Bansuri
        case 18: return 0.600f; // Violin
        case 19: return 2.000f; // Rainmaker
        case 20: return 5.000f; // ChurchBell
        case 21: return 2.000f; // AcGuitar
        case 22: return 2.000f; // ElGuitar
        case 23: return 1.500f; // Bass
        case 24: return 0.600f; // Cello
        case 25: return 0.200f; // Cricket
        case 26: return 0.700f; // Cuckoo
        case 27: return 2.000f; // Waterfall
        case 28: return 0.600f; // Djembe
        case 29: return 0.300f; // Marimba
        case 30: return 0.500f; // Conga
        case 31: return 0.180f; // Bongo
        case 32: return 0.600f; // Voice
        case 33: return 0.100f; // Shaker
        case 34: return 2.000f; // Seawave
        case 35: return 1.500f; // ChouGong
        case 36: return 0.800f; // LagNga
        case 37: return 0.800f; // Dholak
        case 38: return 1.000f; // Dhol
        case 39: return 2.000f; // Guzheng
        case 40: return 0.800f; // Erhu
        case 41: return 2.000f; // Wind
        case 42: return 2.000f; // Thunder
        case 43: return 0.500f; // Dagu
        case 44: return 2.000f; // Sarod
        case 45: return 2.000f; // Santoor
        case 46: return 2.000f; // Tumbi
        case 47: return 5.000f; // TibetanBowl
        case 48: return 2.000f; // Ngachen
        case 49: return 1.000f; // Mridangam
        case 50: return 0.600f; // Ghatam
        case 51: return 0.600f; // PanFlute
        case 52: return 0.600f; // NAF
        case 53: return 0.600f; // Dizi
        case 54: return 0.800f; // Harmonium
        case 55: return 0.600f; // Harmonica
        case 56: return 0.900f; // Dholak Bayan
        case 57: return 0.500f; // Dholak Dayan
        case 58: return 0.250f; // Ghungroo
        case 59: return 0.900f; // Indian Benjo
        case 60: return 0.600f; // Whistle
        case 61: return 1.400f; // Clap — echo tail ring-out
        case 62: return 0.500f; // Shehnai
        case 63: return 0.850f; // Mandolin
        case 64: return 1.600f; // Sarangi — sympathetic taraf halo ring-out
        case 65: return 0.900f; // Ektara
        case 66: return 1.200f; // Manjira — open bell-metal ring
        case 67: return 0.300f; // Kartal — wood clack + jingle rattle
        default: return 0.500f;
    }
}
