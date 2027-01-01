/* ------------------------------------------------------------
copyright: "Copyright (c) 2026 Shashank Khare, MIT License"
name: "dholak_bayan"
Code generated with Faust 2.37.3 (https://faust.grame.fr)
Compilation options: -lang cpp -es 1 -single -ftz 1
------------------------------------------------------------ */

#ifndef  __FaustDholak_bayanDSP_H__
#define  __FaustDholak_bayanDSP_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

/* link with : "" */
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <float.h>
#include <math.h>

static float FaustDholak_bayanDSP_faustpower2_f(float value) {
	return (value * value);
}
static float FaustDholak_bayanDSP_faustpower3_f(float value) {
	return ((value * value) * value);
}
static float FaustDholak_bayanDSP_faustpower4_f(float value) {
	return (((value * value) * value) * value);
}

#ifndef FAUSTCLASS 
#define FAUSTCLASS FaustDholak_bayanDSP
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

class FaustDholak_bayanDSP : public dsp {
	
 private:
	
	int fSampleRate;
	float fConst0;
	float fConst4;
	FAUSTFLOAT fHslider0;
	float fConst7;
	float fConst9;
	float fConst10;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst11;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	float fConst12;
	float fConst13;
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fVec1[2];
	float fVec2[2];
	int iRec3[2];
	float fConst14;
	float fConst15;
	float fConst16;
	float fConst17;
	float fConst18;
	int iRec5[2];
	float fVec3[2];
	float fRec4[2];
	float fConst26;
	float fConst33;
	float fConst35;
	int iRec7[2];
	float fConst36;
	float fConst37;
	float fVec4[2];
	int iRec8[2];
	float fConst38;
	float fConst39;
	float fConst44;
	float fConst45;
	float fConst46;
	float fConst47;
	float fRec6[5];
	float fRec2[3];
	float fRec9[3];
	float fRec10[3];
	float fConst48;
	float fConst49;
	float fRec11[3];
	float fConst50;
	float fConst51;
	float fRec1[3];
	float fConst52;
	float fConst53;
	float fConst54;
	float fConst55;
	float fRec0[3];
	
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
		m->declare("filename", "dholak_bayan.dsp");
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
		m->declare("name", "dholak_bayan");
		m->declare("noises.lib/name", "Faust Noise Generator Library");
		m->declare("noises.lib/version", "0.1");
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
		fConst0 = std::min<float>(192000.0f, std::max<float>(1.0f, float(fSampleRate)));
		float fConst1 = std::tan((2670.35376f / fConst0));
		float fConst2 = (1.0f / fConst1);
		float fConst3 = (((fConst2 + 1.41421354f) / fConst1) + 1.0f);
		fConst4 = (1.57500005f / fConst3);
		float fConst5 = std::tan((109.955742f / fConst0));
		float fConst6 = (1.0f / fConst5);
		fConst7 = (1.0f / (((fConst6 + 1.41421354f) / fConst5) + 1.0f));
		float fConst8 = FaustDholak_bayanDSP_faustpower2_f(fConst5);
		fConst9 = (1.0f / fConst8);
		fConst10 = (1.0f / fConst0);
		fConst11 = (6.28318548f / fConst0);
		fConst12 = std::max<float>(1.0f, (0.075000003f * fConst0));
		fConst13 = (1.0f / fConst12);
		fConst14 = (1.0f / std::max<float>(1.0f, (0.349999994f * fConst0)));
		fConst15 = (0.449999988f * fConst0);
		fConst16 = (3.14159274f / fConst0);
		fConst17 = std::max<float>(1.0f, (0.00100000005f * fConst0));
		fConst18 = (1.0f / fConst17);
		float fConst19 = FaustDholak_bayanDSP_faustpower2_f(fConst10);
		float fConst20 = std::tan((5654.8667f / fConst0));
		float fConst21 = (fConst0 * fConst20);
		float fConst22 = std::sqrt((4.0f * ((FaustDholak_bayanDSP_faustpower2_f(fConst0) * fConst20) * std::tan((1570.79639f / fConst0)))));
		float fConst23 = FaustDholak_bayanDSP_faustpower2_f(fConst22);
		float fConst24 = ((2.0f * fConst21) - (0.5f * (fConst23 / fConst21)));
		float fConst25 = FaustDholak_bayanDSP_faustpower2_f(fConst24);
		fConst26 = (4.0f * fConst25);
		float fConst27 = (fConst26 + (8.0f * fConst23));
		float fConst28 = (fConst10 * fConst23);
		float fConst29 = (2.82842708f * fConst24);
		float fConst30 = (fConst24 / fConst0);
		float fConst31 = (11.3137083f * fConst30);
		float fConst32 = (((fConst19 * (fConst27 + (fConst28 * (fConst29 + fConst28)))) + fConst31) + 16.0f);
		fConst33 = (fConst19 / fConst32);
		float fConst34 = (8.0f * fConst25);
		fConst35 = (0.0f - fConst34);
		fConst36 = std::max<float>(1.0f, (0.00039999999f * fConst0));
		fConst37 = (1.0f / fConst36);
		fConst38 = (1.0f / std::max<float>(1.0f, (0.00600000005f * fConst0)));
		fConst39 = (1.0f / fConst32);
		float fConst40 = (FaustDholak_bayanDSP_faustpower3_f(fConst10) * fConst23);
		float fConst41 = (5.65685415f * fConst24);
		float fConst42 = (4.0f * fConst28);
		float fConst43 = (22.6274166f * fConst30);
		fConst44 = ((fConst40 * (fConst41 + fConst42)) + (-64.0f - fConst43));
		fConst45 = ((fConst19 * ((0.0f - (fConst34 + (16.0f * fConst23))) + (6.0f * (fConst19 * FaustDholak_bayanDSP_faustpower4_f(fConst22))))) + 96.0f);
		fConst46 = ((fConst43 + (fConst40 * (fConst42 - fConst41))) + -64.0f);
		fConst47 = ((fConst19 * (fConst27 + (fConst28 * (fConst28 - fConst29)))) + (16.0f - fConst31));
		fConst48 = std::pow(0.00100000005f, (10.0f / fConst0));
		fConst49 = (2.0f * std::cos((6.28318548f * (std::min<float>(185.0f, fConst15) / fConst0))));
		fConst50 = (((fConst6 + -1.41421354f) / fConst5) + 1.0f);
		fConst51 = (2.0f * (1.0f - fConst9));
		fConst52 = (0.0f - (2.0f / fConst8));
		fConst53 = (1.0f / fConst3);
		fConst54 = (((fConst2 + -1.41421354f) / fConst1) + 1.0f);
		fConst55 = (2.0f * (1.0f - (1.0f / FaustDholak_bayanDSP_faustpower2_f(fConst1))));
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.80000000000000004f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fHslider2 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(100.0f);
		fHslider4 = FAUSTFLOAT(5.5f);
		fHslider5 = FAUSTFLOAT(1.0f);
		fButton0 = FAUSTFLOAT(0.0f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; (l0 < 2); l0 = (l0 + 1)) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; (l1 < 2); l1 = (l1 + 1)) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; (l2 < 2); l2 = (l2 + 1)) {
			fVec2[l2] = 0.0f;
		}
		for (int l3 = 0; (l3 < 2); l3 = (l3 + 1)) {
			iRec3[l3] = 0;
		}
		for (int l4 = 0; (l4 < 2); l4 = (l4 + 1)) {
			iRec5[l4] = 0;
		}
		for (int l5 = 0; (l5 < 2); l5 = (l5 + 1)) {
			fVec3[l5] = 0.0f;
		}
		for (int l6 = 0; (l6 < 2); l6 = (l6 + 1)) {
			fRec4[l6] = 0.0f;
		}
		for (int l7 = 0; (l7 < 2); l7 = (l7 + 1)) {
			iRec7[l7] = 0;
		}
		for (int l8 = 0; (l8 < 2); l8 = (l8 + 1)) {
			fVec4[l8] = 0.0f;
		}
		for (int l9 = 0; (l9 < 2); l9 = (l9 + 1)) {
			iRec8[l9] = 0;
		}
		for (int l10 = 0; (l10 < 5); l10 = (l10 + 1)) {
			fRec6[l10] = 0.0f;
		}
		for (int l11 = 0; (l11 < 3); l11 = (l11 + 1)) {
			fRec2[l11] = 0.0f;
		}
		for (int l12 = 0; (l12 < 3); l12 = (l12 + 1)) {
			fRec9[l12] = 0.0f;
		}
		for (int l13 = 0; (l13 < 3); l13 = (l13 + 1)) {
			fRec10[l13] = 0.0f;
		}
		for (int l14 = 0; (l14 < 3); l14 = (l14 + 1)) {
			fRec11[l14] = 0.0f;
		}
		for (int l15 = 0; (l15 < 3); l15 = (l15 + 1)) {
			fRec1[l15] = 0.0f;
		}
		for (int l16 = 0; (l16 < 3); l16 = (l16 + 1)) {
			fRec0[l16] = 0.0f;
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
	
	virtual FaustDholak_bayanDSP* clone() {
		return new FaustDholak_bayanDSP();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("dholak_bayan");
		ui_interface->addHorizontalSlider("decay_scale", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.100000001f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0500000007f));
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(100.0f), FAUSTFLOAT(50.0f), FAUSTFLOAT(200.0f), FAUSTFLOAT(0.100000001f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(0.800000012f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->addHorizontalSlider("meend_inc_freq", &fHslider4, FAUSTFLOAT(5.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("strike", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("velocity", &fHslider5, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = (fConst4 * float(fHslider0));
		float fSlow1 = float(fHslider1);
		int iSlow2 = int((float(fHslider2) + 0.5f));
		int iSlow3 = (((iSlow2 == 1) | (iSlow2 == 2)) | (iSlow2 == 4));
		int iSlow4 = iSlow3;
		float fSlow5 = (iSlow4 ? 0.159999996f : 1.0f);
		float fSlow6 = std::pow(0.00100000005f, (fConst10 / std::max<float>(0.00100000005f, ((0.699999988f * fSlow1) * fSlow5))));
		float fSlow7 = float(fHslider3);
		float fSlow8 = float(fHslider5);
		float fSlow9 = (0.5f * ((std::pow(2.0f, (0.0833333358f * float(fHslider4))) + -1.0f) * (fSlow8 + 1.0f)));
		float fSlow10 = float((1 - iSlow3));
		float fSlow11 = float(fButton0);
		float fSlow12 = (1.0f / std::tan((fConst16 * (iSlow4 ? 900.0f : 260.0f))));
		float fSlow13 = (1.0f - fSlow12);
		float fSlow14 = (0.25f * fSlow8);
		float fSlow15 = std::max<float>(1.0f, (fConst0 * (iSlow4 ? 0.00200000009f : 0.00400000019f)));
		float fSlow16 = (fSlow12 + 1.0f);
		float fSlow17 = (3.72529022e-11f * fSlow8);
		float fSlow18 = float(iSlow3);
		float fSlow19 = std::pow(0.00100000005f, (fConst10 / std::max<float>(0.00100000005f, ((0.300000012f * fSlow1) * fSlow5))));
		float fSlow20 = (1.59000003f * fSlow7);
		float fSlow21 = std::pow(0.00100000005f, (fConst10 / std::max<float>(0.00100000005f, ((0.119999997f * fSlow1) * fSlow5))));
		float fSlow22 = (2.1400001f * fSlow7);
		for (int i0 = 0; (i0 < count); i0 = (i0 + 1)) {
			fVec0[0] = fSlow11;
			float fTemp0 = (fSlow11 - fVec0[1]);
			float fTemp1 = (fTemp0 * float((fTemp0 > 0.0f)));
			fVec1[0] = fTemp1;
			float fTemp2 = (fSlow10 * fTemp1);
			fVec2[0] = fTemp2;
			iRec3[0] = (((iRec3[1] + (iRec3[1] > 0)) * (fTemp2 <= fVec2[1])) + (fTemp2 > fVec2[1]));
			float fTemp3 = float(iRec3[0]);
			float fTemp4 = ((fSlow9 * std::max<float>(0.0f, std::min<float>((fConst13 * fTemp3), (1.0f - (fConst14 * (fTemp3 - fConst12)))))) + 1.0f);
			iRec5[0] = (((iRec5[1] + (iRec5[1] > 0)) * (fTemp1 <= fVec1[1])) + (fTemp1 > fVec1[1]));
			float fTemp5 = float(iRec5[0]);
			float fTemp6 = (fSlow14 * std::max<float>(0.0f, std::min<float>((fConst18 * fTemp5), (1.0f - ((fTemp5 - fConst17) / fSlow15)))));
			fVec3[0] = fTemp6;
			float fTempFTZ0 = (0.0f - (((fRec4[1] * fSlow13) - (fTemp6 + fVec3[1])) / fSlow16));
			fRec4[0] = ((std::fabs(fTempFTZ0) > 1.17549435e-38f) ? fTempFTZ0 : 0.0f);
			iRec7[0] = ((1103515245 * iRec7[1]) + 12345);
			float fTemp7 = (fSlow18 * fTemp1);
			fVec4[0] = fTemp7;
			iRec8[0] = (((iRec8[1] + (iRec8[1] > 0)) * (fTemp7 <= fVec4[1])) + (fTemp7 > fVec4[1]));
			float fTemp8 = float(iRec8[0]);
			float fTempFTZ1 = ((fSlow17 * (float(iRec7[0]) * std::max<float>(0.0f, std::min<float>((fConst37 * fTemp8), (1.0f - (fConst38 * (fTemp8 - fConst36))))))) - (fConst39 * ((((fConst44 * fRec6[1]) + (fConst45 * fRec6[2])) + (fConst46 * fRec6[3])) + (fConst47 * fRec6[4]))));
			fRec6[0] = ((std::fabs(fTempFTZ1) > 1.17549435e-38f) ? fTempFTZ1 : 0.0f);
			float fTemp9 = (fRec4[0] + (fConst33 * (((fConst35 * fRec6[2]) + (fConst26 * fRec6[0])) + (fConst26 * fRec6[4]))));
			float fTemp10 = (0.00200000009f * fTemp9);
			float fTempFTZ2 = ((fSlow6 * ((2.0f * (std::cos((fConst11 * std::min<float>((fSlow7 * fTemp4), fConst15))) * fRec2[1])) - (fSlow6 * fRec2[2]))) + fTemp10);
			fRec2[0] = ((std::fabs(fTempFTZ2) > 1.17549435e-38f) ? fTempFTZ2 : 0.0f);
			float fTempFTZ3 = (fTemp10 + (fSlow19 * ((2.0f * (std::cos((fConst11 * std::min<float>((fSlow20 * fTemp4), fConst15))) * fRec9[1])) - (fSlow19 * fRec9[2]))));
			fRec9[0] = ((std::fabs(fTempFTZ3) > 1.17549435e-38f) ? fTempFTZ3 : 0.0f);
			float fTempFTZ4 = (fTemp10 + (fSlow21 * ((2.0f * (std::cos((fConst11 * std::min<float>((fSlow22 * fTemp4), fConst15))) * fRec10[1])) - (fSlow21 * fRec10[2]))));
			fRec10[0] = ((std::fabs(fTempFTZ4) > 1.17549435e-38f) ? fTempFTZ4 : 0.0f);
			float fTempFTZ5 = ((fConst48 * ((fConst49 * fRec11[1]) - (fConst48 * fRec11[2]))) + (0.000600000028f * fTemp9));
			fRec11[0] = ((std::fabs(fTempFTZ5) > 1.17549435e-38f) ? fTempFTZ5 : 0.0f);
			float fTempFTZ6 = (float(tanhf(float((1.20000005f * (((fRec2[0] + (0.319999993f * fRec9[0])) + (0.119999997f * fRec10[0])) + (0.180000007f * fRec11[0])))))) - (fConst7 * ((fConst50 * fRec1[2]) + (fConst51 * fRec1[1]))));
			fRec1[0] = ((std::fabs(fTempFTZ6) > 1.17549435e-38f) ? fTempFTZ6 : 0.0f);
			float fTempFTZ7 = ((fConst7 * (((fConst9 * fRec1[0]) + (fConst52 * fRec1[1])) + (fConst9 * fRec1[2]))) - (fConst53 * ((fConst54 * fRec0[2]) + (fConst55 * fRec0[1]))));
			fRec0[0] = ((std::fabs(fTempFTZ7) > 1.17549435e-38f) ? fTempFTZ7 : 0.0f);
			output0[i0] = FAUSTFLOAT(std::max<float>(-0.949999988f, std::min<float>(0.949999988f, (fSlow0 * (fRec0[2] + (fRec0[0] + (2.0f * fRec0[1])))))));
			fVec0[1] = fVec0[0];
			fVec1[1] = fVec1[0];
			fVec2[1] = fVec2[0];
			iRec3[1] = iRec3[0];
			iRec5[1] = iRec5[0];
			fVec3[1] = fVec3[0];
			fRec4[1] = fRec4[0];
			iRec7[1] = iRec7[0];
			fVec4[1] = fVec4[0];
			iRec8[1] = iRec8[0];
			for (int j0 = 4; (j0 > 0); j0 = (j0 - 1)) {
				fRec6[j0] = fRec6[(j0 - 1)];
			}
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec9[2] = fRec9[1];
			fRec9[1] = fRec9[0];
			fRec10[2] = fRec10[1];
			fRec10[1] = fRec10[0];
			fRec11[2] = fRec11[1];
			fRec11[1] = fRec11[0];
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
			fRec0[2] = fRec0[1];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
