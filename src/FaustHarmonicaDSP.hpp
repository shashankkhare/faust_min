/* ------------------------------------------------------------
copyright: "Copyright (c) 2026 Shashank Khare, MIT License"
name: "harmonica"
Code generated with Faust 2.37.3 (https://faust.grame.fr)
Compilation options: -lang cpp -es 1 -single -ftz 1
------------------------------------------------------------ */

#ifndef  __FaustHarmonicaDSP_H__
#define  __FaustHarmonicaDSP_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

/* link with : "" */
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <float.h>
#include <math.h>

class FaustHarmonicaDSPSIG0 {
	
  private:
	
	int iVec1[2];
	int iRec17[2];
	
  public:
	
	int getNumInputsFaustHarmonicaDSPSIG0() {
		return 0;
	}
	int getNumOutputsFaustHarmonicaDSPSIG0() {
		return 1;
	}
	
	void instanceInitFaustHarmonicaDSPSIG0(int sample_rate) {
		for (int l9 = 0; (l9 < 2); l9 = (l9 + 1)) {
			iVec1[l9] = 0;
		}
		for (int l10 = 0; (l10 < 2); l10 = (l10 + 1)) {
			iRec17[l10] = 0;
		}
	}
	
	void fillFaustHarmonicaDSPSIG0(int count, float* table) {
		for (int i1 = 0; (i1 < count); i1 = (i1 + 1)) {
			iVec1[0] = 1;
			iRec17[0] = ((iVec1[1] + iRec17[1]) % 65536);
			table[i1] = std::sin((9.58738019e-05f * float(iRec17[0])));
			iVec1[1] = iVec1[0];
			iRec17[1] = iRec17[0];
		}
	}

};

static FaustHarmonicaDSPSIG0* newFaustHarmonicaDSPSIG0() { return (FaustHarmonicaDSPSIG0*)new FaustHarmonicaDSPSIG0(); }
static void deleteFaustHarmonicaDSPSIG0(FaustHarmonicaDSPSIG0* dsp) { delete dsp; }

static float FaustHarmonicaDSP_faustpower2_f(float value) {
	return (value * value);
}
static float ftbl0FaustHarmonicaDSPSIG0[65536];
static float FaustHarmonicaDSP_faustpower3_f(float value) {
	return ((value * value) * value);
}
static float FaustHarmonicaDSP_faustpower4_f(float value) {
	return (((value * value) * value) * value);
}

#ifndef FAUSTCLASS 
#define FAUSTCLASS FaustHarmonicaDSP
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

class FaustHarmonicaDSP : public dsp {
	
 private:
	
	int fSampleRate;
	float fConst0;
	float fConst4;
	float fConst5;
	FAUSTFLOAT fHslider0;
	float fConst6;
	float fRec0[2];
	float fConst9;
	float fConst11;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fRec4[2];
	float fConst15;
	float fConst16;
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fRec6[2];
	int iRec7[2];
	float fRec8[2];
	float fRec9[2];
	float fConst17;
	FAUSTFLOAT fHslider3;
	float fConst18;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	float fRec15[2];
	FAUSTFLOAT fHslider6;
	float fRec16[2];
	FAUSTFLOAT fHslider7;
	float fRec19[2];
	float fRec18[2];
	float fConst19;
	float fConst20;
	float fRec10[2];
	float fConst21;
	float fConst22;
	int iRec20[2];
	float fConst23;
	FAUSTFLOAT fHslider8;
	float fRec21[2];
	float fRec11[2];
	float fRec12[2];
	float fConst33;
	int iRec23[2];
	float fConst34;
	float fConst35;
	float fConst36;
	float fRec22[3];
	float fConst37;
	float fRec13[2];
	float fRec14[2];
	float fConst44;
	float fConst51;
	FAUSTFLOAT fHslider9;
	float fRec24[2];
	float fConst53;
	float fConst54;
	float fConst59;
	float fConst60;
	float fConst61;
	float fConst62;
	float fRec25[5];
	float fConst63;
	float fConst64;
	float fRec26[2];
	float fRec27[2];
	float fRec28[2];
	float fRec29[2];
	float fRec30[2];
	float fRec31[2];
	float fRec32[2];
	float fConst65;
	float fRec33[2];
	float fRec34[2];
	float fConst66;
	float fRec35[2];
	float fRec36[2];
	float fRec37[2];
	float fRec38[2];
	float fRec39[2];
	float fConst67;
	float fConst68;
	float fConst69;
	float fConst70;
	float fRec5[3];
	float fConst74;
	float fConst75;
	float fConst76;
	float fConst77;
	float fConst78;
	float fRec40[3];
	float fConst82;
	float fConst83;
	float fConst84;
	float fConst85;
	float fConst86;
	float fRec41[3];
	float fConst90;
	float fConst91;
	float fConst92;
	float fConst93;
	float fConst94;
	float fRec42[3];
	float fConst98;
	float fConst99;
	float fConst100;
	float fConst101;
	float fConst102;
	float fRec43[3];
	float fConst106;
	float fConst107;
	float fConst108;
	float fConst109;
	float fConst110;
	float fRec44[3];
	float fVec2[2];
	float fRec3[2];
	float fConst111;
	float fConst112;
	float fRec2[3];
	float fConst113;
	float fConst114;
	float fConst115;
	float fConst116;
	float fRec1[3];
	
 public:
	
	void metadata(Meta* m) { 
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "0.2");
		m->declare("compile_options", "-lang cpp -es 1 -single -ftz 1");
		m->declare("copyright", "Copyright (c) 2026 Shashank Khare, MIT License");
		m->declare("envelopes.lib/adsr:author", "Yann Orlarey and Andrey Bundin");
		m->declare("envelopes.lib/ar:author", "Yann Orlarey, Stéphane Letz");
		m->declare("envelopes.lib/asr:author", "Yann Orlarey, Stéphane Letz");
		m->declare("envelopes.lib/author", "GRAME");
		m->declare("envelopes.lib/copyright", "GRAME");
		m->declare("envelopes.lib/license", "LGPL with exception");
		m->declare("envelopes.lib/name", "Faust Envelope Library");
		m->declare("envelopes.lib/version", "0.1");
		m->declare("filename", "harmonica.dsp");
		m->declare("filters.lib/bandpass0_bandstop1:author", "Julius O. Smith III");
		m->declare("filters.lib/bandpass0_bandstop1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/bandpass0_bandstop1:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/bandpass:author", "Julius O. Smith III");
		m->declare("filters.lib/bandpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/bandpass:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/dcblocker:author", "Julius O. Smith III");
		m->declare("filters.lib/dcblocker:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/dcblocker:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/fir:author", "Julius O. Smith III");
		m->declare("filters.lib/fir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/fir:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/highpass:author", "Julius O. Smith III");
		m->declare("filters.lib/highpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/iir:author", "Julius O. Smith III");
		m->declare("filters.lib/iir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/iir:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/lowpass0_highpass1", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass0_highpass1:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/name", "Faust Filters Library");
		m->declare("filters.lib/pole:author", "Julius O. Smith III");
		m->declare("filters.lib/pole:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/pole:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/resonbp:author", "Julius O. Smith III");
		m->declare("filters.lib/resonbp:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/resonbp:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/tf1sb:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1sb:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1sb:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/tf2:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/tf2s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2s:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/tf2sb:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2sb:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2sb:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/version", "0.3");
		m->declare("filters.lib/zero:author", "Julius O. Smith III");
		m->declare("filters.lib/zero:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/zero:license", "MIT-style STK-4.3 license");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LGPL with exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.5");
		m->declare("name", "harmonica");
		m->declare("noises.lib/name", "Faust Noise Generator Library");
		m->declare("noises.lib/version", "0.1");
		m->declare("options", "[nvoices:4]");
		m->declare("oscillators.lib/name", "Faust Oscillator Library");
		m->declare("oscillators.lib/version", "0.1");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "0.2");
		m->declare("signals.lib/name", "Faust Signal Routing Library");
		m->declare("signals.lib/version", "0.1");
	}

	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	
	static void classInit(int sample_rate) {
		FaustHarmonicaDSPSIG0* sig0 = newFaustHarmonicaDSPSIG0();
		sig0->instanceInitFaustHarmonicaDSPSIG0(sample_rate);
		sig0->fillFaustHarmonicaDSPSIG0(65536, ftbl0FaustHarmonicaDSPSIG0);
		deleteFaustHarmonicaDSPSIG0(sig0);
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(192000.0f, std::max<float>(1.0f, float(fSampleRate)));
		float fConst1 = std::tan((16336.2822f / fConst0));
		float fConst2 = (1.0f / fConst1);
		float fConst3 = (((fConst2 + 1.41421354f) / fConst1) + 1.0f);
		fConst4 = (0.949999988f / fConst3);
		fConst5 = (44.0999985f / fConst0);
		fConst6 = (1.0f - fConst5);
		float fConst7 = std::tan((753.982239f / fConst0));
		float fConst8 = (1.0f / fConst7);
		fConst9 = (1.0f / (((fConst8 + 1.41421354f) / fConst7) + 1.0f));
		float fConst10 = FaustHarmonicaDSP_faustpower2_f(fConst7);
		fConst11 = (1.0f / fConst10);
		float fConst12 = std::tan((7539.82227f / fConst0));
		float fConst13 = (1.0f / fConst12);
		float fConst14 = (((fConst13 + 0.384615391f) / fConst12) + 1.0f);
		fConst15 = (0.140000001f / (fConst12 * fConst14));
		fConst16 = (0.0f - fConst15);
		fConst17 = (6.28318548f / fConst0);
		fConst18 = (1.0f / fConst0);
		fConst19 = (1.0f / std::max<float>(1.0f, (0.140000001f * fConst0)));
		fConst20 = (1.0f / std::max<float>(1.0f, (0.100000001f * fConst0)));
		fConst21 = std::max<float>(1.0f, (0.00200000009f * fConst0));
		fConst22 = (1.0f / fConst21);
		fConst23 = (1.0f / std::max<float>(1.0f, (0.0120000001f * fConst0)));
		float fConst24 = std::tan((8796.45898f / fConst0));
		float fConst25 = (fConst0 * fConst24);
		float fConst26 = FaustHarmonicaDSP_faustpower2_f(fConst0);
		float fConst27 = FaustHarmonicaDSP_faustpower2_f(std::sqrt((4.0f * ((fConst26 * fConst24) * std::tan((785.398193f / fConst0))))));
		float fConst28 = ((2.0f * fConst25) - (0.5f * (fConst27 / fConst25)));
		float fConst29 = FaustHarmonicaDSP_faustpower2_f(fConst18);
		float fConst30 = (fConst29 * fConst27);
		float fConst31 = (2.0f * (fConst28 / fConst0));
		float fConst32 = ((fConst30 + fConst31) + 4.0f);
		fConst33 = (2.0f * (fConst28 / (fConst0 * fConst32)));
		fConst34 = (1.0f / fConst32);
		fConst35 = ((2.0f * fConst30) + -8.0f);
		fConst36 = (fConst30 + (4.0f - fConst31));
		fConst37 = (0.0f - fConst33);
		float fConst38 = std::tan((15079.6445f / fConst0));
		float fConst39 = (fConst0 * fConst38);
		float fConst40 = std::sqrt((4.0f * ((fConst26 * fConst38) * std::tan((5026.54834f / fConst0)))));
		float fConst41 = FaustHarmonicaDSP_faustpower2_f(fConst40);
		float fConst42 = ((2.0f * fConst39) - (0.5f * (fConst41 / fConst39)));
		float fConst43 = FaustHarmonicaDSP_faustpower2_f(fConst42);
		fConst44 = (4.0f * fConst43);
		float fConst45 = (fConst44 + (8.0f * fConst41));
		float fConst46 = (fConst18 * fConst41);
		float fConst47 = (2.82842708f * fConst42);
		float fConst48 = (fConst42 / fConst0);
		float fConst49 = (11.3137083f * fConst48);
		float fConst50 = (((fConst29 * (fConst45 + (fConst46 * (fConst47 + fConst46)))) + fConst49) + 16.0f);
		fConst51 = (fConst29 / fConst50);
		float fConst52 = (8.0f * fConst43);
		fConst53 = (0.0f - fConst52);
		fConst54 = (1.0f / fConst50);
		float fConst55 = (FaustHarmonicaDSP_faustpower3_f(fConst18) * fConst41);
		float fConst56 = (5.65685415f * fConst42);
		float fConst57 = (4.0f * fConst46);
		float fConst58 = (22.6274166f * fConst48);
		fConst59 = ((fConst55 * (fConst56 + fConst57)) + (-64.0f - fConst58));
		fConst60 = ((fConst29 * ((0.0f - (fConst52 + (16.0f * fConst41))) + (6.0f * (fConst29 * FaustHarmonicaDSP_faustpower4_f(fConst40))))) + 96.0f);
		fConst61 = ((fConst58 + (fConst55 * (fConst57 - fConst56))) + -64.0f);
		fConst62 = ((fConst29 * (fConst45 + (fConst46 * (fConst46 - fConst47)))) + (16.0f - fConst49));
		fConst63 = std::max<float>(1.0f, (0.00300000003f * fConst0));
		fConst64 = (1.0f / fConst63);
		fConst65 = (0.300000012f * fConst51);
		fConst66 = (6.28695536f / fConst0);
		fConst67 = (0.5f * fConst51);
		fConst68 = (1.0f / fConst14);
		fConst69 = (((fConst13 + -0.384615391f) / fConst12) + 1.0f);
		fConst70 = (2.0f * (1.0f - (1.0f / FaustHarmonicaDSP_faustpower2_f(fConst12))));
		float fConst71 = std::tan((5183.62793f / fConst0));
		float fConst72 = (1.0f / fConst71);
		float fConst73 = (((fConst72 + 0.263157904f) / fConst71) + 1.0f);
		fConst74 = (0.479999989f / (fConst71 * fConst73));
		fConst75 = (0.0f - fConst74);
		fConst76 = (1.0f / fConst73);
		fConst77 = (((fConst72 + -0.263157904f) / fConst71) + 1.0f);
		fConst78 = (2.0f * (1.0f - (1.0f / FaustHarmonicaDSP_faustpower2_f(fConst71))));
		float fConst79 = std::tan((2890.26514f / fConst0));
		float fConst80 = (1.0f / fConst79);
		float fConst81 = (((fConst80 + 0.3125f) / fConst79) + 1.0f);
		fConst82 = (0.379999995f / (fConst79 * fConst81));
		fConst83 = (0.0f - fConst82);
		fConst84 = (1.0f / fConst81);
		fConst85 = (((fConst80 + -0.3125f) / fConst79) + 1.0f);
		fConst86 = (2.0f * (1.0f - (1.0f / FaustHarmonicaDSP_faustpower2_f(fConst79))));
		float fConst87 = std::tan((11309.7334f / fConst0));
		float fConst88 = (1.0f / fConst87);
		float fConst89 = (((fConst88 + 0.384615391f) / fConst87) + 1.0f);
		fConst90 = (0.180000007f / (fConst87 * fConst89));
		fConst91 = (0.0f - fConst90);
		fConst92 = (1.0f / fConst89);
		fConst93 = (((fConst88 + -0.384615391f) / fConst87) + 1.0f);
		fConst94 = (2.0f * (1.0f - (1.0f / FaustHarmonicaDSP_faustpower2_f(fConst87))));
		float fConst95 = std::tan((8011.06104f / fConst0));
		float fConst96 = (1.0f / fConst95);
		float fConst97 = (((fConst96 + 0.3125f) / fConst95) + 1.0f);
		fConst98 = (0.300000012f / (fConst95 * fConst97));
		fConst99 = (0.0f - fConst98);
		fConst100 = (1.0f / fConst97);
		fConst101 = (((fConst96 + -0.3125f) / fConst95) + 1.0f);
		fConst102 = (2.0f * (1.0f - (1.0f / FaustHarmonicaDSP_faustpower2_f(fConst95))));
		float fConst103 = std::tan((4555.30957f / fConst0));
		float fConst104 = (1.0f / fConst103);
		float fConst105 = (((fConst104 + 0.277777791f) / fConst103) + 1.0f);
		fConst106 = (0.449999988f / (fConst103 * fConst105));
		fConst107 = (0.0f - fConst106);
		fConst108 = (1.0f / fConst105);
		fConst109 = (((fConst104 + -0.277777791f) / fConst103) + 1.0f);
		fConst110 = (2.0f * (1.0f - (1.0f / FaustHarmonicaDSP_faustpower2_f(fConst103))));
		fConst111 = (((fConst8 + -1.41421354f) / fConst7) + 1.0f);
		fConst112 = (2.0f * (1.0f - fConst11));
		fConst113 = (0.0f - (2.0f / fConst10));
		fConst114 = (1.0f / fConst3);
		fConst115 = (((fConst2 + -1.41421354f) / fConst1) + 1.0f);
		fConst116 = (2.0f * (1.0f - (1.0f / FaustHarmonicaDSP_faustpower2_f(fConst1))));
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.34999999999999998f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(0.001f);
		fHslider4 = FAUSTFLOAT(440.0f);
		fHslider5 = FAUSTFLOAT(0.0f);
		fHslider6 = FAUSTFLOAT(0.0025000000000000001f);
		fHslider7 = FAUSTFLOAT(5.2000000000000002f);
		fHslider8 = FAUSTFLOAT(0.75f);
		fHslider9 = FAUSTFLOAT(0.22f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; (l0 < 2); l0 = (l0 + 1)) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; (l1 < 2); l1 = (l1 + 1)) {
			fRec4[l1] = 0.0f;
		}
		for (int l2 = 0; (l2 < 2); l2 = (l2 + 1)) {
			fVec0[l2] = 0.0f;
		}
		for (int l3 = 0; (l3 < 2); l3 = (l3 + 1)) {
			fRec6[l3] = 0.0f;
		}
		for (int l4 = 0; (l4 < 2); l4 = (l4 + 1)) {
			iRec7[l4] = 0;
		}
		for (int l5 = 0; (l5 < 2); l5 = (l5 + 1)) {
			fRec8[l5] = 0.0f;
		}
		for (int l6 = 0; (l6 < 2); l6 = (l6 + 1)) {
			fRec9[l6] = 0.0f;
		}
		for (int l7 = 0; (l7 < 2); l7 = (l7 + 1)) {
			fRec15[l7] = 0.0f;
		}
		for (int l8 = 0; (l8 < 2); l8 = (l8 + 1)) {
			fRec16[l8] = 0.0f;
		}
		for (int l11 = 0; (l11 < 2); l11 = (l11 + 1)) {
			fRec19[l11] = 0.0f;
		}
		for (int l12 = 0; (l12 < 2); l12 = (l12 + 1)) {
			fRec18[l12] = 0.0f;
		}
		for (int l13 = 0; (l13 < 2); l13 = (l13 + 1)) {
			fRec10[l13] = 0.0f;
		}
		for (int l14 = 0; (l14 < 2); l14 = (l14 + 1)) {
			iRec20[l14] = 0;
		}
		for (int l15 = 0; (l15 < 2); l15 = (l15 + 1)) {
			fRec21[l15] = 0.0f;
		}
		for (int l16 = 0; (l16 < 2); l16 = (l16 + 1)) {
			fRec11[l16] = 0.0f;
		}
		for (int l17 = 0; (l17 < 2); l17 = (l17 + 1)) {
			fRec12[l17] = 0.0f;
		}
		for (int l18 = 0; (l18 < 2); l18 = (l18 + 1)) {
			iRec23[l18] = 0;
		}
		for (int l19 = 0; (l19 < 3); l19 = (l19 + 1)) {
			fRec22[l19] = 0.0f;
		}
		for (int l20 = 0; (l20 < 2); l20 = (l20 + 1)) {
			fRec13[l20] = 0.0f;
		}
		for (int l21 = 0; (l21 < 2); l21 = (l21 + 1)) {
			fRec14[l21] = 0.0f;
		}
		for (int l22 = 0; (l22 < 2); l22 = (l22 + 1)) {
			fRec24[l22] = 0.0f;
		}
		for (int l23 = 0; (l23 < 5); l23 = (l23 + 1)) {
			fRec25[l23] = 0.0f;
		}
		for (int l24 = 0; (l24 < 2); l24 = (l24 + 1)) {
			fRec26[l24] = 0.0f;
		}
		for (int l25 = 0; (l25 < 2); l25 = (l25 + 1)) {
			fRec27[l25] = 0.0f;
		}
		for (int l26 = 0; (l26 < 2); l26 = (l26 + 1)) {
			fRec28[l26] = 0.0f;
		}
		for (int l27 = 0; (l27 < 2); l27 = (l27 + 1)) {
			fRec29[l27] = 0.0f;
		}
		for (int l28 = 0; (l28 < 2); l28 = (l28 + 1)) {
			fRec30[l28] = 0.0f;
		}
		for (int l29 = 0; (l29 < 2); l29 = (l29 + 1)) {
			fRec31[l29] = 0.0f;
		}
		for (int l30 = 0; (l30 < 2); l30 = (l30 + 1)) {
			fRec32[l30] = 0.0f;
		}
		for (int l31 = 0; (l31 < 2); l31 = (l31 + 1)) {
			fRec33[l31] = 0.0f;
		}
		for (int l32 = 0; (l32 < 2); l32 = (l32 + 1)) {
			fRec34[l32] = 0.0f;
		}
		for (int l33 = 0; (l33 < 2); l33 = (l33 + 1)) {
			fRec35[l33] = 0.0f;
		}
		for (int l34 = 0; (l34 < 2); l34 = (l34 + 1)) {
			fRec36[l34] = 0.0f;
		}
		for (int l35 = 0; (l35 < 2); l35 = (l35 + 1)) {
			fRec37[l35] = 0.0f;
		}
		for (int l36 = 0; (l36 < 2); l36 = (l36 + 1)) {
			fRec38[l36] = 0.0f;
		}
		for (int l37 = 0; (l37 < 2); l37 = (l37 + 1)) {
			fRec39[l37] = 0.0f;
		}
		for (int l38 = 0; (l38 < 3); l38 = (l38 + 1)) {
			fRec5[l38] = 0.0f;
		}
		for (int l39 = 0; (l39 < 3); l39 = (l39 + 1)) {
			fRec40[l39] = 0.0f;
		}
		for (int l40 = 0; (l40 < 3); l40 = (l40 + 1)) {
			fRec41[l40] = 0.0f;
		}
		for (int l41 = 0; (l41 < 3); l41 = (l41 + 1)) {
			fRec42[l41] = 0.0f;
		}
		for (int l42 = 0; (l42 < 3); l42 = (l42 + 1)) {
			fRec43[l42] = 0.0f;
		}
		for (int l43 = 0; (l43 < 3); l43 = (l43 + 1)) {
			fRec44[l43] = 0.0f;
		}
		for (int l44 = 0; (l44 < 2); l44 = (l44 + 1)) {
			fVec2[l44] = 0.0f;
		}
		for (int l45 = 0; (l45 < 2); l45 = (l45 + 1)) {
			fRec3[l45] = 0.0f;
		}
		for (int l46 = 0; (l46 < 3); l46 = (l46 + 1)) {
			fRec2[l46] = 0.0f;
		}
		for (int l47 = 0; (l47 < 3); l47 = (l47 + 1)) {
			fRec1[l47] = 0.0f;
		}
	}
	
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	
	virtual FaustHarmonicaDSP* clone() {
		return new FaustHarmonicaDSP();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("harmonica");
		ui_interface->addHorizontalSlider("breath", &fHslider9, FAUSTFLOAT(0.219999999f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("calibration", &fHslider5, FAUSTFLOAT(0.0f), FAUSTFLOAT(-100.0f), FAUSTFLOAT(100.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("cup_tone", &fHslider2, FAUSTFLOAT(0.349999994f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("freq", &fHslider4, FAUSTFLOAT(440.0f), FAUSTFLOAT(100.0f), FAUSTFLOAT(2200.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->addHorizontalSlider("glide", &fHslider3, FAUSTFLOAT(0.00100000005f), FAUSTFLOAT(0.00100000005f), FAUSTFLOAT(0.100000001f), FAUSTFLOAT(0.00100000005f));
		ui_interface->addHorizontalSlider("style", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("velocity", &fHslider8, FAUSTFLOAT(0.75f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("vibrato_depth", &fHslider6, FAUSTFLOAT(0.00249999994f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0199999996f), FAUSTFLOAT(0.000500000024f));
		ui_interface->addHorizontalSlider("vibrato_rate", &fHslider7, FAUSTFLOAT(5.19999981f), FAUSTFLOAT(2.0f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.100000001f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = (fConst5 * float(fHslider0));
		int iSlow1 = int(float(fHslider1));
		int iSlow2 = (iSlow1 == 1);
		int iSlow3 = (iSlow1 == 0);
		float fSlow4 = (fConst5 * float(fHslider2));
		int iSlow5 = (iSlow1 == 2);
		int iSlow6 = (iSlow1 == 3);
		float fSlow7 = float(fButton0);
		float fThen3 = (iSlow5 ? 0.0320000015f : 0.0240000002f);
		float fThen4 = (iSlow2 ? 0.0120000001f : fThen3);
		float fSlow8 = std::max<float>(1.0f, (fConst0 * (iSlow6 ? 0.00600000005f : fThen4)));
		float fThen6 = (iSlow5 ? 0.879999995f : 0.899999976f);
		float fThen7 = (iSlow2 ? 0.800000012f : fThen6);
		float fSlow9 = (iSlow6 ? 0.720000029f : fThen7);
		float fSlow10 = (1.0f - fSlow9);
		float fThen9 = (iSlow5 ? 0.219999999f : 0.159999996f);
		float fThen10 = (iSlow2 ? 0.119999997f : fThen9);
		float fSlow11 = std::max<float>(1.0f, (fConst0 * (iSlow6 ? 0.0900000036f : fThen10)));
		int iSlow12 = (fSlow7 == 0.0f);
		float fThen12 = (iSlow5 ? 0.0949999988f : 0.0799999982f);
		float fThen13 = (iSlow2 ? 0.0700000003f : fThen12);
		float fSlow13 = std::max<float>(1.0f, (fConst0 * (iSlow6 ? 0.0500000007f : fThen13)));
		float fSlow14 = (iSlow2 ? 0.280000001f : 0.200000003f);
		float fSlow15 = std::max<float>(0.00100000005f, float(fHslider3));
		int iSlow16 = (std::fabs(fSlow15) < 1.1920929e-07f);
		float fThen16 = std::exp((0.0f - (fConst18 / (iSlow16 ? 1.0f : fSlow15))));
		float fSlow17 = (iSlow16 ? 0.0f : fThen16);
		float fSlow18 = ((float(fHslider4) * std::pow(2.0f, (0.000833333354f * float(fHslider5)))) * (1.0f - fSlow17));
		float fSlow19 = (fConst5 * float(fHslider6));
		float fSlow20 = (fConst5 * float(fHslider7));
		float fSlow21 = (iSlow2 ? 24.0f : 30.0f);
		float fSlow22 = (fConst5 * float(fHslider8));
		float fSlow23 = (fConst5 * float(fHslider9));
		float fSlow24 = std::max<float>(1.0f, (fConst0 * (iSlow6 ? 0.0450000018f : 0.0350000001f)));
		for (int i0 = 0; (i0 < count); i0 = (i0 + 1)) {
			float fTempFTZ0 = (fSlow0 + (fConst6 * fRec0[1]));
			fRec0[0] = ((std::fabs(fTempFTZ0) > 1.17549435e-38f) ? fTempFTZ0 : 0.0f);
			float fTempFTZ1 = (fSlow4 + (fConst6 * fRec4[1]));
			fRec4[0] = ((std::fabs(fTempFTZ1) > 1.17549435e-38f) ? fTempFTZ1 : 0.0f);
			float fElse0 = std::min<float>(fRec4[0], 0.180000007f);
			float fThen1 = (iSlow3 ? fElse0 : fRec4[0]);
			float fElse1 = std::max<float>(fRec4[0], 0.800000012f);
			float fTemp0 = (iSlow2 ? fElse1 : fThen1);
			fVec0[0] = fSlow7;
			float fTempFTZ2 = (fSlow7 + (fRec6[1] * float((fVec0[1] >= fSlow7))));
			fRec6[0] = ((std::fabs(fTempFTZ2) > 1.17549435e-38f) ? fTempFTZ2 : 0.0f);
			iRec7[0] = (iSlow12 * (iRec7[1] + 1));
			float fTemp1 = float(iRec7[0]);
			float fTemp2 = std::max<float>(0.0f, (std::min<float>((fRec6[0] / fSlow8), std::max<float>((((fSlow10 * (fSlow8 - fRec6[0])) / fSlow11) + 1.0f), fSlow9)) * (1.0f - (fTemp1 / fSlow13))));
			float fTempFTZ3 = (std::sqrt((FaustHarmonicaDSP_faustpower2_f(fRec9[1]) + 0.00810000021f)) + -0.0900000036f);
			fRec8[0] = ((std::fabs(fTempFTZ3) > 1.17549435e-38f) ? fTempFTZ3 : 0.0f);
			float fTempFTZ4 = std::max<float>(0.0f, (fSlow14 + fRec10[1]));
			fRec9[0] = ((std::fabs(fTempFTZ4) > 1.17549435e-38f) ? fTempFTZ4 : 0.0f);
			float fTempFTZ5 = ((fRec15[1] * fSlow17) + fSlow18);
			fRec15[0] = ((std::fabs(fTempFTZ5) > 1.17549435e-38f) ? fTempFTZ5 : 0.0f);
			float fTempFTZ6 = (fSlow19 + (fConst6 * fRec16[1]));
			fRec16[0] = ((std::fabs(fTempFTZ6) > 1.17549435e-38f) ? fTempFTZ6 : 0.0f);
			float fTempFTZ7 = (fSlow20 + (fConst6 * fRec19[1]));
			fRec19[0] = ((std::fabs(fTempFTZ7) > 1.17549435e-38f) ? fTempFTZ7 : 0.0f);
			float fTemp3 = (fRec18[1] + (fConst18 * fRec19[0]));
			float fTempFTZ8 = (fTemp3 - std::floor(fTemp3));
			fRec18[0] = ((std::fabs(fTempFTZ8) > 1.17549435e-38f) ? fTempFTZ8 : 0.0f);
			float fTemp4 = ftbl0FaustHarmonicaDSPSIG0[int((65536.0f * fRec18[0]))];
			float fTemp5 = std::max<float>(0.0f, (std::min<float>((fConst19 * fRec6[0]), 1.0f) - (fConst20 * fTemp1)));
			float fTemp6 = (fRec15[0] * (((std::min<float>(fRec16[0], 0.00449999981f) * fTemp4) * fTemp5) + 1.0f));
			float fTemp7 = std::min<float>(0.449999988f, (fConst17 * fTemp6));
			float fTempFTZ9 = std::max<float>(-1.79999995f, std::min<float>(1.79999995f, (fRec10[1] + (fTemp7 * fRec11[1]))));
			fRec10[0] = ((std::fabs(fTempFTZ9) > 1.17549435e-38f) ? fTempFTZ9 : 0.0f);
			iRec20[0] = ((fSlow7 > fVec0[1]) + ((fSlow7 <= fVec0[1]) * (iRec20[1] + (iRec20[1] > 0))));
			float fTemp8 = float(iRec20[0]);
			float fTempFTZ10 = (fSlow22 + (fConst6 * fRec21[1]));
			fRec21[0] = ((std::fabs(fTempFTZ10) > 1.17549435e-38f) ? fTempFTZ10 : 0.0f);
			float fTemp9 = (0.300000012f * (std::max<float>(0.0f, std::min<float>((fConst22 * fTemp8), (1.0f - (fConst23 * (fTemp8 - fConst21))))) * ((0.649999976f * fRec21[0]) + 0.349999994f)));
			float fTempFTZ11 = std::max<float>(-1.79999995f, std::min<float>(1.79999995f, ((fRec11[1] * std::max<float>(0.0f, (1.0f - (fTemp7 / fSlow21)))) - (fTemp7 * (fRec10[1] - (((0.25999999f * fRec13[1]) + fTemp9) + fRec12[1]))))));
			fRec11[0] = ((std::fabs(fTempFTZ11) > 1.17549435e-38f) ? fTempFTZ11 : 0.0f);
			float fTemp10 = ((0.879999995f * fRec21[0]) + 0.119999997f);
			float fTemp11 = (fTemp2 * fTemp10);
			float fTempFTZ12 = (0.075000003f * ((fTemp11 * std::max<float>(-1.5f, std::min<float>(1.5f, fRec11[1]))) * (1.0f - (0.899999976f * FaustHarmonicaDSP_faustpower2_f(fRec10[1])))));
			fRec12[0] = ((std::fabs(fTempFTZ12) > 1.17549435e-38f) ? fTempFTZ12 : 0.0f);
			iRec23[0] = ((1103515245 * iRec23[1]) + 12345);
			float fTemp12 = (4.65661287e-10f * float(iRec23[0]));
			float fTempFTZ13 = (fTemp12 - (fConst34 * ((fConst35 * fRec22[1]) + (fConst36 * fRec22[2]))));
			fRec22[0] = ((std::fabs(fTempFTZ13) > 1.17549435e-38f) ? fTempFTZ13 : 0.0f);
			float fTemp13 = (0.075000003f * ((fConst33 * fRec22[0]) + (fConst37 * fRec22[2])));
			float fTempFTZ14 = std::max<float>(-1.5f, std::min<float>(1.5f, ((fTemp2 * (fTemp10 + fTemp13)) - (0.300000012f * fRec14[1]))));
			fRec13[0] = ((std::fabs(fTempFTZ14) > 1.17549435e-38f) ? fTempFTZ14 : 0.0f);
			float fTempFTZ15 = std::max<float>(-1.39999998f, std::min<float>(1.39999998f, (1.35000002f * ((fRec8[1] * ((fRec13[1] >= 0.0f) ? 1.0f : -1.0f)) * std::sqrt((std::fabs(fRec13[1]) + 9.99999997e-07f))))));
			fRec14[0] = ((std::fabs(fTempFTZ15) > 1.17549435e-38f) ? fTempFTZ15 : 0.0f);
			float fTempFTZ16 = (fSlow23 + (fConst6 * fRec24[1]));
			fRec24[0] = ((std::fabs(fTempFTZ16) > 1.17549435e-38f) ? fTempFTZ16 : 0.0f);
			float fTempFTZ17 = (fTemp12 - (fConst54 * ((((fConst59 * fRec25[1]) + (fConst60 * fRec25[2])) + (fConst61 * fRec25[3])) + (fConst62 * fRec25[4]))));
			fRec25[0] = ((std::fabs(fTempFTZ17) > 1.17549435e-38f) ? fTempFTZ17 : 0.0f);
			float fTemp14 = ((fRec24[0] * fTemp2) * (((fConst53 * fRec25[2]) + (fConst44 * fRec25[0])) + (fConst44 * fRec25[4])));
			float fTemp15 = (1.14999998f * std::max<float>(0.0f, std::min<float>((fConst64 * fTemp8), (1.0f - ((fTemp8 - fConst63) / fSlow24)))));
			float fTemp16 = (float(tanhf(float((0.949999988f * (fRec14[0] * ((0.159999996f * fRec14[0]) + 1.0f)))))) + (fConst51 * (fTemp14 * ((0.649999976f * std::fabs(fRec14[0])) + fTemp15))));
			float fTempFTZ18 = (std::sqrt((FaustHarmonicaDSP_faustpower2_f(fRec27[1]) + 0.00810000021f)) + -0.0900000036f);
			fRec26[0] = ((std::fabs(fTempFTZ18) > 1.17549435e-38f) ? fTempFTZ18 : 0.0f);
			float fTempFTZ19 = std::max<float>(0.0f, (fSlow14 + fRec28[1]));
			fRec27[0] = ((std::fabs(fTempFTZ19) > 1.17549435e-38f) ? fTempFTZ19 : 0.0f);
			float fTemp17 = std::min<float>(0.449999988f, (fConst17 * std::max<float>(110.0f, (0.5f * fTemp6))));
			float fTempFTZ20 = std::max<float>(-1.79999995f, std::min<float>(1.79999995f, (fRec28[1] + (fTemp17 * fRec29[1]))));
			fRec28[0] = ((std::fabs(fTempFTZ20) > 1.17549435e-38f) ? fTempFTZ20 : 0.0f);
			float fTempFTZ21 = std::max<float>(-1.79999995f, std::min<float>(1.79999995f, ((fRec29[1] * std::max<float>(0.0f, (1.0f - (fTemp17 / fSlow21)))) - (fTemp17 * (fRec28[1] - ((fTemp9 + (0.25999999f * fRec31[1])) + fRec30[1]))))));
			fRec29[0] = ((std::fabs(fTempFTZ21) > 1.17549435e-38f) ? fTempFTZ21 : 0.0f);
			float fTempFTZ22 = (0.0375000015f * ((fTemp11 * std::max<float>(-1.5f, std::min<float>(1.5f, fRec29[1]))) * (1.0f - (0.899999976f * FaustHarmonicaDSP_faustpower2_f(fRec28[1])))));
			fRec30[0] = ((std::fabs(fTempFTZ22) > 1.17549435e-38f) ? fTempFTZ22 : 0.0f);
			float fTempFTZ23 = std::max<float>(-1.5f, std::min<float>(1.5f, ((fTemp2 * (fTemp13 + (0.5f * fTemp10))) - (0.300000012f * fRec32[1]))));
			fRec31[0] = ((std::fabs(fTempFTZ23) > 1.17549435e-38f) ? fTempFTZ23 : 0.0f);
			float fTempFTZ24 = std::max<float>(-1.39999998f, std::min<float>(1.39999998f, (1.35000002f * ((fRec26[1] * ((fRec31[1] >= 0.0f) ? 1.0f : -1.0f)) * std::sqrt((std::fabs(fRec31[1]) + 9.99999997e-07f))))));
			fRec32[0] = ((std::fabs(fTempFTZ24) > 1.17549435e-38f) ? fTempFTZ24 : 0.0f);
			float fThen21 = (fTemp2 * fTemp16);
			float fElse21 = (fTemp2 * ((0.920000017f * fTemp16) + (0.180000007f * (float(tanhf(float((0.949999988f * (fRec32[0] * ((0.159999996f * fRec32[0]) + 1.0f)))))) + (fConst65 * (fTemp14 * (fTemp15 + (0.649999976f * std::fabs(fRec32[0])))))))));
			float fTempFTZ25 = (std::sqrt((FaustHarmonicaDSP_faustpower2_f(fRec34[1]) + 0.00810000021f)) + -0.0900000036f);
			fRec33[0] = ((std::fabs(fTempFTZ25) > 1.17549435e-38f) ? fTempFTZ25 : 0.0f);
			float fTempFTZ26 = std::max<float>(0.0f, (fSlow14 + fRec35[1]));
			fRec34[0] = ((std::fabs(fTempFTZ26) > 1.17549435e-38f) ? fTempFTZ26 : 0.0f);
			float fTemp18 = std::min<float>(0.449999988f, (fConst66 * fTemp6));
			float fTempFTZ27 = std::max<float>(-1.79999995f, std::min<float>(1.79999995f, (fRec35[1] + (fTemp18 * fRec36[1]))));
			fRec35[0] = ((std::fabs(fTempFTZ27) > 1.17549435e-38f) ? fTempFTZ27 : 0.0f);
			float fTempFTZ28 = std::max<float>(-1.79999995f, std::min<float>(1.79999995f, ((fRec36[1] * std::max<float>(0.0f, (1.0f - (fTemp18 / fSlow21)))) - (fTemp18 * (fRec35[1] - ((fTemp9 + (0.25999999f * fRec38[1])) + fRec37[1]))))));
			fRec36[0] = ((std::fabs(fTempFTZ28) > 1.17549435e-38f) ? fTempFTZ28 : 0.0f);
			float fTempFTZ29 = (0.0689999983f * ((fTemp11 * std::max<float>(-1.5f, std::min<float>(1.5f, fRec36[1]))) * (1.0f - (0.899999976f * FaustHarmonicaDSP_faustpower2_f(fRec35[1])))));
			fRec37[0] = ((std::fabs(fTempFTZ29) > 1.17549435e-38f) ? fTempFTZ29 : 0.0f);
			float fTempFTZ30 = std::max<float>(-1.5f, std::min<float>(1.5f, ((fTemp2 * (fTemp13 + (0.920000017f * fTemp10))) - (0.300000012f * fRec39[1]))));
			fRec38[0] = ((std::fabs(fTempFTZ30) > 1.17549435e-38f) ? fTempFTZ30 : 0.0f);
			float fTempFTZ31 = std::max<float>(-1.39999998f, std::min<float>(1.39999998f, (1.35000002f * ((fRec33[1] * ((fRec38[1] >= 0.0f) ? 1.0f : -1.0f)) * std::sqrt((std::fabs(fRec38[1]) + 9.99999997e-07f))))));
			fRec39[0] = ((std::fabs(fTempFTZ31) > 1.17549435e-38f) ? fTempFTZ31 : 0.0f);
			float fThen23 = (iSlow6 ? fElse21 : fThen21);
			float fElse23 = (fTemp2 * ((0.720000029f * fTemp16) + (0.360000014f * (float(tanhf(float((0.949999988f * (fRec39[0] * ((0.159999996f * fRec39[0]) + 1.0f)))))) + (fConst67 * (fTemp14 * (fTemp15 + (0.649999976f * std::fabs(fRec39[0])))))))));
			float fTemp19 = ((iSlow5 ? fElse23 : fThen23) * (1.0f - (0.5f * ((fTemp5 * ((0.0900000036f * fTemp0) + 0.0199999996f)) * (fTemp4 + 1.0f)))));
			float fTempFTZ32 = (fTemp19 - (fConst68 * ((fConst69 * fRec5[2]) + (fConst70 * fRec5[1]))));
			fRec5[0] = ((std::fabs(fTempFTZ32) > 1.17549435e-38f) ? fTempFTZ32 : 0.0f);
			float fTempFTZ33 = (fTemp19 - (fConst76 * ((fConst77 * fRec40[2]) + (fConst78 * fRec40[1]))));
			fRec40[0] = ((std::fabs(fTempFTZ33) > 1.17549435e-38f) ? fTempFTZ33 : 0.0f);
			float fTempFTZ34 = (fTemp19 - (fConst84 * ((fConst85 * fRec41[2]) + (fConst86 * fRec41[1]))));
			fRec41[0] = ((std::fabs(fTempFTZ34) > 1.17549435e-38f) ? fTempFTZ34 : 0.0f);
			float fTemp20 = (fTemp0 * ((fConst16 * fRec5[2]) + (((fConst75 * fRec40[2]) + (((fConst83 * fRec41[2]) + ((0.200000003f * fTemp19) + (fConst82 * fRec41[0]))) + (fConst74 * fRec40[0]))) + (fConst15 * fRec5[0]))));
			float fTempFTZ35 = (fTemp19 - (fConst92 * ((fConst93 * fRec42[2]) + (fConst94 * fRec42[1]))));
			fRec42[0] = ((std::fabs(fTempFTZ35) > 1.17549435e-38f) ? fTempFTZ35 : 0.0f);
			float fTempFTZ36 = (fTemp19 - (fConst100 * ((fConst101 * fRec43[2]) + (fConst102 * fRec43[1]))));
			fRec43[0] = ((std::fabs(fTempFTZ36) > 1.17549435e-38f) ? fTempFTZ36 : 0.0f);
			float fTempFTZ37 = (fTemp19 - (fConst108 * ((fConst109 * fRec44[2]) + (fConst110 * fRec44[1]))));
			fRec44[0] = ((std::fabs(fTempFTZ37) > 1.17549435e-38f) ? fTempFTZ37 : 0.0f);
			float fTemp21 = ((1.0f - fTemp0) * ((fConst91 * fRec42[2]) + (((fConst99 * fRec43[2]) + (((fConst107 * fRec44[2]) + ((0.219999999f * fTemp19) + (fConst106 * fRec44[0]))) + (fConst98 * fRec43[0]))) + (fConst90 * fRec42[0]))));
			fVec2[0] = (fTemp21 + fTemp20);
			float fTempFTZ38 = ((fTemp20 + ((0.995000005f * fRec3[1]) + fTemp21)) - fVec2[1]);
			fRec3[0] = ((std::fabs(fTempFTZ38) > 1.17549435e-38f) ? fTempFTZ38 : 0.0f);
			float fTempFTZ39 = (fRec3[0] - (fConst9 * ((fConst111 * fRec2[2]) + (fConst112 * fRec2[1]))));
			fRec2[0] = ((std::fabs(fTempFTZ39) > 1.17549435e-38f) ? fTempFTZ39 : 0.0f);
			float fTempFTZ40 = ((fConst9 * (((fConst11 * fRec2[0]) + (fConst113 * fRec2[1])) + (fConst11 * fRec2[2]))) - (fConst114 * ((fConst115 * fRec1[2]) + (fConst116 * fRec1[1]))));
			fRec1[0] = ((std::fabs(fTempFTZ40) > 1.17549435e-38f) ? fTempFTZ40 : 0.0f);
			output0[i0] = FAUSTFLOAT(float(tanhf(float((fConst4 * (fRec0[0] * (fRec1[2] + (fRec1[0] + (2.0f * fRec1[1])))))))));
			fRec0[1] = fRec0[0];
			fRec4[1] = fRec4[0];
			fVec0[1] = fVec0[0];
			fRec6[1] = fRec6[0];
			iRec7[1] = iRec7[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec19[1] = fRec19[0];
			fRec18[1] = fRec18[0];
			fRec10[1] = fRec10[0];
			iRec20[1] = iRec20[0];
			fRec21[1] = fRec21[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			iRec23[1] = iRec23[0];
			fRec22[2] = fRec22[1];
			fRec22[1] = fRec22[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec24[1] = fRec24[0];
			for (int j0 = 4; (j0 > 0); j0 = (j0 - 1)) {
				fRec25[j0] = fRec25[(j0 - 1)];
			}
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec39[1] = fRec39[0];
			fRec5[2] = fRec5[1];
			fRec5[1] = fRec5[0];
			fRec40[2] = fRec40[1];
			fRec40[1] = fRec40[0];
			fRec41[2] = fRec41[1];
			fRec41[1] = fRec41[0];
			fRec42[2] = fRec42[1];
			fRec42[1] = fRec42[0];
			fRec43[2] = fRec43[1];
			fRec43[1] = fRec43[0];
			fRec44[2] = fRec44[1];
			fRec44[1] = fRec44[0];
			fVec2[1] = fVec2[0];
			fRec3[1] = fRec3[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
		}
	}

};

#endif
