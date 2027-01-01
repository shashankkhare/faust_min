/* ------------------------------------------------------------
copyright: "Copyright (c) 2026 Shashank Khare, MIT License"
name: "shehnai"
Code generated with Faust 2.37.3 (https://faust.grame.fr)
Compilation options: -lang cpp -es 1 -single -ftz 1
------------------------------------------------------------ */

#ifndef  __FaustShehnaiDSP_H__
#define  __FaustShehnaiDSP_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

/* link with : "" */
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <float.h>
#include <math.h>

class FaustShehnaiDSPSIG0 {
	
  private:
	
	int iVec2[2];
	int iRec6[2];
	
  public:
	
	int getNumInputsFaustShehnaiDSPSIG0() {
		return 0;
	}
	int getNumOutputsFaustShehnaiDSPSIG0() {
		return 1;
	}
	
	void instanceInitFaustShehnaiDSPSIG0(int sample_rate) {
		for (int l8 = 0; (l8 < 2); l8 = (l8 + 1)) {
			iVec2[l8] = 0;
		}
		for (int l9 = 0; (l9 < 2); l9 = (l9 + 1)) {
			iRec6[l9] = 0;
		}
	}
	
	void fillFaustShehnaiDSPSIG0(int count, float* table) {
		for (int i1 = 0; (i1 < count); i1 = (i1 + 1)) {
			iVec2[0] = 1;
			iRec6[0] = ((iVec2[1] + iRec6[1]) % 65536);
			table[i1] = std::sin((9.58738019e-05f * float(iRec6[0])));
			iVec2[1] = iVec2[0];
			iRec6[1] = iRec6[0];
		}
	}

};

static FaustShehnaiDSPSIG0* newFaustShehnaiDSPSIG0() { return (FaustShehnaiDSPSIG0*)new FaustShehnaiDSPSIG0(); }
static void deleteFaustShehnaiDSPSIG0(FaustShehnaiDSPSIG0* dsp) { delete dsp; }

static float ftbl0FaustShehnaiDSPSIG0[65536];
static float FaustShehnaiDSP_faustpower2_f(float value) {
	return (value * value);
}
static float FaustShehnaiDSP_faustpower3_f(float value) {
	return ((value * value) * value);
}
static float FaustShehnaiDSP_faustpower4_f(float value) {
	return (((value * value) * value) * value);
}

#ifndef FAUSTCLASS 
#define FAUSTCLASS FaustShehnaiDSP
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

class FaustShehnaiDSP : public dsp {
	
 private:
	
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider0;
	float fConst2;
	int iVec0[2];
	float fRec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider1;
	float fConst3;
	int iRec3[2];
	float fRec1[2];
	FAUSTFLOAT fHslider2;
	float fRec4[2];
	FAUSTFLOAT fHslider3;
	float fConst4;
	float fConst5;
	float fRec5[2];
	float fConst6;
	FAUSTFLOAT fHslider4;
	float fRec7[2];
	float fConst8;
	float fConst13;
	float fConst14;
	float fConst19;
	float fConst20;
	FAUSTFLOAT fHslider5;
	float fRec15[2];
	float fConst21;
	float fConst22;
	float fVec3[2];
	int iRec17[2];
	float fConst23;
	float fRec16[2];
	float fConst24;
	float fConst25;
	int iRec19[2];
	float fRec18[2];
	float fRec13[2];
	float fConst26;
	float fRec20[2];
	float fVec4[2];
	int IOTA;
	float fVec5[512];
	float fConst27;
	float fRec12[3];
	float fConst28;
	float fRec11[3];
	float fConst30;
	float fConst31;
	float fConst32;
	float fRec10[3];
	float fConst34;
	float fConst35;
	float fConst36;
	float fConst37;
	float fRec9[3];
	float fRec8[3];
	float fConst45;
	float fConst52;
	FAUSTFLOAT fHslider6;
	float fConst54;
	float fConst55;
	float fConst60;
	float fConst61;
	float fConst62;
	float fConst63;
	float fRec21[5];
	
 public:
	
	void metadata(Meta* m) { 
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "0.2");
		m->declare("compile_options", "-lang cpp -es 1 -single -ftz 1");
		m->declare("copyright", "Copyright (c) 2026 Shashank Khare, MIT License");
		m->declare("envelopes.lib/ar:author", "Yann Orlarey, Stéphane Letz");
		m->declare("envelopes.lib/asr:author", "Yann Orlarey, Stéphane Letz");
		m->declare("envelopes.lib/author", "GRAME");
		m->declare("envelopes.lib/copyright", "GRAME");
		m->declare("envelopes.lib/license", "LGPL with exception");
		m->declare("envelopes.lib/name", "Faust Envelope Library");
		m->declare("envelopes.lib/version", "0.1");
		m->declare("filename", "shehnai.dsp");
		m->declare("filters.lib/bandpass0_bandstop1:author", "Julius O. Smith III");
		m->declare("filters.lib/bandpass0_bandstop1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/bandpass0_bandstop1:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/bandpass:author", "Julius O. Smith III");
		m->declare("filters.lib/bandpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/bandpass:license", "MIT-style STK-4.3 license");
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
		m->declare("filters.lib/peak_eq:author", "Julius O. Smith III");
		m->declare("filters.lib/peak_eq:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/peak_eq:license", "MIT-style STK-4.3 license");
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
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LGPL with exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.5");
		m->declare("name", "shehnai");
		m->declare("noises.lib/name", "Faust Noise Generator Library");
		m->declare("noises.lib/version", "0.1");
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
		FaustShehnaiDSPSIG0* sig0 = newFaustShehnaiDSPSIG0();
		sig0->instanceInitFaustShehnaiDSPSIG0(sample_rate);
		sig0->fillFaustShehnaiDSPSIG0(65536, ftbl0FaustShehnaiDSPSIG0);
		deleteFaustShehnaiDSPSIG0(sig0);
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(192000.0f, std::max<float>(1.0f, float(fSampleRate)));
		fConst1 = (44.0999985f / fConst0);
		fConst2 = (1.0f - fConst1);
		fConst3 = (1.0f / std::max<float>(1.0f, (0.0799999982f * fConst0)));
		fConst4 = (1.0f / std::max<float>(1.0f, (0.0700000003f * fConst0)));
		fConst5 = (1.0f / std::max<float>(1.0f, (0.0900000036f * fConst0)));
		fConst6 = (1.0f / fConst0);
		float fConst7 = std::tan((10053.0967f / fConst0));
		fConst8 = (2.0f * (1.0f - (1.0f / FaustShehnaiDSP_faustpower2_f(fConst7))));
		float fConst9 = std::tan((5183.62793f / fConst0));
		float fConst10 = (1.0f / fConst9);
		float fConst11 = (fConst0 * std::sin((10367.2559f / fConst0)));
		float fConst12 = (1633.62817f / fConst11);
		fConst13 = (1.0f / (((fConst10 + fConst12) / fConst9) + 1.0f));
		fConst14 = (2.0f * (1.0f - (1.0f / FaustShehnaiDSP_faustpower2_f(fConst9))));
		float fConst15 = std::tan((2576.10596f / fConst0));
		float fConst16 = (1.0f / fConst15);
		float fConst17 = (fConst0 * std::sin((5152.21191f / fConst0)));
		float fConst18 = (1899.45398f / fConst17);
		fConst19 = (1.0f / (((fConst16 + fConst18) / fConst15) + 1.0f));
		fConst20 = (2.0f * (1.0f - (1.0f / FaustShehnaiDSP_faustpower2_f(fConst15))));
		fConst21 = std::max<float>(1.0f, (0.00200000009f * fConst0));
		fConst22 = (1.0f / fConst21);
		fConst23 = (1.0f / std::max<float>(1.0f, (0.0219999999f * fConst0)));
		fConst24 = std::exp((0.0f - (12.5f / fConst0)));
		fConst25 = (4.65661287e-10f * (1.0f - fConst24));
		fConst26 = (0.25f * fConst0);
		fConst27 = (3.14159274f / fConst0);
		fConst28 = (((fConst16 - fConst18) / fConst15) + 1.0f);
		float fConst29 = (1068.14148f / fConst17);
		fConst30 = (((fConst16 + fConst29) / fConst15) + 1.0f);
		fConst31 = (((fConst16 - fConst29) / fConst15) + 1.0f);
		fConst32 = (((fConst10 - fConst12) / fConst9) + 1.0f);
		float fConst33 = (4877.00537f / fConst11);
		fConst34 = (((fConst10 + fConst33) / fConst9) + 1.0f);
		fConst35 = (((fConst10 - fConst33) / fConst9) + 1.0f);
		fConst36 = (1.0f / fConst7);
		fConst37 = (4084.07056f / (fConst0 * std::sin((20106.1934f / fConst0))));
		float fConst38 = FaustShehnaiDSP_faustpower2_f(fConst6);
		float fConst39 = std::tan((21362.8301f / fConst0));
		float fConst40 = (fConst0 * fConst39);
		float fConst41 = std::sqrt((4.0f * ((FaustShehnaiDSP_faustpower2_f(fConst0) * fConst39) * std::tan((5654.8667f / fConst0)))));
		float fConst42 = FaustShehnaiDSP_faustpower2_f(fConst41);
		float fConst43 = ((2.0f * fConst40) - (0.5f * (fConst42 / fConst40)));
		float fConst44 = FaustShehnaiDSP_faustpower2_f(fConst43);
		fConst45 = (4.0f * fConst44);
		float fConst46 = (fConst45 + (8.0f * fConst42));
		float fConst47 = (fConst6 * fConst42);
		float fConst48 = (2.82842708f * fConst43);
		float fConst49 = (fConst43 / fConst0);
		float fConst50 = (11.3137083f * fConst49);
		float fConst51 = (((fConst38 * (fConst46 + (fConst47 * (fConst47 + fConst48)))) + fConst50) + 16.0f);
		fConst52 = (0.550000012f * (fConst38 / fConst51));
		float fConst53 = (8.0f * fConst44);
		fConst54 = (0.0f - fConst53);
		fConst55 = (1.0f / fConst51);
		float fConst56 = (FaustShehnaiDSP_faustpower3_f(fConst6) * fConst42);
		float fConst57 = (4.0f * fConst47);
		float fConst58 = (5.65685415f * fConst43);
		float fConst59 = (22.6274166f * fConst49);
		fConst60 = ((fConst56 * (fConst57 + fConst58)) + (-64.0f - fConst59));
		fConst61 = ((fConst38 * ((0.0f - (fConst53 + (16.0f * fConst42))) + (6.0f * (fConst38 * FaustShehnaiDSP_faustpower4_f(fConst41))))) + 96.0f);
		fConst62 = ((fConst59 + (fConst56 * (fConst57 - fConst58))) + -64.0f);
		fConst63 = ((fConst38 * (fConst46 + (fConst47 * (fConst47 - fConst48)))) + (16.0f - fConst50));
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.80000000000000004f);
		fHslider3 = FAUSTFLOAT(0.0f);
		fHslider4 = FAUSTFLOAT(5.4000000000000004f);
		fHslider5 = FAUSTFLOAT(440.0f);
		fHslider6 = FAUSTFLOAT(0.25f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; (l0 < 2); l0 = (l0 + 1)) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; (l1 < 2); l1 = (l1 + 1)) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; (l2 < 2); l2 = (l2 + 1)) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; (l3 < 2); l3 = (l3 + 1)) {
			fRec2[l3] = 0.0f;
		}
		for (int l4 = 0; (l4 < 2); l4 = (l4 + 1)) {
			iRec3[l4] = 0;
		}
		for (int l5 = 0; (l5 < 2); l5 = (l5 + 1)) {
			fRec1[l5] = 0.0f;
		}
		for (int l6 = 0; (l6 < 2); l6 = (l6 + 1)) {
			fRec4[l6] = 0.0f;
		}
		for (int l7 = 0; (l7 < 2); l7 = (l7 + 1)) {
			fRec5[l7] = 0.0f;
		}
		for (int l10 = 0; (l10 < 2); l10 = (l10 + 1)) {
			fRec7[l10] = 0.0f;
		}
		for (int l11 = 0; (l11 < 2); l11 = (l11 + 1)) {
			fRec15[l11] = 0.0f;
		}
		for (int l12 = 0; (l12 < 2); l12 = (l12 + 1)) {
			fVec3[l12] = 0.0f;
		}
		for (int l13 = 0; (l13 < 2); l13 = (l13 + 1)) {
			iRec17[l13] = 0;
		}
		for (int l14 = 0; (l14 < 2); l14 = (l14 + 1)) {
			fRec16[l14] = 0.0f;
		}
		for (int l15 = 0; (l15 < 2); l15 = (l15 + 1)) {
			iRec19[l15] = 0;
		}
		for (int l16 = 0; (l16 < 2); l16 = (l16 + 1)) {
			fRec18[l16] = 0.0f;
		}
		for (int l17 = 0; (l17 < 2); l17 = (l17 + 1)) {
			fRec13[l17] = 0.0f;
		}
		for (int l18 = 0; (l18 < 2); l18 = (l18 + 1)) {
			fRec20[l18] = 0.0f;
		}
		for (int l19 = 0; (l19 < 2); l19 = (l19 + 1)) {
			fVec4[l19] = 0.0f;
		}
		IOTA = 0;
		for (int l20 = 0; (l20 < 512); l20 = (l20 + 1)) {
			fVec5[l20] = 0.0f;
		}
		for (int l21 = 0; (l21 < 3); l21 = (l21 + 1)) {
			fRec12[l21] = 0.0f;
		}
		for (int l22 = 0; (l22 < 3); l22 = (l22 + 1)) {
			fRec11[l22] = 0.0f;
		}
		for (int l23 = 0; (l23 < 3); l23 = (l23 + 1)) {
			fRec10[l23] = 0.0f;
		}
		for (int l24 = 0; (l24 < 3); l24 = (l24 + 1)) {
			fRec9[l24] = 0.0f;
		}
		for (int l25 = 0; (l25 < 3); l25 = (l25 + 1)) {
			fRec8[l25] = 0.0f;
		}
		for (int l26 = 0; (l26 < 5); l26 = (l26 + 1)) {
			fRec21[l26] = 0.0f;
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
	
	virtual FaustShehnaiDSP* clone() {
		return new FaustShehnaiDSP();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("shehnai");
		ui_interface->addHorizontalSlider("breath", &fHslider6, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("freq", &fHslider5, FAUSTFLOAT(440.0f), FAUSTFLOAT(240.0f), FAUSTFLOAT(1400.0f), FAUSTFLOAT(0.100000001f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.800000012f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->declare(&fHslider1, "style", "knob");
		ui_interface->addHorizontalSlider("strike", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("velocity", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("vibrato_depth", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0500000007f), FAUSTFLOAT(0.00100000005f));
		ui_interface->addHorizontalSlider("vibrato_rate", &fHslider4, FAUSTFLOAT(5.4000001f), FAUSTFLOAT(2.0f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.100000001f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = (fConst1 * float(fHslider0));
		float fSlow1 = float(fButton0);
		float fSlow2 = float(fHslider1);
		int iSlow3 = (fSlow2 == 1.0f);
		int iSlow4 = (fSlow2 == 3.0f);
		float fThen1 = (iSlow4 ? 0.0379999988f : 0.0120000001f);
		float fSlow5 = std::max<float>(1.0f, (fConst0 * (iSlow3 ? 0.00400000019f : fThen1)));
		int iSlow6 = (fSlow1 == 0.0f);
		float fSlow7 = (fConst1 * float(fHslider2));
		float fSlow8 = float(fHslider3);
		float fSlow9 = std::min<float>(0.219999999f, (10.0f * fSlow8));
		float fSlow10 = (fConst6 * std::max<float>(0.100000001f, float(fHslider4)));
		float fSlow11 = (iSlow4 ? 0.649999976f : 1.0f);
		int iSlow12 = (fSlow2 == 2.0f);
		float fSlow13 = (iSlow12 ? 0.349999994f : 0.550000012f);
		float fSlow14 = (0.00800000038f * float(fHslider5));
		float fSlow15 = (iSlow3 ? 0.00200000009f : 0.00800000038f);
		float fSlow16 = (iSlow12 ? 0.649999976f : 0.449999988f);
		float fSlow17 = (iSlow12 ? 0.0900000036f : 0.200000003f);
		float fSlow18 = (iSlow12 ? 1.0f : 0.0f);
		float fSlow19 = (1.10000002f * fSlow18);
		float fThen11 = (iSlow4 ? 0.0500000007f : 0.349999994f);
		float fSlow20 = (iSlow3 ? 0.850000024f : fThen11);
		float fSlow21 = std::tan((fConst27 * (iSlow12 ? 520.0f : 280.0f)));
		float fSlow22 = (1.0f / fSlow21);
		float fSlow23 = (((fSlow22 + -1.41421354f) / fSlow21) + 1.0f);
		float fSlow24 = FaustShehnaiDSP_faustpower2_f(fSlow21);
		float fSlow25 = (1.0f - (1.0f / fSlow24));
		float fSlow26 = (((fSlow22 + 1.41421354f) / fSlow21) + 1.0f);
		float fSlow27 = (0.0f - (2.0f / fSlow24));
		float fSlow28 = (iSlow12 ? 10.5f : 1.5f);
		int iSlow29 = (fSlow28 > 0.0f);
		float fSlow30 = (fConst37 * std::pow(10.0f, (0.0500000007f * std::fabs(fSlow28))));
		float fSlow31 = (iSlow29 ? fConst37 : fSlow30);
		float fSlow32 = (1.0f - (fConst36 * (fSlow31 - fConst36)));
		float fSlow33 = ((fConst36 * (fConst36 + fSlow31)) + 1.0f);
		float fSlow34 = (iSlow29 ? fSlow30 : fConst37);
		float fSlow35 = ((fConst36 * (fConst36 + fSlow34)) + 1.0f);
		float fSlow36 = (1.0f - (fConst36 * (fSlow34 - fConst36)));
		float fThen17 = (iSlow4 ? 2200.0f : 3100.0f);
		float fSlow37 = std::tan((fConst27 * (iSlow12 ? 8500.0f : fThen17)));
		float fSlow38 = (1.0f / fSlow37);
		float fSlow39 = (((fSlow38 + -1.41421354f) / fSlow37) + 1.0f);
		float fSlow40 = (1.0f - (1.0f / FaustShehnaiDSP_faustpower2_f(fSlow37)));
		float fSlow41 = (((fSlow38 + 1.41421354f) / fSlow37) + 1.0f);
		float fSlow42 = (fConst52 * float(fHslider6));
		float fSlow43 = (0.349999994f * fSlow18);
		for (int i0 = 0; (i0 < count); i0 = (i0 + 1)) {
			iVec0[0] = 1;
			float fTempFTZ0 = (fSlow0 + (fConst2 * fRec0[1]));
			fRec0[0] = ((std::fabs(fTempFTZ0) > 1.17549435e-38f) ? fTempFTZ0 : 0.0f);
			fVec1[0] = fSlow1;
			float fTempFTZ1 = (fSlow1 + (fRec2[1] * float((fVec1[1] >= fSlow1))));
			fRec2[0] = ((std::fabs(fTempFTZ1) > 1.17549435e-38f) ? fTempFTZ1 : 0.0f);
			iRec3[0] = (iSlow6 * (iRec3[1] + 1));
			float fTemp0 = float(iRec3[0]);
			float fTempFTZ2 = ((0.99000001f * fRec1[1]) + (0.00999999978f * std::max<float>(0.0f, (std::min<float>((fRec2[0] / fSlow5), 1.0f) - (fConst3 * fTemp0)))));
			fRec1[0] = ((std::fabs(fTempFTZ2) > 1.17549435e-38f) ? fTempFTZ2 : 0.0f);
			float fTempFTZ3 = (fSlow7 + (fConst2 * fRec4[1]));
			fRec4[0] = ((std::fabs(fTempFTZ3) > 1.17549435e-38f) ? fTempFTZ3 : 0.0f);
			float fTempFTZ4 = ((0.995000005f * fRec5[1]) + (0.00499999989f * std::max<float>(0.0f, (std::min<float>((fConst4 * fRec2[0]), 1.0f) - (fConst5 * fTemp0)))));
			fRec5[0] = ((std::fabs(fTempFTZ4) > 1.17549435e-38f) ? fTempFTZ4 : 0.0f);
			float fTempFTZ5 = (fSlow10 + (fRec7[1] - std::floor((fSlow10 + fRec7[1]))));
			fRec7[0] = ((std::fabs(fTempFTZ5) > 1.17549435e-38f) ? fTempFTZ5 : 0.0f);
			float fTemp1 = (fRec5[0] * ftbl0FaustShehnaiDSPSIG0[int((65536.0f * fRec7[0]))]);
			float fTemp2 = ((fSlow9 * fTemp1) + 1.0f);
			float fTempFTZ6 = (fSlow14 + (0.991999984f * fRec15[1]));
			fRec15[0] = ((std::fabs(fTempFTZ6) > 1.17549435e-38f) ? fTempFTZ6 : 0.0f);
			float fTemp3 = (fSlow1 - fVec1[1]);
			float fTemp4 = (fTemp3 * float((fTemp3 > 0.0f)));
			fVec3[0] = fTemp4;
			iRec17[0] = (((iRec17[1] + (iRec17[1] > 0)) * (fTemp4 <= fVec3[1])) + (fTemp4 > fVec3[1]));
			float fTemp5 = float(iRec17[0]);
			float fTemp6 = std::max<float>(0.0f, std::min<float>((fConst22 * fTemp5), (1.0f - (fConst23 * (fTemp5 - fConst21)))));
			float fTempFTZ7 = ((0.991999984f * fRec16[1]) + (0.00800000038f * fTemp6));
			fRec16[0] = ((std::fabs(fTempFTZ7) > 1.17549435e-38f) ? fTempFTZ7 : 0.0f);
			iRec19[0] = ((1103515245 * iRec19[1]) + 12345);
			float fTemp7 = float(iRec19[0]);
			float fTempFTZ8 = ((fConst24 * fRec18[1]) + (fConst25 * fTemp7));
			fRec18[0] = ((std::fabs(fTempFTZ8) > 1.17549435e-38f) ? fTempFTZ8 : 0.0f);
			float fTemp8 = std::max<float>(120.0f, ((fRec15[0] * (1.0f - (fRec16[0] * fSlow15))) * (((fSlow8 * fTemp1) + (0.00400000019f * fRec18[0])) + 1.0f)));
			float fTemp9 = std::max<float>(1.1920929e-07f, std::fabs(fTemp8));
			float fTemp10 = (fRec13[1] + (fConst6 * fTemp9));
			float fTemp11 = (fTemp10 + -1.0f);
			int iTemp12 = (fTemp11 < 0.0f);
			float fTempFTZ9 = (iTemp12 ? fTemp10 : fTemp11);
			fRec13[0] = ((std::fabs(fTempFTZ9) > 1.17549435e-38f) ? fTempFTZ9 : 0.0f);
			float fThen6 = (fTemp10 + (fTemp11 * (1.0f - (fConst0 / fTemp9))));
			float fTempFTZ10 = (iTemp12 ? fTemp10 : fThen6);
			float fRec14 = ((std::fabs(fTempFTZ10) > 1.17549435e-38f) ? fTempFTZ10 : 0.0f);
			float fTemp13 = std::max<float>(fTemp8, 23.4489498f);
			float fTemp14 = std::max<float>(20.0f, std::fabs(fTemp13));
			float fTemp15 = (fRec20[1] + (fConst6 * fTemp14));
			float fTempFTZ11 = (fTemp15 - std::floor(fTemp15));
			fRec20[0] = ((std::fabs(fTempFTZ11) > 1.17549435e-38f) ? fTempFTZ11 : 0.0f);
			float fTemp16 = FaustShehnaiDSP_faustpower2_f(((2.0f * fRec20[0]) + -1.0f));
			fVec4[0] = fTemp16;
			float fTemp17 = ((float(iVec0[1]) * (fTemp16 - fVec4[1])) / fTemp14);
			fVec5[(IOTA & 511)] = fTemp17;
			float fTemp18 = std::max<float>(0.0f, std::min<float>(2047.0f, (fConst0 * (fSlow17 / fTemp13))));
			int iTemp19 = int(fTemp18);
			float fTemp20 = std::floor(fTemp18);
			float fTemp21 = (fSlow20 * fTemp6);
			float fTempFTZ12 = (float(tanhf(float(std::max<float>(-0.280000001f, (((((fSlow11 * ((fSlow13 * ((2.0f * fRec14) + -1.0f)) + (fConst26 * (fSlow16 * ((fTemp17 - (fVec5[((IOTA - iTemp19) & 511)] * (fTemp20 + (1.0f - fTemp18)))) - ((fTemp18 - fTemp20) * fVec5[((IOTA - (iTemp19 + 1)) & 511)])))))) * ((fSlow19 + fTemp21) + 1.0f)) * ((0.449999988f * fRec0[0]) + 0.75f)) * fTemp2) + 0.150000006f))))) - (((fRec12[2] * fSlow23) + (2.0f * (fRec12[1] * fSlow25))) / fSlow26));
			fRec12[0] = ((std::fabs(fTempFTZ12) > 1.17549435e-38f) ? fTempFTZ12 : 0.0f);
			float fTemp22 = (fConst20 * fRec11[1]);
			float fTempFTZ13 = (((((fRec12[1] * fSlow27) + (fRec12[0] / fSlow24)) + (fRec12[2] / fSlow24)) / fSlow26) - (fConst19 * ((fConst28 * fRec11[2]) + fTemp22)));
			fRec11[0] = ((std::fabs(fTempFTZ13) > 1.17549435e-38f) ? fTempFTZ13 : 0.0f);
			float fTemp23 = (fConst14 * fRec10[1]);
			float fTempFTZ14 = ((fConst19 * ((fTemp22 + (fConst30 * fRec11[0])) + (fConst31 * fRec11[2]))) - (fConst13 * ((fConst32 * fRec10[2]) + fTemp23)));
			fRec10[0] = ((std::fabs(fTempFTZ14) > 1.17549435e-38f) ? fTempFTZ14 : 0.0f);
			float fTemp24 = (fConst8 * fRec9[1]);
			float fTempFTZ15 = ((fConst13 * ((fTemp23 + (fConst34 * fRec10[0])) + (fConst35 * fRec10[2]))) - (((fRec9[2] * fSlow32) + fTemp24) / fSlow33));
			fRec9[0] = ((std::fabs(fTempFTZ15) > 1.17549435e-38f) ? fTempFTZ15 : 0.0f);
			float fTempFTZ16 = ((((fTemp24 + (fRec9[0] * fSlow35)) + (fRec9[2] * fSlow36)) / fSlow33) - (((fRec8[2] * fSlow39) + (2.0f * (fRec8[1] * fSlow40))) / fSlow41));
			fRec8[0] = ((std::fabs(fTempFTZ16) > 1.17549435e-38f) ? fTempFTZ16 : 0.0f);
			float fTempFTZ17 = ((4.65661287e-10f * fTemp7) - (fConst55 * ((((fConst60 * fRec21[1]) + (fConst61 * fRec21[2])) + (fConst62 * fRec21[3])) + (fConst63 * fRec21[4]))));
			fRec21[0] = ((std::fabs(fTempFTZ17) > 1.17549435e-38f) ? fTempFTZ17 : 0.0f);
			output0[i0] = FAUSTFLOAT(std::max<float>(-0.949999988f, std::min<float>(0.949999988f, (1.26999998f * ((((fRec0[0] * fRec1[0]) * fRec4[0]) * fTemp2) * (((fRec8[2] + (fRec8[0] + (2.0f * fRec8[1]))) / fSlow41) + (fSlow42 * ((((fConst54 * fRec21[2]) + (fConst45 * fRec21[0])) + (fConst45 * fRec21[4])) * ((fSlow43 + fTemp21) + 0.180000007f)))))))));
			iVec0[1] = iVec0[0];
			fRec0[1] = fRec0[0];
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
			iRec3[1] = iRec3[0];
			fRec1[1] = fRec1[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec7[1] = fRec7[0];
			fRec15[1] = fRec15[0];
			fVec3[1] = fVec3[0];
			iRec17[1] = iRec17[0];
			fRec16[1] = fRec16[0];
			iRec19[1] = iRec19[0];
			fRec18[1] = fRec18[0];
			fRec13[1] = fRec13[0];
			fRec20[1] = fRec20[0];
			fVec4[1] = fVec4[0];
			IOTA = (IOTA + 1);
			fRec12[2] = fRec12[1];
			fRec12[1] = fRec12[0];
			fRec11[2] = fRec11[1];
			fRec11[1] = fRec11[0];
			fRec10[2] = fRec10[1];
			fRec10[1] = fRec10[0];
			fRec9[2] = fRec9[1];
			fRec9[1] = fRec9[0];
			fRec8[2] = fRec8[1];
			fRec8[1] = fRec8[0];
			for (int j0 = 4; (j0 > 0); j0 = (j0 - 1)) {
				fRec21[j0] = fRec21[(j0 - 1)];
			}
		}
	}

};

#endif
