/* ------------------------------------------------------------
copyright: "Copyright (c) 2026 Shashank Khare, MIT License"
name: "shakuhachi"
Code generated with Faust 2.37.3 (https://faust.grame.fr)
Compilation options: -lang cpp -es 1 -single -ftz 1
------------------------------------------------------------ */

#ifndef  __FaustShakuhachiDSP_H__
#define  __FaustShakuhachiDSP_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

/* link with : "" */
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <float.h>
#include <math.h>

static float FaustShakuhachiDSP_faustpower2_f(float value) {
	return (value * value);
}

#ifndef FAUSTCLASS 
#define FAUSTCLASS FaustShakuhachiDSP
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

class FaustShakuhachiDSP : public dsp {
	
 private:
	
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fRec1[2];
	int iRec2[2];
	float fRec0[2];
	FAUSTFLOAT fHslider0;
	float fRec3[2];
	float fConst3;
	float fConst4;
	float fConst5;
	FAUSTFLOAT fHslider1;
	float fConst6;
	float fRec6[2];
	int iRec8[2];
	float fConst7;
	FAUSTFLOAT fHslider2;
	float fRec9[2];
	float fRec7[3];
	FAUSTFLOAT fHslider3;
	float fRec10[2];
	FAUSTFLOAT fHslider4;
	float fRec11[2];
	float fConst8;
	FAUSTFLOAT fHslider5;
	float fVec1[2];
	float fRec14[2];
	float fRec13[2];
	float fRec12[3];
	int IOTA;
	float fVec2[32768];
	float fRec5[8192];
	float fRec4[2];
	float fConst12;
	FAUSTFLOAT fHslider6;
	float fRec15[2];
	float fConst15;
	float fConst17;
	float fRec18[4];
	float fConst18;
	float fConst19;
	float fRec17[3];
	float fConst20;
	float fConst21;
	float fConst22;
	float fConst23;
	float fRec16[3];
	
 public:
	
	void metadata(Meta* m) { 
		m->declare("compile_options", "-lang cpp -es 1 -single -ftz 1");
		m->declare("copyright", "Copyright (c) 2026 Shashank Khare, MIT License");
		m->declare("delays.lib/name", "Faust Delay Library");
		m->declare("delays.lib/version", "0.1");
		m->declare("envelopes.lib/asr:author", "Yann Orlarey, Stéphane Letz");
		m->declare("envelopes.lib/author", "GRAME");
		m->declare("envelopes.lib/copyright", "GRAME");
		m->declare("envelopes.lib/license", "LGPL with exception");
		m->declare("envelopes.lib/name", "Faust Envelope Library");
		m->declare("envelopes.lib/version", "0.1");
		m->declare("filename", "shakuhachi.dsp");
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
		m->declare("filters.lib/tf1:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/tf1s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1s:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/tf2:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/tf2s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2s:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/version", "0.3");
		m->declare("filters.lib/zero:author", "Julius O. Smith III");
		m->declare("filters.lib/zero:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/zero:license", "MIT-style STK-4.3 license");
		m->declare("fm.lib/copyright", "Copyright (c) 2026 Shashank Khare, MIT License");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LGPL with exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.5");
		m->declare("name", "shakuhachi");
		m->declare("noises.lib/name", "Faust Noise Generator Library");
		m->declare("noises.lib/version", "0.1");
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
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(192000.0f, std::max<float>(1.0f, float(fSampleRate)));
		fConst1 = (1.0f / std::max<float>(1.0f, (0.0599999987f * fConst0)));
		float fConst2 = (1.0f / std::tan((10053.0967f / fConst0)));
		fConst3 = (1.0f / (fConst2 + 1.0f));
		fConst4 = (1.0f - fConst2);
		fConst5 = (44.0999985f / fConst0);
		fConst6 = (1.0f - fConst5);
		fConst7 = (3.14159274f / fConst0);
		fConst8 = (0.5f * fConst0);
		float fConst9 = std::tan((8796.45898f / fConst0));
		float fConst10 = (1.0f / fConst9);
		float fConst11 = (((fConst10 + 1.41421354f) / fConst9) + 1.0f);
		fConst12 = (0.25f / fConst11);
		float fConst13 = std::tan((1099.55737f / fConst0));
		float fConst14 = (1.0f / fConst13);
		fConst15 = (1.0f / (((fConst14 + 1.41421354f) / fConst13) + 1.0f));
		float fConst16 = FaustShakuhachiDSP_faustpower2_f(fConst13);
		fConst17 = (1.0f / fConst16);
		fConst18 = (((fConst14 + -1.41421354f) / fConst13) + 1.0f);
		fConst19 = (2.0f * (1.0f - fConst17));
		fConst20 = (0.0f - (2.0f / fConst16));
		fConst21 = (1.0f / fConst11);
		fConst22 = (((fConst10 + -1.41421354f) / fConst9) + 1.0f);
		fConst23 = (2.0f * (1.0f - (1.0f / FaustShakuhachiDSP_faustpower2_f(fConst9))));
	}
	
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(0.75f);
		fHslider2 = FAUSTFLOAT(440.0f);
		fHslider3 = FAUSTFLOAT(0.17999999999999999f);
		fHslider4 = FAUSTFLOAT(0.025000000000000001f);
		fHslider5 = FAUSTFLOAT(0.0f);
		fHslider6 = FAUSTFLOAT(0.14000000000000001f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; (l0 < 2); l0 = (l0 + 1)) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; (l1 < 2); l1 = (l1 + 1)) {
			fRec1[l1] = 0.0f;
		}
		for (int l2 = 0; (l2 < 2); l2 = (l2 + 1)) {
			iRec2[l2] = 0;
		}
		for (int l3 = 0; (l3 < 2); l3 = (l3 + 1)) {
			fRec0[l3] = 0.0f;
		}
		for (int l4 = 0; (l4 < 2); l4 = (l4 + 1)) {
			fRec3[l4] = 0.0f;
		}
		for (int l5 = 0; (l5 < 2); l5 = (l5 + 1)) {
			fRec6[l5] = 0.0f;
		}
		for (int l6 = 0; (l6 < 2); l6 = (l6 + 1)) {
			iRec8[l6] = 0;
		}
		for (int l7 = 0; (l7 < 2); l7 = (l7 + 1)) {
			fRec9[l7] = 0.0f;
		}
		for (int l8 = 0; (l8 < 3); l8 = (l8 + 1)) {
			fRec7[l8] = 0.0f;
		}
		for (int l9 = 0; (l9 < 2); l9 = (l9 + 1)) {
			fRec10[l9] = 0.0f;
		}
		for (int l10 = 0; (l10 < 2); l10 = (l10 + 1)) {
			fRec11[l10] = 0.0f;
		}
		for (int l11 = 0; (l11 < 2); l11 = (l11 + 1)) {
			fVec1[l11] = 0.0f;
		}
		for (int l12 = 0; (l12 < 2); l12 = (l12 + 1)) {
			fRec14[l12] = 0.0f;
		}
		for (int l13 = 0; (l13 < 2); l13 = (l13 + 1)) {
			fRec13[l13] = 0.0f;
		}
		for (int l14 = 0; (l14 < 3); l14 = (l14 + 1)) {
			fRec12[l14] = 0.0f;
		}
		IOTA = 0;
		for (int l15 = 0; (l15 < 32768); l15 = (l15 + 1)) {
			fVec2[l15] = 0.0f;
		}
		for (int l16 = 0; (l16 < 8192); l16 = (l16 + 1)) {
			fRec5[l16] = 0.0f;
		}
		for (int l17 = 0; (l17 < 2); l17 = (l17 + 1)) {
			fRec4[l17] = 0.0f;
		}
		for (int l18 = 0; (l18 < 2); l18 = (l18 + 1)) {
			fRec15[l18] = 0.0f;
		}
		for (int l19 = 0; (l19 < 4); l19 = (l19 + 1)) {
			fRec18[l19] = 0.0f;
		}
		for (int l20 = 0; (l20 < 3); l20 = (l20 + 1)) {
			fRec17[l20] = 0.0f;
		}
		for (int l21 = 0; (l21 < 3); l21 = (l21 + 1)) {
			fRec16[l21] = 0.0f;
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
	
	virtual FaustShakuhachiDSP* clone() {
		return new FaustShakuhachiDSP();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("shakuhachi");
		ui_interface->addHorizontalSlider("breath_noise", &fHslider6, FAUSTFLOAT(0.140000001f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00100000005f));
		ui_interface->addHorizontalSlider("calibration", &fHslider5, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1200.0f), FAUSTFLOAT(1200.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(440.0f), FAUSTFLOAT(140.0f), FAUSTFLOAT(2000.0f), FAUSTFLOAT(0.100000001f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->addHorizontalSlider("loss", &fHslider4, FAUSTFLOAT(0.0250000004f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00100000005f));
		ui_interface->addHorizontalSlider("mouthPosition", &fHslider3, FAUSTFLOAT(0.180000007f), FAUSTFLOAT(0.00999999978f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00100000005f));
		ui_interface->addHorizontalSlider("pressure", &fHslider1, FAUSTFLOAT(0.75f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00100000005f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = (fSlow0 == 0.0f);
		float fSlow2 = (0.970000029f * float(fHslider0));
		float fSlow3 = (fConst5 * float(fHslider1));
		float fSlow4 = (0.00499999989f * float(fHslider2));
		float fSlow5 = (fConst5 * float(fHslider3));
		float fSlow6 = (fConst5 * float(fHslider4));
		float fSlow7 = (0.000833333354f * float(fHslider5));
		float fSlow8 = (fConst8 * std::pow(2.0f, (-1.0f * fSlow7)));
		float fSlow9 = (fConst8 * std::pow(2.0f, (0.0f - fSlow7)));
		float fSlow10 = (2.5f * std::pow(2.0f, fSlow7));
		float fSlow11 = (fConst5 * float(fHslider6));
		for (int i0 = 0; (i0 < count); i0 = (i0 + 1)) {
			fVec0[0] = fSlow0;
			float fTempFTZ0 = (fSlow0 + (fRec1[1] * float((fVec0[1] >= fSlow0))));
			fRec1[0] = ((std::fabs(fTempFTZ0) > 1.17549435e-38f) ? fTempFTZ0 : 0.0f);
			iRec2[0] = (iSlow1 * (iRec2[1] + 1));
			float fTempFTZ1 = ((0.995000005f * fRec0[1]) + (0.00499999989f * std::max<float>(0.0f, (std::min<float>((fConst1 * fRec1[0]), 1.0f) - (fConst1 * float(iRec2[0]))))));
			fRec0[0] = ((std::fabs(fTempFTZ1) > 1.17549435e-38f) ? fTempFTZ1 : 0.0f);
			float fTempFTZ2 = (fSlow2 + (0.0299999993f * fRec3[1]));
			fRec3[0] = ((std::fabs(fTempFTZ2) > 1.17549435e-38f) ? fTempFTZ2 : 0.0f);
			float fTempFTZ3 = (fSlow3 + (fConst6 * fRec6[1]));
			fRec6[0] = ((std::fabs(fTempFTZ3) > 1.17549435e-38f) ? fTempFTZ3 : 0.0f);
			iRec8[0] = ((1103515245 * iRec8[1]) + 12345);
			float fTemp0 = (4.65661287e-10f * float(iRec8[0]));
			float fTempFTZ4 = (fSlow4 + (0.995000005f * fRec9[1]));
			fRec9[0] = ((std::fabs(fTempFTZ4) > 1.17549435e-38f) ? fTempFTZ4 : 0.0f);
			float fTemp1 = std::tan((fConst7 * std::max<float>(40.0f, (0.600000024f * fRec9[0]))));
			float fTemp2 = (1.0f / fTemp1);
			float fTemp3 = FaustShakuhachiDSP_faustpower2_f(fTemp1);
			float fTemp4 = (((fTemp2 + 1.41421354f) / fTemp1) + 1.0f);
			float fTempFTZ5 = (fTemp0 - (((fRec7[2] * (((fTemp2 + -1.41421354f) / fTemp1) + 1.0f)) + (2.0f * (fRec7[1] * (1.0f - (1.0f / fTemp3))))) / fTemp4));
			fRec7[0] = ((std::fabs(fTempFTZ5) > 1.17549435e-38f) ? fTempFTZ5 : 0.0f);
			float fTempFTZ6 = (fSlow5 + (fConst6 * fRec10[1]));
			fRec10[0] = ((std::fabs(fTempFTZ6) > 1.17549435e-38f) ? fTempFTZ6 : 0.0f);
			float fTemp5 = (float(tanhf(float((2.0f * (fRec6[0] * fRec0[0]))))) * ((((((fRec7[1] * (0.0f - (2.0f / fTemp3))) + (fRec7[0] / fTemp3)) + (fRec7[2] / fTemp3)) * ((0.100000001f * std::pow(fRec10[0], 2.0f)) + 0.200000003f)) / fTemp4) + 1.0f));
			float fTempFTZ7 = (fSlow6 + (fConst6 * fRec11[1]));
			fRec11[0] = ((std::fabs(fTempFTZ7) > 1.17549435e-38f) ? fTempFTZ7 : 0.0f);
			float fTemp6 = (0.99000001f - (0.0399999991f * fRec11[0]));
			float fTemp7 = std::max<float>(40.0f, fRec9[0]);
			float fTemp8 = fRec5[((IOTA - (std::min<int>(16384, std::max<int>(0, int((std::max<float>(0.600000024f, ((fSlow8 / fTemp7) + -2.5f)) + -0.499989986f)))) + 1)) & 8191)];
			fVec1[0] = fTemp8;
			float fTemp9 = std::max<float>(0.600000024f, ((fSlow9 / fTemp7) + -2.5f));
			float fTemp10 = std::floor((fTemp9 + -0.499989986f));
			float fTempFTZ8 = (fVec1[1] - (((fTemp10 + (1.0f - fTemp9)) * (fRec14[1] - fTemp8)) / (fTemp9 + (1.0f - fTemp10))));
			fRec14[0] = ((std::fabs(fTempFTZ8) > 1.17549435e-38f) ? fTempFTZ8 : 0.0f);
			float fTempFTZ9 = ((fRec14[0] + (0.995000005f * fRec13[1])) - fRec14[1]);
			fRec13[0] = ((std::fabs(fTempFTZ9) > 1.17549435e-38f) ? fTempFTZ9 : 0.0f);
			float fTemp11 = std::tan((fConst7 * std::min<float>((8500.0f - (6500.0f * fRec11[0])), std::max<float>((fSlow10 * fRec9[0]), 100.0f))));
			float fTemp12 = (1.0f / fTemp11);
			float fTemp13 = (((fTemp12 + 1.41421354f) / fTemp11) + 1.0f);
			float fTempFTZ10 = (fRec13[0] - (((fRec12[2] * (((fTemp12 + -1.41421354f) / fTemp11) + 1.0f)) + (2.0f * (fRec12[1] * (1.0f - (1.0f / FaustShakuhachiDSP_faustpower2_f(fTemp11)))))) / fTemp13));
			fRec12[0] = ((std::fabs(fTempFTZ10) > 1.17549435e-38f) ? fTempFTZ10 : 0.0f);
			float fTemp14 = ((0.5f * fTemp5) - ((fTemp6 * (fRec12[2] + (fRec12[0] + (2.0f * fRec12[1])))) / fTemp13));
			fVec2[(IOTA & 32767)] = fTemp14;
			float fTemp15 = std::max<float>(0.0f, (fSlow9 * (std::max<float>(0.0199999996f, (0.449999988f * fRec10[0])) / fTemp7)));
			int iTemp16 = int(fTemp15);
			float fTemp17 = std::floor(fTemp15);
			float fTempFTZ11 = ((4.85714293f * (float(tanhf(float((0.349999994f * std::max<float>(-1.5f, std::min<float>(1.5f, ((fVec2[((IOTA - std::min<int>(16385, std::max<int>(0, iTemp16))) & 32767)] * (fTemp17 + (1.0f - fTemp15))) + ((fTemp15 - fTemp17) * fVec2[((IOTA - std::min<int>(16385, std::max<int>(0, (iTemp16 + 1)))) & 32767)])))))))) / fTemp6)) + (4.99999987e-05f * fTemp5));
			fRec5[(IOTA & 8191)] = ((std::fabs(fTempFTZ11) > 1.17549435e-38f) ? fTempFTZ11 : 0.0f);
			float fTempFTZ12 = (0.0f - (fConst3 * ((fConst4 * fRec4[1]) - (fRec5[((IOTA - 0) & 8191)] + fRec5[((IOTA - 1) & 8191)]))));
			fRec4[0] = ((std::fabs(fTempFTZ12) > 1.17549435e-38f) ? fTempFTZ12 : 0.0f);
			float fTempFTZ13 = (fSlow11 + (fConst6 * fRec15[1]));
			fRec15[0] = ((std::fabs(fTempFTZ13) > 1.17549435e-38f) ? fTempFTZ13 : 0.0f);
			float fTempFTZ14 = (((0.522189379f * fRec18[3]) + (fTemp0 + (2.49495602f * fRec18[1]))) - (2.0172658f * fRec18[2]));
			fRec18[0] = ((std::fabs(fTempFTZ14) > 1.17549435e-38f) ? fTempFTZ14 : 0.0f);
			float fTempFTZ15 = (((0.0499220341f * fRec18[0]) + (0.0506126992f * fRec18[2])) - (((0.0959935337f * fRec18[1]) + (0.00440878607f * fRec18[3])) + (fConst15 * ((fConst18 * fRec17[2]) + (fConst19 * fRec17[1])))));
			fRec17[0] = ((std::fabs(fTempFTZ15) > 1.17549435e-38f) ? fTempFTZ15 : 0.0f);
			float fTempFTZ16 = ((fConst15 * (((fConst17 * fRec17[0]) + (fConst20 * fRec17[1])) + (fConst17 * fRec17[2]))) - (fConst21 * ((fConst22 * fRec16[2]) + (fConst23 * fRec16[1]))));
			fRec16[0] = ((std::fabs(fTempFTZ16) > 1.17549435e-38f) ? fTempFTZ16 : 0.0f);
			output0[i0] = FAUSTFLOAT(std::min<float>(1.0f, std::max<float>(-1.0f, (0.271578193f * ((fRec0[0] * fRec3[0]) * (fRec4[0] + (fConst12 * ((fRec0[0] * fRec15[0]) * (fRec16[2] + (fRec16[0] + (2.0f * fRec16[1])))))))))));
			fVec0[1] = fVec0[0];
			fRec1[1] = fRec1[0];
			iRec2[1] = iRec2[0];
			fRec0[1] = fRec0[0];
			fRec3[1] = fRec3[0];
			fRec6[1] = fRec6[0];
			iRec8[1] = iRec8[0];
			fRec9[1] = fRec9[0];
			fRec7[2] = fRec7[1];
			fRec7[1] = fRec7[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fVec1[1] = fVec1[0];
			fRec14[1] = fRec14[0];
			fRec13[1] = fRec13[0];
			fRec12[2] = fRec12[1];
			fRec12[1] = fRec12[0];
			IOTA = (IOTA + 1);
			fRec4[1] = fRec4[0];
			fRec15[1] = fRec15[0];
			for (int j0 = 3; (j0 > 0); j0 = (j0 - 1)) {
				fRec18[j0] = fRec18[(j0 - 1)];
			}
			fRec17[2] = fRec17[1];
			fRec17[1] = fRec17[0];
			fRec16[2] = fRec16[1];
			fRec16[1] = fRec16[0];
		}
	}

};

#endif
