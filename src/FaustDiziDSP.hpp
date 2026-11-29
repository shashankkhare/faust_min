/* ------------------------------------------------------------
copyright: "Copyright (c) 2026 Shashank Khare, MIT License"
name: "dizi"
Code generated with Faust 2.37.3 (https://faust.grame.fr)
Compilation options: -lang cpp -es 1 -single -ftz 1
------------------------------------------------------------ */

#ifndef  __FaustDiziDSP_H__
#define  __FaustDiziDSP_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

/* link with : "" */
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <float.h>
#include <math.h>

class FaustDiziDSPSIG0 {
	
  private:
	
	int iVec1[2];
	int iRec10[2];
	
  public:
	
	int getNumInputsFaustDiziDSPSIG0() {
		return 0;
	}
	int getNumOutputsFaustDiziDSPSIG0() {
		return 1;
	}
	
	void instanceInitFaustDiziDSPSIG0(int sample_rate) {
		for (int l9 = 0; (l9 < 2); l9 = (l9 + 1)) {
			iVec1[l9] = 0;
		}
		for (int l10 = 0; (l10 < 2); l10 = (l10 + 1)) {
			iRec10[l10] = 0;
		}
	}
	
	void fillFaustDiziDSPSIG0(int count, float* table) {
		for (int i1 = 0; (i1 < count); i1 = (i1 + 1)) {
			iVec1[0] = 1;
			iRec10[0] = ((iVec1[1] + iRec10[1]) % 65536);
			table[i1] = std::sin((9.58738019e-05f * float(iRec10[0])));
			iVec1[1] = iVec1[0];
			iRec10[1] = iRec10[0];
		}
	}

};

static FaustDiziDSPSIG0* newFaustDiziDSPSIG0() { return (FaustDiziDSPSIG0*)new FaustDiziDSPSIG0(); }
static void deleteFaustDiziDSPSIG0(FaustDiziDSPSIG0* dsp) { delete dsp; }

static float ftbl0FaustDiziDSPSIG0[65536];
static float FaustDiziDSP_faustpower2_f(float value) {
	return (value * value);
}

#ifndef FAUSTCLASS 
#define FAUSTCLASS FaustDiziDSP
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

class FaustDiziDSP : public dsp {
	
 private:
	
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fRec1[2];
	float fConst2;
	int iRec2[2];
	float fRec0[2];
	float fConst3;
	FAUSTFLOAT fHslider0;
	float fConst4;
	float fRec3[2];
	FAUSTFLOAT fHslider1;
	float fRec5[2];
	int iRec7[2];
	float fConst5;
	FAUSTFLOAT fHslider2;
	float fRec8[2];
	FAUSTFLOAT fHslider3;
	float fRec9[2];
	float fConst6;
	float fRec11[2];
	float fRec6[3];
	FAUSTFLOAT fHslider4;
	float fRec12[2];
	FAUSTFLOAT fHslider5;
	float fRec13[2];
	float fConst7;
	FAUSTFLOAT fHslider6;
	float fVec2[2];
	float fRec16[2];
	float fRec15[2];
	float fRec14[3];
	int IOTA;
	float fVec3[32768];
	float fRec4[8192];
	FAUSTFLOAT fHslider7;
	float fRec17[2];
	float fRec19[2];
	FAUSTFLOAT fHslider8;
	float fRec20[2];
	float fRec18[3];
	float fConst11;
	FAUSTFLOAT fHslider9;
	float fRec21[2];
	float fConst14;
	float fConst16;
	float fRec24[4];
	float fConst17;
	float fConst18;
	float fRec23[3];
	float fConst19;
	float fConst20;
	float fConst21;
	float fConst22;
	float fRec22[3];
	
 public:
	
	void metadata(Meta* m) { 
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "0.2");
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
		m->declare("filename", "dizi.dsp");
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
		m->declare("filters.lib/tf1:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1:license", "MIT-style STK-4.3 license");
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
		m->declare("name", "dizi");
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
		FaustDiziDSPSIG0* sig0 = newFaustDiziDSPSIG0();
		sig0->instanceInitFaustDiziDSPSIG0(sample_rate);
		sig0->fillFaustDiziDSPSIG0(65536, ftbl0FaustDiziDSPSIG0);
		deleteFaustDiziDSPSIG0(sig0);
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(192000.0f, std::max<float>(1.0f, float(fSampleRate)));
		fConst1 = (1.0f / std::max<float>(1.0f, (0.0350000001f * fConst0)));
		fConst2 = (1.0f / std::max<float>(1.0f, (0.0500000007f * fConst0)));
		fConst3 = (44.0999985f / fConst0);
		fConst4 = (1.0f - fConst3);
		fConst5 = (3.14159274f / fConst0);
		fConst6 = (5.5f / fConst0);
		fConst7 = (0.5f * fConst0);
		float fConst8 = std::tan((10995.5742f / fConst0));
		float fConst9 = (1.0f / fConst8);
		float fConst10 = (((fConst9 + 1.41421354f) / fConst8) + 1.0f);
		fConst11 = (0.25f / fConst10);
		float fConst12 = std::tan((1256.63708f / fConst0));
		float fConst13 = (1.0f / fConst12);
		fConst14 = (1.0f / (((fConst13 + 1.41421354f) / fConst12) + 1.0f));
		float fConst15 = FaustDiziDSP_faustpower2_f(fConst12);
		fConst16 = (1.0f / fConst15);
		fConst17 = (((fConst13 + -1.41421354f) / fConst12) + 1.0f);
		fConst18 = (2.0f * (1.0f - fConst16));
		fConst19 = (0.0f - (2.0f / fConst15));
		fConst20 = (1.0f / fConst10);
		fConst21 = (((fConst9 + -1.41421354f) / fConst8) + 1.0f);
		fConst22 = (2.0f * (1.0f - (1.0f / FaustDiziDSP_faustpower2_f(fConst8))));
	}
	
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(0.75f);
		fHslider2 = FAUSTFLOAT(440.0f);
		fHslider3 = FAUSTFLOAT(0.0f);
		fHslider4 = FAUSTFLOAT(0.14999999999999999f);
		fHslider5 = FAUSTFLOAT(0.02f);
		fHslider6 = FAUSTFLOAT(0.0f);
		fHslider7 = FAUSTFLOAT(0.34999999999999998f);
		fHslider8 = FAUSTFLOAT(2200.0f);
		fHslider9 = FAUSTFLOAT(0.080000000000000002f);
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
			fRec5[l5] = 0.0f;
		}
		for (int l6 = 0; (l6 < 2); l6 = (l6 + 1)) {
			iRec7[l6] = 0;
		}
		for (int l7 = 0; (l7 < 2); l7 = (l7 + 1)) {
			fRec8[l7] = 0.0f;
		}
		for (int l8 = 0; (l8 < 2); l8 = (l8 + 1)) {
			fRec9[l8] = 0.0f;
		}
		for (int l11 = 0; (l11 < 2); l11 = (l11 + 1)) {
			fRec11[l11] = 0.0f;
		}
		for (int l12 = 0; (l12 < 3); l12 = (l12 + 1)) {
			fRec6[l12] = 0.0f;
		}
		for (int l13 = 0; (l13 < 2); l13 = (l13 + 1)) {
			fRec12[l13] = 0.0f;
		}
		for (int l14 = 0; (l14 < 2); l14 = (l14 + 1)) {
			fRec13[l14] = 0.0f;
		}
		for (int l15 = 0; (l15 < 2); l15 = (l15 + 1)) {
			fVec2[l15] = 0.0f;
		}
		for (int l16 = 0; (l16 < 2); l16 = (l16 + 1)) {
			fRec16[l16] = 0.0f;
		}
		for (int l17 = 0; (l17 < 2); l17 = (l17 + 1)) {
			fRec15[l17] = 0.0f;
		}
		for (int l18 = 0; (l18 < 3); l18 = (l18 + 1)) {
			fRec14[l18] = 0.0f;
		}
		IOTA = 0;
		for (int l19 = 0; (l19 < 32768); l19 = (l19 + 1)) {
			fVec3[l19] = 0.0f;
		}
		for (int l20 = 0; (l20 < 8192); l20 = (l20 + 1)) {
			fRec4[l20] = 0.0f;
		}
		for (int l21 = 0; (l21 < 2); l21 = (l21 + 1)) {
			fRec17[l21] = 0.0f;
		}
		for (int l22 = 0; (l22 < 2); l22 = (l22 + 1)) {
			fRec19[l22] = 0.0f;
		}
		for (int l23 = 0; (l23 < 2); l23 = (l23 + 1)) {
			fRec20[l23] = 0.0f;
		}
		for (int l24 = 0; (l24 < 3); l24 = (l24 + 1)) {
			fRec18[l24] = 0.0f;
		}
		for (int l25 = 0; (l25 < 2); l25 = (l25 + 1)) {
			fRec21[l25] = 0.0f;
		}
		for (int l26 = 0; (l26 < 4); l26 = (l26 + 1)) {
			fRec24[l26] = 0.0f;
		}
		for (int l27 = 0; (l27 < 3); l27 = (l27 + 1)) {
			fRec23[l27] = 0.0f;
		}
		for (int l28 = 0; (l28 < 3); l28 = (l28 + 1)) {
			fRec22[l28] = 0.0f;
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
	
	virtual FaustDiziDSP* clone() {
		return new FaustDiziDSP();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("dizi");
		ui_interface->addHorizontalSlider("breathiness", &fHslider9, FAUSTFLOAT(0.0799999982f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("buzzFrequency", &fHslider8, FAUSTFLOAT(2200.0f), FAUSTFLOAT(800.0f), FAUSTFLOAT(4000.0f), FAUSTFLOAT(10.0f));
		ui_interface->addHorizontalSlider("buzzIntensity", &fHslider7, FAUSTFLOAT(0.349999994f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00100000005f));
		ui_interface->addHorizontalSlider("calibration", &fHslider6, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1200.0f), FAUSTFLOAT(1200.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(440.0f), FAUSTFLOAT(290.0f), FAUSTFLOAT(2000.0f), FAUSTFLOAT(0.100000001f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->addHorizontalSlider("loss", &fHslider5, FAUSTFLOAT(0.0199999996f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00100000005f));
		ui_interface->addHorizontalSlider("mouthPosition", &fHslider4, FAUSTFLOAT(0.150000006f), FAUSTFLOAT(0.00999999978f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00100000005f));
		ui_interface->addHorizontalSlider("pressure", &fHslider1, FAUSTFLOAT(0.75f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00100000005f));
		ui_interface->addHorizontalSlider("vibrato", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = (fSlow0 == 0.0f);
		float fSlow2 = (fConst3 * float(fHslider0));
		float fSlow3 = (fConst3 * float(fHslider1));
		float fSlow4 = (0.00499999989f * float(fHslider2));
		float fSlow5 = (fConst3 * float(fHslider3));
		float fSlow6 = (fConst3 * float(fHslider4));
		float fSlow7 = (fConst3 * float(fHslider5));
		float fSlow8 = (0.000833333354f * float(fHslider6));
		float fSlow9 = (fConst7 * std::pow(2.0f, (-1.0f * fSlow8)));
		float fSlow10 = (fConst7 * std::pow(2.0f, (0.0f - fSlow8)));
		float fSlow11 = (2.5f * std::pow(2.0f, fSlow8));
		float fSlow12 = (fConst3 * float(fHslider7));
		float fSlow13 = (fConst3 * float(fHslider8));
		float fSlow14 = (fConst3 * float(fHslider9));
		for (int i0 = 0; (i0 < count); i0 = (i0 + 1)) {
			fVec0[0] = fSlow0;
			float fTempFTZ0 = (fSlow0 + (fRec1[1] * float((fVec0[1] >= fSlow0))));
			fRec1[0] = ((std::fabs(fTempFTZ0) > 1.17549435e-38f) ? fTempFTZ0 : 0.0f);
			iRec2[0] = (iSlow1 * (iRec2[1] + 1));
			float fTempFTZ1 = ((0.995000005f * fRec0[1]) + (0.00499999989f * std::max<float>(0.0f, (std::min<float>((fConst1 * fRec1[0]), 1.0f) - (fConst2 * float(iRec2[0]))))));
			fRec0[0] = ((std::fabs(fTempFTZ1) > 1.17549435e-38f) ? fTempFTZ1 : 0.0f);
			float fTempFTZ2 = (fSlow2 + (fConst4 * fRec3[1]));
			fRec3[0] = ((std::fabs(fTempFTZ2) > 1.17549435e-38f) ? fTempFTZ2 : 0.0f);
			float fTempFTZ3 = (fSlow3 + (fConst4 * fRec5[1]));
			fRec5[0] = ((std::fabs(fTempFTZ3) > 1.17549435e-38f) ? fTempFTZ3 : 0.0f);
			iRec7[0] = ((1103515245 * iRec7[1]) + 12345);
			float fTemp0 = (4.65661287e-10f * float(iRec7[0]));
			float fTempFTZ4 = (fSlow4 + (0.995000005f * fRec8[1]));
			fRec8[0] = ((std::fabs(fTempFTZ4) > 1.17549435e-38f) ? fTempFTZ4 : 0.0f);
			float fTempFTZ5 = (fSlow5 + (fConst4 * fRec9[1]));
			fRec9[0] = ((std::fabs(fTempFTZ5) > 1.17549435e-38f) ? fTempFTZ5 : 0.0f);
			float fTempFTZ6 = (fConst6 + (fRec11[1] - std::floor((fConst6 + fRec11[1]))));
			fRec11[0] = ((std::fabs(fTempFTZ6) > 1.17549435e-38f) ? fTempFTZ6 : 0.0f);
			float fTemp1 = (fRec8[0] * ((0.0149999997f * (fRec9[0] * ftbl0FaustDiziDSPSIG0[int((65536.0f * fRec11[0]))])) + 1.0f));
			float fTemp2 = std::tan((fConst5 * std::max<float>(40.0f, (0.600000024f * fTemp1))));
			float fTemp3 = (1.0f / fTemp2);
			float fTemp4 = FaustDiziDSP_faustpower2_f(fTemp2);
			float fTemp5 = (((fTemp3 + 1.41421354f) / fTemp2) + 1.0f);
			float fTempFTZ7 = (fTemp0 - (((fRec6[2] * (((fTemp3 + -1.41421354f) / fTemp2) + 1.0f)) + (2.0f * (fRec6[1] * (1.0f - (1.0f / fTemp4))))) / fTemp5));
			fRec6[0] = ((std::fabs(fTempFTZ7) > 1.17549435e-38f) ? fTempFTZ7 : 0.0f);
			float fTempFTZ8 = (fSlow6 + (fConst4 * fRec12[1]));
			fRec12[0] = ((std::fabs(fTempFTZ8) > 1.17549435e-38f) ? fTempFTZ8 : 0.0f);
			float fTemp6 = (float(tanhf(float((2.0f * (fRec5[0] * fRec0[0]))))) * ((((((fRec6[1] * (0.0f - (2.0f / fTemp4))) + (fRec6[0] / fTemp4)) + (fRec6[2] / fTemp4)) * ((0.100000001f * std::pow(fRec12[0], 2.0f)) + 0.200000003f)) / fTemp5) + 1.0f));
			float fTempFTZ9 = (fSlow7 + (fConst4 * fRec13[1]));
			fRec13[0] = ((std::fabs(fTempFTZ9) > 1.17549435e-38f) ? fTempFTZ9 : 0.0f);
			float fTemp7 = (0.99000001f - (0.0399999991f * fRec13[0]));
			float fTemp8 = std::max<float>(40.0f, fTemp1);
			float fTemp9 = fRec4[((IOTA - (std::min<int>(16384, std::max<int>(0, int((std::max<float>(0.600000024f, ((fSlow9 / fTemp8) + -2.5f)) + -0.499989986f)))) + 1)) & 8191)];
			fVec2[0] = fTemp9;
			float fTemp10 = std::max<float>(0.600000024f, ((fSlow10 / fTemp8) + -2.5f));
			float fTemp11 = std::floor((fTemp10 + -0.499989986f));
			float fTempFTZ10 = (fVec2[1] - (((fTemp11 + (1.0f - fTemp10)) * (fRec16[1] - fTemp9)) / (fTemp10 + (1.0f - fTemp11))));
			fRec16[0] = ((std::fabs(fTempFTZ10) > 1.17549435e-38f) ? fTempFTZ10 : 0.0f);
			float fTempFTZ11 = ((fRec16[0] + (0.995000005f * fRec15[1])) - fRec16[1]);
			fRec15[0] = ((std::fabs(fTempFTZ11) > 1.17549435e-38f) ? fTempFTZ11 : 0.0f);
			float fTemp12 = std::tan((fConst5 * std::min<float>((8500.0f - (6500.0f * fRec13[0])), std::max<float>((fSlow11 * fTemp1), 100.0f))));
			float fTemp13 = (1.0f / fTemp12);
			float fTemp14 = (((fTemp13 + 1.41421354f) / fTemp12) + 1.0f);
			float fTempFTZ12 = (fRec15[0] - (((fRec14[2] * (((fTemp13 + -1.41421354f) / fTemp12) + 1.0f)) + (2.0f * (fRec14[1] * (1.0f - (1.0f / FaustDiziDSP_faustpower2_f(fTemp12)))))) / fTemp14));
			fRec14[0] = ((std::fabs(fTempFTZ12) > 1.17549435e-38f) ? fTempFTZ12 : 0.0f);
			float fTemp15 = ((0.5f * fTemp6) - ((fTemp7 * (fRec14[2] + (fRec14[0] + (2.0f * fRec14[1])))) / fTemp14));
			fVec3[(IOTA & 32767)] = fTemp15;
			float fTemp16 = std::max<float>(0.0f, (fSlow10 * (std::max<float>(0.0199999996f, (0.449999988f * fRec12[0])) / fTemp8)));
			int iTemp17 = int(fTemp16);
			float fTemp18 = std::floor(fTemp16);
			float fTempFTZ13 = ((4.85714293f * (float(tanhf(float((0.349999994f * std::max<float>(-1.5f, std::min<float>(1.5f, ((fVec3[((IOTA - std::min<int>(16385, std::max<int>(0, iTemp17))) & 32767)] * (fTemp18 + (1.0f - fTemp16))) + ((fTemp16 - fTemp18) * fVec3[((IOTA - std::min<int>(16385, std::max<int>(0, (iTemp17 + 1)))) & 32767)])))))))) / fTemp7)) + (4.99999987e-05f * fTemp6));
			fRec4[(IOTA & 8191)] = ((std::fabs(fTempFTZ13) > 1.17549435e-38f) ? fTempFTZ13 : 0.0f);
			float fTemp19 = fRec4[((IOTA - 0) & 8191)];
			float fTempFTZ14 = (fSlow12 + (fConst4 * fRec17[1]));
			fRec17[0] = ((std::fabs(fTempFTZ14) > 1.17549435e-38f) ? fTempFTZ14 : 0.0f);
			float fTempFTZ15 = ((fTemp19 + (0.995000005f * fRec19[1])) - fRec4[((IOTA - 1) & 8191)]);
			fRec19[0] = ((std::fabs(fTempFTZ15) > 1.17549435e-38f) ? fTempFTZ15 : 0.0f);
			float fTempFTZ16 = (fSlow13 + (fConst4 * fRec20[1]));
			fRec20[0] = ((std::fabs(fTempFTZ16) > 1.17549435e-38f) ? fTempFTZ16 : 0.0f);
			float fTemp20 = std::tan((fConst5 * fRec20[0]));
			float fTemp21 = (1.0f / fTemp20);
			float fTemp22 = (((fTemp21 + 0.25f) / fTemp20) + 1.0f);
			float fTempFTZ17 = (float(tanhf(float((fRec19[0] * ((((1.5f * fRec17[0]) + 1.0f) + (2.0f * (fRec17[0] * std::fabs(fRec19[0])))) + (3.0f * (fRec17[0] * FaustDiziDSP_faustpower2_f(fRec19[0])))))))) - (((fRec18[2] * (((fTemp21 + -0.25f) / fTemp20) + 1.0f)) + (2.0f * (fRec18[1] * (1.0f - (1.0f / FaustDiziDSP_faustpower2_f(fTemp20)))))) / fTemp22));
			fRec18[0] = ((std::fabs(fTempFTZ17) > 1.17549435e-38f) ? fTempFTZ17 : 0.0f);
			float fTemp23 = (fTemp20 * fTemp22);
			float fTempFTZ18 = (fSlow14 + (fConst4 * fRec21[1]));
			fRec21[0] = ((std::fabs(fTempFTZ18) > 1.17549435e-38f) ? fTempFTZ18 : 0.0f);
			float fTempFTZ19 = (((0.522189379f * fRec24[3]) + (fTemp0 + (2.49495602f * fRec24[1]))) - (2.0172658f * fRec24[2]));
			fRec24[0] = ((std::fabs(fTempFTZ19) > 1.17549435e-38f) ? fTempFTZ19 : 0.0f);
			float fTempFTZ20 = (((0.0499220341f * fRec24[0]) + (0.0506126992f * fRec24[2])) - (((0.0959935337f * fRec24[1]) + (0.00440878607f * fRec24[3])) + (fConst14 * ((fConst17 * fRec23[2]) + (fConst18 * fRec23[1])))));
			fRec23[0] = ((std::fabs(fTempFTZ20) > 1.17549435e-38f) ? fTempFTZ20 : 0.0f);
			float fTempFTZ21 = ((fConst14 * (((fConst16 * fRec23[0]) + (fConst19 * fRec23[1])) + (fConst16 * fRec23[2]))) - (fConst20 * ((fConst21 * fRec22[2]) + (fConst22 * fRec22[1]))));
			fRec22[0] = ((std::fabs(fTempFTZ21) > 1.17549435e-38f) ? fTempFTZ21 : 0.0f);
			output0[i0] = FAUSTFLOAT((0.241999999f * ((fRec0[0] * fRec3[0]) * (((fTemp19 * (1.0f - fRec17[0])) + (fRec17[0] * ((fRec18[0] / fTemp23) + (fRec18[2] * (0.0f - (1.0f / fTemp23)))))) + (fConst11 * ((fRec0[0] * fRec21[0]) * (fRec22[2] + (fRec22[0] + (2.0f * fRec22[1])))))))));
			fVec0[1] = fVec0[0];
			fRec1[1] = fRec1[0];
			iRec2[1] = iRec2[0];
			fRec0[1] = fRec0[0];
			fRec3[1] = fRec3[0];
			fRec5[1] = fRec5[0];
			iRec7[1] = iRec7[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec11[1] = fRec11[0];
			fRec6[2] = fRec6[1];
			fRec6[1] = fRec6[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fVec2[1] = fVec2[0];
			fRec16[1] = fRec16[0];
			fRec15[1] = fRec15[0];
			fRec14[2] = fRec14[1];
			fRec14[1] = fRec14[0];
			IOTA = (IOTA + 1);
			fRec17[1] = fRec17[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec18[2] = fRec18[1];
			fRec18[1] = fRec18[0];
			fRec21[1] = fRec21[0];
			for (int j0 = 3; (j0 > 0); j0 = (j0 - 1)) {
				fRec24[j0] = fRec24[(j0 - 1)];
			}
			fRec23[2] = fRec23[1];
			fRec23[1] = fRec23[0];
			fRec22[2] = fRec22[1];
			fRec22[1] = fRec22[0];
		}
	}

};

#endif
