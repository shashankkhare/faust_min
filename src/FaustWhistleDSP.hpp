/* ------------------------------------------------------------
copyright: "Copyright (c) 2026 Shashank Khare, MIT License"
name: "whistle"
Code generated with Faust 2.37.3 (https://faust.grame.fr)
Compilation options: -lang cpp -es 1 -single -ftz 1
------------------------------------------------------------ */

#ifndef  __FaustWhistleDSP_H__
#define  __FaustWhistleDSP_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <float.h>
#include <math.h>

class FaustWhistleDSPSIG0 {
	
  private:
	
	int iVec1[2];
	int iRec6[2];
	
  public:
	
	int getNumInputsFaustWhistleDSPSIG0() {
		return 0;
	}
	int getNumOutputsFaustWhistleDSPSIG0() {
		return 1;
	}
	
	void instanceInitFaustWhistleDSPSIG0(int sample_rate) {
		for (int l5 = 0; (l5 < 2); l5 = (l5 + 1)) {
			iVec1[l5] = 0;
		}
		for (int l6 = 0; (l6 < 2); l6 = (l6 + 1)) {
			iRec6[l6] = 0;
		}
	}
	
	void fillFaustWhistleDSPSIG0(int count, float* table) {
		for (int i1 = 0; (i1 < count); i1 = (i1 + 1)) {
			iVec1[0] = 1;
			iRec6[0] = ((iVec1[1] + iRec6[1]) % 65536);
			table[i1] = std::sin((9.58738019e-05f * float(iRec6[0])));
			iVec1[1] = iVec1[0];
			iRec6[1] = iRec6[0];
		}
	}

};

static FaustWhistleDSPSIG0* newFaustWhistleDSPSIG0() { return (FaustWhistleDSPSIG0*)new FaustWhistleDSPSIG0(); }
static void deleteFaustWhistleDSPSIG0(FaustWhistleDSPSIG0* dsp) { delete dsp; }

static float FaustWhistleDSP_faustpower2_f(float value) {
	return (value * value);
}
static float ftbl0FaustWhistleDSPSIG0[65536];
static float FaustWhistleDSP_faustpower3_f(float value) {
	return ((value * value) * value);
}
static float FaustWhistleDSP_faustpower4_f(float value) {
	return (((value * value) * value) * value);
}

#ifndef FAUSTCLASS 
#define FAUSTCLASS FaustWhistleDSP
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

class FaustWhistleDSP : public dsp {
	
 private:
	
	int fSampleRate;
	float fConst2;
	float fConst3;
	float fConst6;
	float fConst8;
	float fConst9;
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fRec3[2];
	float fConst10;
	int iRec4[2];
	float fRec2[2];
	float fConst11;
	FAUSTFLOAT fHslider0;
	float fConst12;
	float fRec5[2];
	float fConst13;
	FAUSTFLOAT fHslider1;
	float fRec8[2];
	FAUSTFLOAT fHslider2;
	float fConst14;
	float fRec9[2];
	FAUSTFLOAT fHslider3;
	float fRec10[2];
	float fConst15;
	float fConst16;
	int iRec12[2];
	float fRec11[2];
	float fRec7[2];
	float fConst17;
	float fRec13[2];
	FAUSTFLOAT fHslider4;
	float fConst18;
	float fRec14[3];
	float fConst26;
	float fConst33;
	float fConst35;
	float fConst36;
	float fConst41;
	float fConst42;
	float fConst43;
	float fConst44;
	float fRec15[5];
	float fConst45;
	float fConst46;
	float fRec1[3];
	float fConst47;
	float fVec2[2];
	float fRec0[2];
	FAUSTFLOAT fHslider5;
	float fRec16[2];
	
 public:
	
	void metadata(Meta* m) { 
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "0.2");
		m->declare("compile_options", "-lang cpp -es 1 -single -ftz 1");
		m->declare("copyright", "Copyright (c) 2026 Shashank Khare, MIT License");
		m->declare("envelopes.lib/asr:author", "Yann Orlarey, Stéphane Letz");
		m->declare("envelopes.lib/author", "GRAME");
		m->declare("envelopes.lib/copyright", "GRAME");
		m->declare("envelopes.lib/license", "LGPL with exception");
		m->declare("envelopes.lib/name", "Faust Envelope Library");
		m->declare("envelopes.lib/version", "0.1");
		m->declare("filename", "whistle.dsp");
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
		m->declare("filters.lib/resonbp:author", "Julius O. Smith III");
		m->declare("filters.lib/resonbp:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/resonbp:license", "MIT-style STK-4.3 license");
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
		m->declare("filters.lib/tf2sb:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2sb:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2sb:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/version", "0.3");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LGPL with exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.5");
		m->declare("name", "whistle");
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
		FaustWhistleDSPSIG0* sig0 = newFaustWhistleDSPSIG0();
		sig0->instanceInitFaustWhistleDSPSIG0(sample_rate);
		sig0->fillFaustWhistleDSPSIG0(65536, ftbl0FaustWhistleDSPSIG0);
		deleteFaustWhistleDSPSIG0(sig0);
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(192000.0f, std::max<float>(1.0f, float(fSampleRate)));
		float fConst1 = (1.0f / std::tan((23561.9453f / fConst0)));
		fConst2 = (1.0f / (fConst1 + 1.0f));
		fConst3 = (1.0f - fConst1);
		float fConst4 = std::tan((942.477783f / fConst0));
		float fConst5 = (1.0f / fConst4);
		fConst6 = (1.0f / (((fConst5 + 1.41421354f) / fConst4) + 1.0f));
		float fConst7 = FaustWhistleDSP_faustpower2_f(fConst4);
		fConst8 = (1.0f / fConst7);
		fConst9 = (1.0f / std::max<float>(1.0f, (0.0500000007f * fConst0)));
		fConst10 = (1.0f / std::max<float>(1.0f, (0.140000001f * fConst0)));
		fConst11 = (44.0999985f / fConst0);
		fConst12 = (1.0f - fConst11);
		fConst13 = (1.0f / fConst0);
		fConst14 = (1.0f / std::max<float>(1.0f, (0.100000001f * fConst0)));
		fConst15 = std::exp((0.0f - (12.5f / fConst0)));
		fConst16 = (4.65661287e-10f * (1.0f - fConst15));
		fConst17 = (2.0f / fConst0);
		fConst18 = (3.14159274f / fConst0);
		float fConst19 = FaustWhistleDSP_faustpower2_f(fConst13);
		float fConst20 = std::tan((20420.3516f / fConst0));
		float fConst21 = (fConst0 * fConst20);
		float fConst22 = std::sqrt((4.0f * ((FaustWhistleDSP_faustpower2_f(fConst0) * fConst20) * std::tan((10053.0967f / fConst0)))));
		float fConst23 = FaustWhistleDSP_faustpower2_f(fConst22);
		float fConst24 = ((2.0f * fConst21) - (0.5f * (fConst23 / fConst21)));
		float fConst25 = FaustWhistleDSP_faustpower2_f(fConst24);
		fConst26 = (4.0f * fConst25);
		float fConst27 = (fConst26 + (8.0f * fConst23));
		float fConst28 = (fConst13 * fConst23);
		float fConst29 = (2.82842708f * fConst24);
		float fConst30 = (fConst24 / fConst0);
		float fConst31 = (11.3137083f * fConst30);
		float fConst32 = (((fConst19 * (fConst27 + (fConst28 * (fConst28 + fConst29)))) + fConst31) + 16.0f);
		fConst33 = (0.0799999982f * (fConst19 / fConst32));
		float fConst34 = (8.0f * fConst25);
		fConst35 = (0.0f - fConst34);
		fConst36 = (1.0f / fConst32);
		float fConst37 = (FaustWhistleDSP_faustpower3_f(fConst13) * fConst23);
		float fConst38 = (4.0f * fConst28);
		float fConst39 = (5.65685415f * fConst24);
		float fConst40 = (22.6274166f * fConst30);
		fConst41 = ((fConst37 * (fConst38 + fConst39)) + (-64.0f - fConst40));
		fConst42 = ((fConst19 * ((0.0f - (fConst34 + (16.0f * fConst23))) + (6.0f * (fConst19 * FaustWhistleDSP_faustpower4_f(fConst22))))) + 96.0f);
		fConst43 = ((fConst40 + (fConst37 * (fConst38 - fConst39))) + -64.0f);
		fConst44 = ((fConst19 * (fConst27 + (fConst28 * (fConst28 - fConst29)))) + (16.0f - fConst31));
		fConst45 = (((fConst5 + -1.41421354f) / fConst4) + 1.0f);
		fConst46 = (2.0f * (1.0f - fConst8));
		fConst47 = (0.0f - (2.0f / fConst7));
	}
	
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(880.0f);
		fHslider2 = FAUSTFLOAT(0.014999999999999999f);
		fHslider3 = FAUSTFLOAT(5.5999999999999996f);
		fHslider4 = FAUSTFLOAT(0.25f);
		fHslider5 = FAUSTFLOAT(0.80000000000000004f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; (l0 < 2); l0 = (l0 + 1)) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; (l1 < 2); l1 = (l1 + 1)) {
			fRec3[l1] = 0.0f;
		}
		for (int l2 = 0; (l2 < 2); l2 = (l2 + 1)) {
			iRec4[l2] = 0;
		}
		for (int l3 = 0; (l3 < 2); l3 = (l3 + 1)) {
			fRec2[l3] = 0.0f;
		}
		for (int l4 = 0; (l4 < 2); l4 = (l4 + 1)) {
			fRec5[l4] = 0.0f;
		}
		for (int l7 = 0; (l7 < 2); l7 = (l7 + 1)) {
			fRec8[l7] = 0.0f;
		}
		for (int l8 = 0; (l8 < 2); l8 = (l8 + 1)) {
			fRec9[l8] = 0.0f;
		}
		for (int l9 = 0; (l9 < 2); l9 = (l9 + 1)) {
			fRec10[l9] = 0.0f;
		}
		for (int l10 = 0; (l10 < 2); l10 = (l10 + 1)) {
			iRec12[l10] = 0;
		}
		for (int l11 = 0; (l11 < 2); l11 = (l11 + 1)) {
			fRec11[l11] = 0.0f;
		}
		for (int l12 = 0; (l12 < 2); l12 = (l12 + 1)) {
			fRec7[l12] = 0.0f;
		}
		for (int l13 = 0; (l13 < 2); l13 = (l13 + 1)) {
			fRec13[l13] = 0.0f;
		}
		for (int l14 = 0; (l14 < 3); l14 = (l14 + 1)) {
			fRec14[l14] = 0.0f;
		}
		for (int l15 = 0; (l15 < 5); l15 = (l15 + 1)) {
			fRec15[l15] = 0.0f;
		}
		for (int l16 = 0; (l16 < 3); l16 = (l16 + 1)) {
			fRec1[l16] = 0.0f;
		}
		for (int l17 = 0; (l17 < 2); l17 = (l17 + 1)) {
			fVec2[l17] = 0.0f;
		}
		for (int l18 = 0; (l18 < 2); l18 = (l18 + 1)) {
			fRec0[l18] = 0.0f;
		}
		for (int l19 = 0; (l19 < 2); l19 = (l19 + 1)) {
			fRec16[l19] = 0.0f;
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
	
	virtual FaustWhistleDSP* clone() {
		return new FaustWhistleDSP();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("whistle");
		ui_interface->addHorizontalSlider("breath", &fHslider4, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(880.0f), FAUSTFLOAT(400.0f), FAUSTFLOAT(2800.0f), FAUSTFLOAT(0.100000001f));
		ui_interface->addHorizontalSlider("gain", &fHslider5, FAUSTFLOAT(0.800000012f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->addHorizontalSlider("velocity", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("vibrato_depth", &fHslider2, FAUSTFLOAT(0.0149999997f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0399999991f), FAUSTFLOAT(0.00100000005f));
		ui_interface->addHorizontalSlider("vibrato_rate", &fHslider3, FAUSTFLOAT(5.5999999f), FAUSTFLOAT(2.0f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.100000001f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = (fSlow0 == 0.0f);
		float fSlow2 = (fConst11 * float(fHslider0));
		float fSlow3 = (0.00499999989f * float(fHslider1));
		float fSlow4 = float(fHslider2);
		float fSlow5 = (fConst13 * float(fHslider3));
		float fSlow6 = float(fHslider4);
		float fSlow7 = (fConst11 * float(fHslider5));
		for (int i0 = 0; (i0 < count); i0 = (i0 + 1)) {
			fVec0[0] = fSlow0;
			float fTempFTZ0 = (fSlow0 + (fRec3[1] * float((fVec0[1] >= fSlow0))));
			fRec3[0] = ((std::fabs(fTempFTZ0) > 1.17549435e-38f) ? fTempFTZ0 : 0.0f);
			iRec4[0] = (iSlow1 * (iRec4[1] + 1));
			float fTemp0 = (fConst10 * float(iRec4[0]));
			float fTempFTZ1 = ((0.995000005f * fRec2[1]) + (0.00499999989f * std::max<float>(0.0f, (std::min<float>((fConst9 * fRec3[0]), 1.0f) - fTemp0))));
			fRec2[0] = ((std::fabs(fTempFTZ1) > 1.17549435e-38f) ? fTempFTZ1 : 0.0f);
			float fTempFTZ2 = (fSlow2 + (fConst12 * fRec5[1]));
			fRec5[0] = ((std::fabs(fTempFTZ2) > 1.17549435e-38f) ? fTempFTZ2 : 0.0f);
			float fTempFTZ3 = (fSlow3 + (0.995000005f * fRec8[1]));
			fRec8[0] = ((std::fabs(fTempFTZ3) > 1.17549435e-38f) ? fTempFTZ3 : 0.0f);
			float fTempFTZ4 = ((0.995000005f * fRec9[1]) + (0.00499999989f * std::max<float>(0.0f, (std::min<float>((fConst14 * fRec3[0]), 1.0f) - fTemp0))));
			fRec9[0] = ((std::fabs(fTempFTZ4) > 1.17549435e-38f) ? fTempFTZ4 : 0.0f);
			float fTempFTZ5 = (fSlow5 + (fRec10[1] - std::floor((fSlow5 + fRec10[1]))));
			fRec10[0] = ((std::fabs(fTempFTZ5) > 1.17549435e-38f) ? fTempFTZ5 : 0.0f);
			iRec12[0] = ((1103515245 * iRec12[1]) + 12345);
			float fTemp1 = float(iRec12[0]);
			float fTempFTZ6 = ((fConst15 * fRec11[1]) + (fConst16 * fTemp1));
			fRec11[0] = ((std::fabs(fTempFTZ6) > 1.17549435e-38f) ? fTempFTZ6 : 0.0f);
			float fTemp2 = std::max<float>(350.0f, (fRec8[0] * (((fSlow4 * (fRec9[0] * ftbl0FaustWhistleDSPSIG0[int((65536.0f * fRec10[0]))])) + (0.0179999992f * fRec11[0])) + 1.0f)));
			float fTemp3 = (fRec7[1] + (fConst13 * fTemp2));
			float fTempFTZ7 = (fTemp3 - std::floor(fTemp3));
			fRec7[0] = ((std::fabs(fTempFTZ7) > 1.17549435e-38f) ? fTempFTZ7 : 0.0f);
			float fTemp4 = (fRec13[1] + (fConst17 * fTemp2));
			float fTempFTZ8 = (fTemp4 - std::floor(fTemp4));
			fRec13[0] = ((std::fabs(fTempFTZ8) > 1.17549435e-38f) ? fTempFTZ8 : 0.0f);
			float fTemp5 = (4.65661287e-10f * fTemp1);
			float fTemp6 = std::tan((fConst18 * std::min<float>(std::max<float>(350.0f, fRec8[0]), 4500.0f)));
			float fTemp7 = (1.0f / fTemp6);
			float fTemp8 = (((fTemp7 + 0.285714298f) / fTemp6) + 1.0f);
			float fTempFTZ9 = (fTemp5 - (((fRec14[2] * (((fTemp7 + -0.285714298f) / fTemp6) + 1.0f)) + (2.0f * (fRec14[1] * (1.0f - (1.0f / FaustWhistleDSP_faustpower2_f(fTemp6)))))) / fTemp8));
			fRec14[0] = ((std::fabs(fTempFTZ9) > 1.17549435e-38f) ? fTempFTZ9 : 0.0f);
			float fTemp9 = (fTemp6 * fTemp8);
			float fTempFTZ10 = (fTemp5 - (fConst36 * ((((fConst41 * fRec15[1]) + (fConst42 * fRec15[2])) + (fConst43 * fRec15[3])) + (fConst44 * fRec15[4]))));
			fRec15[0] = ((std::fabs(fTempFTZ10) > 1.17549435e-38f) ? fTempFTZ10 : 0.0f);
			float fTempFTZ11 = (((fRec2[0] * fRec5[0]) * ((ftbl0FaustWhistleDSPSIG0[int((65536.0f * fRec7[0]))] + (0.0599999987f * ftbl0FaustWhistleDSPSIG0[int((65536.0f * fRec13[0]))])) + (fSlow6 * ((0.280000001f * ((fRec14[0] / fTemp9) + (fRec14[2] * (0.0f - (1.0f / fTemp9))))) + (fConst33 * (((fConst35 * fRec15[2]) + (fConst26 * fRec15[0])) + (fConst26 * fRec15[4]))))))) - (fConst6 * ((fConst45 * fRec1[2]) + (fConst46 * fRec1[1]))));
			fRec1[0] = ((std::fabs(fTempFTZ11) > 1.17549435e-38f) ? fTempFTZ11 : 0.0f);
			float fTemp10 = (((fConst8 * fRec1[0]) + (fConst47 * fRec1[1])) + (fConst8 * fRec1[2]));
			fVec2[0] = fTemp10;
			float fTempFTZ12 = (0.0f - (fConst2 * ((fConst3 * fRec0[1]) - (fConst6 * (fTemp10 + fVec2[1])))));
			fRec0[0] = ((std::fabs(fTempFTZ12) > 1.17549435e-38f) ? fTempFTZ12 : 0.0f);
			float fTempFTZ13 = (fSlow7 + (fConst12 * fRec16[1]));
			fRec16[0] = ((std::fabs(fTempFTZ13) > 1.17549435e-38f) ? fTempFTZ13 : 0.0f);
			output0[i0] = FAUSTFLOAT(std::max<float>(-0.949999988f, std::min<float>(0.949999988f, (0.649999976f * (fRec0[0] * fRec16[0])))));
			fVec0[1] = fVec0[0];
			fRec3[1] = fRec3[0];
			iRec4[1] = iRec4[0];
			fRec2[1] = fRec2[0];
			fRec5[1] = fRec5[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			iRec12[1] = iRec12[0];
			fRec11[1] = fRec11[0];
			fRec7[1] = fRec7[0];
			fRec13[1] = fRec13[0];
			fRec14[2] = fRec14[1];
			fRec14[1] = fRec14[0];
			for (int j0 = 4; (j0 > 0); j0 = (j0 - 1)) {
				fRec15[j0] = fRec15[(j0 - 1)];
			}
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
			fVec2[1] = fVec2[0];
			fRec0[1] = fRec0[0];
			fRec16[1] = fRec16[0];
		}
	}

};

#endif
