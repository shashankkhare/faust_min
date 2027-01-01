/* ------------------------------------------------------------
copyright: "Copyright (c) 2026 Shashank Khare, MIT License"
name: "manjira"
Code generated with Faust 2.37.3 (https://faust.grame.fr)
Compilation options: -lang cpp -es 1 -single -ftz 1
------------------------------------------------------------ */

#ifndef  __FaustManjiraDSP_H__
#define  __FaustManjiraDSP_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <float.h>
#include <math.h>

static float FaustManjiraDSP_faustpower2_f(float value) {
	return (value * value);
}

#ifndef FAUSTCLASS 
#define FAUSTCLASS FaustManjiraDSP
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

class FaustManjiraDSP : public dsp {
	
 private:
	
	int fSampleRate;
	float fConst4;
	FAUSTFLOAT fHslider0;
	float fConst6;
	float fConst9;
	float fConst11;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fVec1[2];
	int iRec3[2];
	float fConst12;
	float fConst13;
	int iRec4[2];
	float fConst14;
	float fConst15;
	float fConst16;
	float fRec2[3];
	float fConst17;
	float fConst18;
	float fConst19;
	FAUSTFLOAT fHslider2;
	float fConst20;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fRec1[3];
	float fRec5[3];
	float fRec6[3];
	float fRec7[3];
	float fRec8[3];
	float fRec9[3];
	float fRec10[3];
	float fRec11[3];
	float fRec12[3];
	float fRec13[3];
	float fConst21;
	float fConst22;
	float fConst23;
	float fRec0[3];
	float fConst24;
	
 public:
	
	void metadata(Meta* m) { 
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "0.2");
		m->declare("compile_options", "-lang cpp -es 1 -single -ftz 1");
		m->declare("copyright", "Copyright (c) 2026 Shashank Khare, MIT License");
		m->declare("envelopes.lib/ar:author", "Yann Orlarey, Stéphane Letz");
		m->declare("envelopes.lib/author", "GRAME");
		m->declare("envelopes.lib/copyright", "GRAME");
		m->declare("envelopes.lib/license", "LGPL with exception");
		m->declare("envelopes.lib/name", "Faust Envelope Library");
		m->declare("envelopes.lib/version", "0.1");
		m->declare("filename", "manjira.dsp");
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
		m->declare("filters.lib/name", "Faust Filters Library");
		m->declare("filters.lib/tf2:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/tf2s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2s:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/version", "0.3");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LGPL with exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.5");
		m->declare("name", "manjira");
		m->declare("noises.lib/name", "Faust Noise Generator Library");
		m->declare("noises.lib/version", "0.1");
		m->declare("physmodels.lib/name", "Faust Physical Models Library");
		m->declare("physmodels.lib/version", "0.1");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "0.2");
	}

	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	
	static void classInit(int sample_rate) {
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(192000.0f, std::max<float>(1.0f, float(fSampleRate)));
		float fConst1 = std::tan((4398.22949f / fConst0));
		float fConst2 = (1.0f / fConst1);
		float fConst3 = (((fConst2 + 1.41421354f) / fConst1) + 1.0f);
		fConst4 = (0.219999999f / fConst3);
		float fConst5 = FaustManjiraDSP_faustpower2_f(fConst1);
		fConst6 = (1.0f / fConst5);
		float fConst7 = std::tan((3769.91113f / fConst0));
		float fConst8 = (1.0f / fConst7);
		fConst9 = (1.0f / (((fConst8 + 1.41421354f) / fConst7) + 1.0f));
		float fConst10 = FaustManjiraDSP_faustpower2_f(fConst7);
		fConst11 = (1.0f / fConst10);
		fConst12 = std::max<float>(1.0f, (7.9999998e-05f * fConst0));
		fConst13 = (1.0f / fConst12);
		fConst14 = (1.0f / std::max<float>(1.0f, (0.00179999997f * fConst0)));
		fConst15 = (((fConst8 + -1.41421354f) / fConst7) + 1.0f);
		fConst16 = (2.0f * (1.0f - fConst11));
		fConst17 = (0.0f - (2.0f / fConst10));
		fConst18 = (6.28318548f / fConst0);
		fConst19 = (0.439999998f * fConst0);
		fConst20 = (1.0f / fConst0);
		fConst21 = (1.0f / fConst3);
		fConst22 = (((fConst2 + -1.41421354f) / fConst1) + 1.0f);
		fConst23 = (2.0f * (1.0f - fConst6));
		fConst24 = (0.0f - (2.0f / fConst5));
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.80000000000000004f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(2200.0f);
		fHslider3 = FAUSTFLOAT(0.0f);
		fHslider4 = FAUSTFLOAT(1.0f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; (l0 < 2); l0 = (l0 + 1)) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; (l1 < 2); l1 = (l1 + 1)) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; (l2 < 2); l2 = (l2 + 1)) {
			iRec3[l2] = 0;
		}
		for (int l3 = 0; (l3 < 2); l3 = (l3 + 1)) {
			iRec4[l3] = 0;
		}
		for (int l4 = 0; (l4 < 3); l4 = (l4 + 1)) {
			fRec2[l4] = 0.0f;
		}
		for (int l5 = 0; (l5 < 3); l5 = (l5 + 1)) {
			fRec1[l5] = 0.0f;
		}
		for (int l6 = 0; (l6 < 3); l6 = (l6 + 1)) {
			fRec5[l6] = 0.0f;
		}
		for (int l7 = 0; (l7 < 3); l7 = (l7 + 1)) {
			fRec6[l7] = 0.0f;
		}
		for (int l8 = 0; (l8 < 3); l8 = (l8 + 1)) {
			fRec7[l8] = 0.0f;
		}
		for (int l9 = 0; (l9 < 3); l9 = (l9 + 1)) {
			fRec8[l9] = 0.0f;
		}
		for (int l10 = 0; (l10 < 3); l10 = (l10 + 1)) {
			fRec9[l10] = 0.0f;
		}
		for (int l11 = 0; (l11 < 3); l11 = (l11 + 1)) {
			fRec10[l11] = 0.0f;
		}
		for (int l12 = 0; (l12 < 3); l12 = (l12 + 1)) {
			fRec11[l12] = 0.0f;
		}
		for (int l13 = 0; (l13 < 3); l13 = (l13 + 1)) {
			fRec12[l13] = 0.0f;
		}
		for (int l14 = 0; (l14 < 3); l14 = (l14 + 1)) {
			fRec13[l14] = 0.0f;
		}
		for (int l15 = 0; (l15 < 3); l15 = (l15 + 1)) {
			fRec0[l15] = 0.0f;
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
	
	virtual FaustManjiraDSP* clone() {
		return new FaustManjiraDSP();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("manjira");
		ui_interface->addHorizontalSlider("decay_scale", &fHslider4, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.200000003f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0500000007f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2200.0f), FAUSTFLOAT(1200.0f), FAUSTFLOAT(3600.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(0.800000012f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->addHorizontalSlider("strike", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("velocity", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = (fConst4 * float(fHslider0));
		float fSlow1 = float(fHslider1);
		float fSlow2 = float(fButton0);
		float fSlow3 = std::max<float>(1000.0f, std::min<float>(3800.0f, float(fHslider2)));
		float fSlow4 = std::cos((fConst18 * std::min<float>(fConst19, (1.60099995f * fSlow3))));
		float fSlow5 = float(fHslider4);
		float fElse0 = (0.0649999976f * fSlow5);
		float fSlow6 = ((float(fHslider3) >= 0.5f) ? fElse0 : fSlow5);
		float fSlow7 = std::pow(0.00100000005f, (fConst20 / std::max<float>(0.0250000004f, (1.04999995f * fSlow6))));
		float fSlow8 = (0.0f - (2.0f * fSlow7));
		float fSlow9 = FaustManjiraDSP_faustpower2_f(fSlow7);
		float fSlow10 = std::cos((fConst18 * std::min<float>(fConst19, fSlow3)));
		float fSlow11 = std::pow(0.00100000005f, (fConst20 / std::max<float>(0.0250000004f, (1.45000005f * fSlow6))));
		float fSlow12 = (0.0f - (2.0f * fSlow11));
		float fSlow13 = FaustManjiraDSP_faustpower2_f(fSlow11);
		float fSlow14 = std::cos((fConst18 * std::min<float>(fConst19, (1.00399995f * fSlow3))));
		float fSlow15 = std::pow(0.00100000005f, (fConst20 / std::max<float>(0.0250000004f, (1.35000002f * fSlow6))));
		float fSlow16 = (0.0f - (2.0f * fSlow15));
		float fSlow17 = FaustManjiraDSP_faustpower2_f(fSlow15);
		float fSlow18 = std::cos((fConst18 * std::min<float>(fConst19, (1.59300005f * fSlow3))));
		float fSlow19 = std::pow(0.00100000005f, (fConst20 / std::max<float>(0.0250000004f, (1.14999998f * fSlow6))));
		float fSlow20 = (0.0f - (2.0f * fSlow19));
		float fSlow21 = FaustManjiraDSP_faustpower2_f(fSlow19);
		float fSlow22 = std::cos((fConst18 * std::min<float>(fConst19, (2.13599992f * fSlow3))));
		float fSlow23 = std::pow(0.00100000005f, (fConst20 / std::max<float>(0.0250000004f, (0.879999995f * fSlow6))));
		float fSlow24 = (0.0f - (2.0f * fSlow23));
		float fSlow25 = FaustManjiraDSP_faustpower2_f(fSlow23);
		float fSlow26 = std::cos((fConst18 * std::min<float>(fConst19, (2.65300012f * fSlow3))));
		float fSlow27 = std::pow(0.00100000005f, (fConst20 / std::max<float>(0.0250000004f, (0.680000007f * fSlow6))));
		float fSlow28 = (0.0f - (2.0f * fSlow27));
		float fSlow29 = FaustManjiraDSP_faustpower2_f(fSlow27);
		float fSlow30 = std::cos((fConst18 * std::min<float>(fConst19, (3.1559999f * fSlow3))));
		float fSlow31 = std::pow(0.00100000005f, (fConst20 / std::max<float>(0.0250000004f, (0.5f * fSlow6))));
		float fSlow32 = (0.0f - (2.0f * fSlow31));
		float fSlow33 = FaustManjiraDSP_faustpower2_f(fSlow31);
		float fSlow34 = std::cos((fConst18 * std::min<float>(fConst19, (3.89100003f * fSlow3))));
		float fSlow35 = std::pow(0.00100000005f, (fConst20 / std::max<float>(0.0250000004f, (0.360000014f * fSlow6))));
		float fSlow36 = (0.0f - (2.0f * fSlow35));
		float fSlow37 = FaustManjiraDSP_faustpower2_f(fSlow35);
		float fSlow38 = std::cos((fConst18 * std::min<float>(fConst19, (4.52099991f * fSlow3))));
		float fSlow39 = std::pow(0.00100000005f, (fConst20 / std::max<float>(0.0250000004f, (0.25f * fSlow6))));
		float fSlow40 = (0.0f - (2.0f * fSlow39));
		float fSlow41 = FaustManjiraDSP_faustpower2_f(fSlow39);
		float fSlow42 = std::cos((fConst18 * std::min<float>(fConst19, (5.41200018f * fSlow3))));
		float fSlow43 = std::pow(0.00100000005f, (fConst20 / std::max<float>(0.0250000004f, (0.159999996f * fSlow6))));
		float fSlow44 = (0.0f - (2.0f * fSlow43));
		float fSlow45 = FaustManjiraDSP_faustpower2_f(fSlow43);
		for (int i0 = 0; (i0 < count); i0 = (i0 + 1)) {
			fVec0[0] = fSlow2;
			float fTemp0 = (fSlow2 - fVec0[1]);
			float fTemp1 = (fTemp0 * float((fTemp0 > 0.0f)));
			fVec1[0] = fTemp1;
			iRec3[0] = ((1103515245 * iRec3[1]) + 12345);
			iRec4[0] = (((iRec4[1] + (iRec4[1] > 0)) * (fTemp1 <= fVec1[1])) + (fTemp1 > fVec1[1]));
			float fTemp2 = float(iRec4[0]);
			float fTempFTZ0 = ((fSlow1 * ((0.649999976f * fTemp1) + (3.49245965e-10f * (float(iRec3[0]) * std::max<float>(0.0f, std::min<float>((fConst13 * fTemp2), ((fConst14 * (fConst12 - fTemp2)) + 1.0f))))))) - (fConst9 * ((fConst15 * fRec2[2]) + (fConst16 * fRec2[1]))));
			fRec2[0] = ((std::fabs(fTempFTZ0) > 1.17549435e-38f) ? fTempFTZ0 : 0.0f);
			float fTemp3 = (fConst9 * (((fConst11 * fRec2[0]) + (fConst17 * fRec2[1])) + (fConst11 * fRec2[2])));
			float fTempFTZ1 = (fTemp3 - ((fSlow4 * (fRec1[1] * fSlow8)) + (fSlow9 * fRec1[2])));
			fRec1[0] = ((std::fabs(fTempFTZ1) > 1.17549435e-38f) ? fTempFTZ1 : 0.0f);
			float fTempFTZ2 = (fTemp3 - ((fSlow10 * (fRec5[1] * fSlow12)) + (fSlow13 * fRec5[2])));
			fRec5[0] = ((std::fabs(fTempFTZ2) > 1.17549435e-38f) ? fTempFTZ2 : 0.0f);
			float fTempFTZ3 = (fTemp3 - ((fSlow14 * (fRec6[1] * fSlow16)) + (fSlow17 * fRec6[2])));
			fRec6[0] = ((std::fabs(fTempFTZ3) > 1.17549435e-38f) ? fTempFTZ3 : 0.0f);
			float fTempFTZ4 = (fTemp3 - ((fSlow18 * (fRec7[1] * fSlow20)) + (fSlow21 * fRec7[2])));
			fRec7[0] = ((std::fabs(fTempFTZ4) > 1.17549435e-38f) ? fTempFTZ4 : 0.0f);
			float fTempFTZ5 = (fTemp3 - ((fSlow22 * (fRec8[1] * fSlow24)) + (fSlow25 * fRec8[2])));
			fRec8[0] = ((std::fabs(fTempFTZ5) > 1.17549435e-38f) ? fTempFTZ5 : 0.0f);
			float fTempFTZ6 = (fTemp3 - ((fSlow26 * (fRec9[1] * fSlow28)) + (fSlow29 * fRec9[2])));
			fRec9[0] = ((std::fabs(fTempFTZ6) > 1.17549435e-38f) ? fTempFTZ6 : 0.0f);
			float fTempFTZ7 = (fTemp3 - ((fSlow30 * (fRec10[1] * fSlow32)) + (fSlow33 * fRec10[2])));
			fRec10[0] = ((std::fabs(fTempFTZ7) > 1.17549435e-38f) ? fTempFTZ7 : 0.0f);
			float fTempFTZ8 = (fTemp3 - ((fSlow34 * (fRec11[1] * fSlow36)) + (fSlow37 * fRec11[2])));
			fRec11[0] = ((std::fabs(fTempFTZ8) > 1.17549435e-38f) ? fTempFTZ8 : 0.0f);
			float fTempFTZ9 = (fTemp3 - ((fSlow38 * (fRec12[1] * fSlow40)) + (fSlow41 * fRec12[2])));
			fRec12[0] = ((std::fabs(fTempFTZ9) > 1.17549435e-38f) ? fTempFTZ9 : 0.0f);
			float fTempFTZ10 = (fTemp3 - ((fSlow42 * (fRec13[1] * fSlow44)) + (fSlow45 * fRec13[2])));
			fRec13[0] = ((std::fabs(fTempFTZ10) > 1.17549435e-38f) ? fTempFTZ10 : 0.0f);
			float fTempFTZ11 = (((((((((0.550000012f * (fRec1[0] - fRec1[2])) + (((0.899999976f * (fRec5[0] - fRec5[2])) + (0.75f * (fRec6[0] - fRec6[2]))) + (0.699999988f * (fRec7[0] - fRec7[2])))) + (0.600000024f * (fRec8[0] - fRec8[2]))) + (0.5f * (fRec9[0] - fRec9[2]))) + (0.419999987f * (fRec10[0] - fRec10[2]))) + (0.340000004f * (fRec11[0] - fRec11[2]))) + (0.25999999f * (fRec12[0] - fRec12[2]))) + (0.180000007f * (fRec13[0] - fRec13[2]))) - (fConst21 * ((fConst22 * fRec0[2]) + (fConst23 * fRec0[1]))));
			fRec0[0] = ((std::fabs(fTempFTZ11) > 1.17549435e-38f) ? fTempFTZ11 : 0.0f);
			output0[i0] = FAUSTFLOAT(std::max<float>(-0.949999988f, std::min<float>(0.949999988f, (fSlow0 * (((fConst6 * fRec0[0]) + (fConst24 * fRec0[1])) + (fConst6 * fRec0[2]))))));
			fVec0[1] = fVec0[0];
			fVec1[1] = fVec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
			fRec5[2] = fRec5[1];
			fRec5[1] = fRec5[0];
			fRec6[2] = fRec6[1];
			fRec6[1] = fRec6[0];
			fRec7[2] = fRec7[1];
			fRec7[1] = fRec7[0];
			fRec8[2] = fRec8[1];
			fRec8[1] = fRec8[0];
			fRec9[2] = fRec9[1];
			fRec9[1] = fRec9[0];
			fRec10[2] = fRec10[1];
			fRec10[1] = fRec10[0];
			fRec11[2] = fRec11[1];
			fRec11[1] = fRec11[0];
			fRec12[2] = fRec12[1];
			fRec12[1] = fRec12[0];
			fRec13[2] = fRec13[1];
			fRec13[1] = fRec13[0];
			fRec0[2] = fRec0[1];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
