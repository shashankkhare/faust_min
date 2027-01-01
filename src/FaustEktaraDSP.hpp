/* ------------------------------------------------------------
copyright: "Copyright (c) 2026 Shashank Khare, MIT License"
name: "ektara"
Code generated with Faust 2.37.3 (https://faust.grame.fr)
Compilation options: -lang cpp -es 1 -single -ftz 1
------------------------------------------------------------ */

#ifndef  __FaustEktaraDSP_H__
#define  __FaustEktaraDSP_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <float.h>
#include <math.h>

static float FaustEktaraDSP_faustpower2_f(float value) {
	return (value * value);
}
static float FaustEktaraDSP_faustpower3_f(float value) {
	return ((value * value) * value);
}
static float FaustEktaraDSP_faustpower4_f(float value) {
	return (((value * value) * value) * value);
}

#ifndef FAUSTCLASS 
#define FAUSTCLASS FaustEktaraDSP
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

class FaustEktaraDSP : public dsp {
	
 private:
	
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst2;
	float fConst3;
	float fConst8;
	float fConst9;
	float fConst14;
	float fConst15;
	float fConst20;
	float fConst21;
	float fConst24;
	float fConst26;
	float fConst27;
	float fConst35;
	float fConst42;
	FAUSTFLOAT fHslider1;
	float fConst44;
	FAUSTFLOAT fHslider2;
	int iRec7[2];
	float fConst45;
	float fConst46;
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fVec1[2];
	int iRec8[2];
	float fConst47;
	float fConst52;
	float fConst53;
	float fConst54;
	float fConst55;
	float fRec6[5];
	float fConst57;
	float fConst58;
	float fVec2[2];
	float fRec9[2];
	float fConst59;
	float fRec10[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fConst60;
	float fConst61;
	FAUSTFLOAT fHslider5;
	float fConst62;
	float fConst63;
	float fConst64;
	FAUSTFLOAT fHslider6;
	int IOTA;
	float fVec3[4096];
	float fRec5[3];
	float fConst65;
	float fConst66;
	float fRec4[3];
	float fConst67;
	float fConst68;
	float fRec3[3];
	float fConst70;
	float fConst71;
	float fConst72;
	float fRec2[3];
	float fConst74;
	float fConst75;
	float fConst76;
	float fRec1[3];
	float fConst78;
	float fConst79;
	float fVec4[2];
	float fRec0[2];
	
 public:
	
	void metadata(Meta* m) { 
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "0.2");
		m->declare("compile_options", "-lang cpp -es 1 -single -ftz 1");
		m->declare("copyright", "Copyright (c) 2026 Shashank Khare, MIT License");
		m->declare("delays.lib/name", "Faust Delay Library");
		m->declare("delays.lib/version", "0.1");
		m->declare("envelopes.lib/ar:author", "Yann Orlarey, Stéphane Letz");
		m->declare("envelopes.lib/author", "GRAME");
		m->declare("envelopes.lib/copyright", "GRAME");
		m->declare("envelopes.lib/license", "LGPL with exception");
		m->declare("envelopes.lib/name", "Faust Envelope Library");
		m->declare("envelopes.lib/version", "0.1");
		m->declare("filename", "ektara.dsp");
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
		m->declare("name", "ektara");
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
		float fConst1 = (1.0f / std::tan((15079.6445f / fConst0)));
		fConst2 = (1.0f / (fConst1 + 1.0f));
		fConst3 = (1.0f - fConst1);
		float fConst4 = std::tan((4241.1499f / fConst0));
		float fConst5 = (1.0f / fConst4);
		float fConst6 = (fConst0 * std::sin((8482.2998f / fConst0)));
		float fConst7 = (1947.78748f / fConst6);
		fConst8 = (1.0f / (((fConst5 + fConst7) / fConst4) + 1.0f));
		fConst9 = (2.0f * (1.0f - (1.0f / FaustEktaraDSP_faustpower2_f(fConst4))));
		float fConst10 = std::tan((1822.12378f / fConst0));
		float fConst11 = (1.0f / fConst10);
		float fConst12 = (fConst0 * std::sin((3644.24756f / fConst0)));
		float fConst13 = (911.06189f / fConst12);
		fConst14 = (1.0f / (((fConst11 + fConst13) / fConst10) + 1.0f));
		fConst15 = (2.0f * (1.0f - (1.0f / FaustEktaraDSP_faustpower2_f(fConst10))));
		float fConst16 = std::tan((816.814087f / fConst0));
		float fConst17 = (1.0f / fConst16);
		float fConst18 = (fConst0 * std::sin((1633.62817f / fConst0)));
		float fConst19 = (345.575195f / fConst18);
		fConst20 = (1.0f / (((fConst17 + fConst19) / fConst16) + 1.0f));
		fConst21 = (2.0f * (1.0f - (1.0f / FaustEktaraDSP_faustpower2_f(fConst16))));
		float fConst22 = std::tan((298.451294f / fConst0));
		float fConst23 = (1.0f / fConst22);
		fConst24 = (1.0f / (((fConst23 + 1.41421354f) / fConst22) + 1.0f));
		float fConst25 = FaustEktaraDSP_faustpower2_f(fConst22);
		fConst26 = (1.0f / fConst25);
		fConst27 = (1.0f / fConst0);
		float fConst28 = FaustEktaraDSP_faustpower2_f(fConst27);
		float fConst29 = std::tan((19477.875f / fConst0));
		float fConst30 = (fConst0 * fConst29);
		float fConst31 = std::sqrt((4.0f * ((FaustEktaraDSP_faustpower2_f(fConst0) * fConst29) * std::tan((3769.91113f / fConst0)))));
		float fConst32 = FaustEktaraDSP_faustpower2_f(fConst31);
		float fConst33 = ((2.0f * fConst30) - (0.5f * (fConst32 / fConst30)));
		float fConst34 = FaustEktaraDSP_faustpower2_f(fConst33);
		fConst35 = (4.0f * fConst34);
		float fConst36 = (fConst35 + (8.0f * fConst32));
		float fConst37 = (fConst27 * fConst32);
		float fConst38 = (2.82842708f * fConst33);
		float fConst39 = (fConst33 / fConst0);
		float fConst40 = (11.3137083f * fConst39);
		float fConst41 = (((fConst28 * (fConst36 + (fConst37 * (fConst37 + fConst38)))) + fConst40) + 16.0f);
		fConst42 = (fConst28 / fConst41);
		float fConst43 = (8.0f * fConst34);
		fConst44 = (0.0f - fConst43);
		fConst45 = std::max<float>(1.0f, (0.000199999995f * fConst0));
		fConst46 = (1.0f / fConst45);
		fConst47 = (1.0f / fConst41);
		float fConst48 = (FaustEktaraDSP_faustpower3_f(fConst27) * fConst32);
		float fConst49 = (4.0f * fConst37);
		float fConst50 = (5.65685415f * fConst33);
		float fConst51 = (22.6274166f * fConst39);
		fConst52 = ((fConst48 * (fConst49 + fConst50)) + (-64.0f - fConst51));
		fConst53 = ((fConst28 * ((0.0f - (fConst43 + (16.0f * fConst32))) + (6.0f * (fConst28 * FaustEktaraDSP_faustpower4_f(fConst31))))) + 96.0f);
		fConst54 = ((fConst51 + (fConst48 * (fConst49 - fConst50))) + -64.0f);
		fConst55 = ((fConst28 * (fConst36 + (fConst37 * (fConst37 - fConst38)))) + (16.0f - fConst40));
		float fConst56 = (1.0f / std::tan((20420.3516f / fConst0)));
		fConst57 = (1.0f / (fConst56 + 1.0f));
		fConst58 = (1.0f - fConst56);
		fConst59 = (3.14159274f / fConst0);
		fConst60 = std::max<float>(1.0f, (0.0120000001f * fConst0));
		fConst61 = (1.0f / fConst60);
		fConst62 = std::max<float>(1.0f, (0.00100000005f * fConst0));
		fConst63 = (1.0f / fConst62);
		fConst64 = (1.0f / std::max<float>(1.0f, (0.239999995f * fConst0)));
		fConst65 = (((fConst23 + -1.41421354f) / fConst22) + 1.0f);
		fConst66 = (2.0f * (1.0f - fConst26));
		fConst67 = (0.0f - (2.0f / fConst25));
		fConst68 = (((fConst17 - fConst19) / fConst16) + 1.0f);
		float fConst69 = (650.942383f / fConst18);
		fConst70 = (((fConst17 + fConst69) / fConst16) + 1.0f);
		fConst71 = (((fConst17 - fConst69) / fConst16) + 1.0f);
		fConst72 = (((fConst11 - fConst13) / fConst10) + 1.0f);
		float fConst73 = (1529.49438f / fConst12);
		fConst74 = (((fConst11 + fConst73) / fConst10) + 1.0f);
		fConst75 = (((fConst11 - fConst73) / fConst10) + 1.0f);
		fConst76 = (((fConst5 - fConst7) / fConst4) + 1.0f);
		float fConst77 = (2914.34912f / fConst6);
		fConst78 = (((fConst5 + fConst77) / fConst4) + 1.0f);
		fConst79 = (((fConst5 - fConst77) / fConst4) + 1.0f);
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.80000000000000004f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(1.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(196.0f);
		fHslider4 = FAUSTFLOAT(0.11f);
		fHslider5 = FAUSTFLOAT(0.12f);
		fHslider6 = FAUSTFLOAT(1.0f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; (l0 < 2); l0 = (l0 + 1)) {
			iRec7[l0] = 0;
		}
		for (int l1 = 0; (l1 < 2); l1 = (l1 + 1)) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; (l2 < 2); l2 = (l2 + 1)) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; (l3 < 2); l3 = (l3 + 1)) {
			iRec8[l3] = 0;
		}
		for (int l4 = 0; (l4 < 5); l4 = (l4 + 1)) {
			fRec6[l4] = 0.0f;
		}
		for (int l5 = 0; (l5 < 2); l5 = (l5 + 1)) {
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; (l6 < 2); l6 = (l6 + 1)) {
			fRec9[l6] = 0.0f;
		}
		for (int l7 = 0; (l7 < 2); l7 = (l7 + 1)) {
			fRec10[l7] = 0.0f;
		}
		IOTA = 0;
		for (int l8 = 0; (l8 < 4096); l8 = (l8 + 1)) {
			fVec3[l8] = 0.0f;
		}
		for (int l9 = 0; (l9 < 3); l9 = (l9 + 1)) {
			fRec5[l9] = 0.0f;
		}
		for (int l10 = 0; (l10 < 3); l10 = (l10 + 1)) {
			fRec4[l10] = 0.0f;
		}
		for (int l11 = 0; (l11 < 3); l11 = (l11 + 1)) {
			fRec3[l11] = 0.0f;
		}
		for (int l12 = 0; (l12 < 3); l12 = (l12 + 1)) {
			fRec2[l12] = 0.0f;
		}
		for (int l13 = 0; (l13 < 3); l13 = (l13 + 1)) {
			fRec1[l13] = 0.0f;
		}
		for (int l14 = 0; (l14 < 2); l14 = (l14 + 1)) {
			fVec4[l14] = 0.0f;
		}
		for (int l15 = 0; (l15 < 2); l15 = (l15 + 1)) {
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
	
	virtual FaustEktaraDSP* clone() {
		return new FaustEktaraDSP();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("ektara");
		ui_interface->addHorizontalSlider("bend_depth", &fHslider4, FAUSTFLOAT(0.109999999f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.300000012f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("bend_time", &fHslider5, FAUSTFLOAT(0.119999997f), FAUSTFLOAT(0.0299999993f), FAUSTFLOAT(0.349999994f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("decay_scale", &fHslider6, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.200000003f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0500000007f));
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(196.0f), FAUSTFLOAT(110.0f), FAUSTFLOAT(600.0f), FAUSTFLOAT(0.100000001f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(0.800000012f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->declare(&fHslider1, "style", "knob");
		ui_interface->addHorizontalSlider("strike", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("velocity", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = (74.4000015f * float(fHslider0));
		float fSlow1 = float(fHslider1);
		int iSlow2 = (fSlow1 == 2.0f);
		float fSlow3 = (iSlow2 ? 1.04999995f : 0.800000012f);
		float fSlow4 = float(fHslider2);
		float fSlow5 = (4.65661287e-10f * fSlow4);
		float fSlow6 = float(fButton0);
		float fSlow7 = std::max<float>(1.0f, (fConst0 * (iSlow2 ? 0.00200000009f : 0.00350000011f)));
		float fSlow8 = (iSlow2 ? 0.899999976f : 0.720000029f);
		float fThen3 = ((2600.0f * fSlow4) + 3800.0f);
		float fSlow9 = (1.0f / std::tan((fConst59 * (iSlow2 ? 2400.0f : fThen3))));
		float fSlow10 = (1.0f - fSlow9);
		float fSlow11 = (fSlow9 + 1.0f);
		float fSlow12 = float(fHslider3);
		int iSlow13 = (fSlow1 == 1.0f);
		int iSlow14 = (fSlow1 == 3.0f);
		float fSlow15 = float(fHslider4);
		float fThen4 = (0.449999988f * fSlow15);
		float fElse4 = (1.45000005f * fSlow15);
		float fThen5 = (iSlow14 ? fElse4 : fThen4);
		float fThen6 = (iSlow2 ? 0.0199999996f : fThen5);
		float fElse6 = std::max<float>((2.0f * fSlow15), 0.219999999f);
		float fSlow16 = (iSlow13 ? fElse6 : fThen6);
		float fSlow17 = float(fHslider5);
		float fThen8 = (iSlow14 ? 0.219999999f : fSlow17);
		float fElse8 = std::max<float>(fSlow17, 0.180000007f);
		float fSlow18 = std::max<float>(1.0f, (fConst0 * (iSlow13 ? fElse8 : fThen8)));
		float fThen10 = std::max<float>(0.449999988f, (1.45000005f * (std::pow((196.0f / std::max<float>(110.0f, fSlow12)), 0.25f) * float(fHslider6))));
		float fSlow19 = (iSlow2 ? 0.129999995f : fThen10);
		for (int i0 = 0; (i0 < count); i0 = (i0 + 1)) {
			iRec7[0] = ((1103515245 * iRec7[1]) + 12345);
			fVec0[0] = fSlow6;
			float fTemp0 = (fSlow6 - fVec0[1]);
			float fTemp1 = float((fTemp0 > 0.0f));
			float fTemp2 = (fTemp0 * fTemp1);
			fVec1[0] = fTemp2;
			iRec8[0] = (((iRec8[1] + (iRec8[1] > 0)) * (fTemp2 <= fVec1[1])) + (fTemp2 > fVec1[1]));
			float fTemp3 = float(iRec8[0]);
			float fTempFTZ0 = ((fSlow5 * (float(iRec7[0]) * std::max<float>(0.0f, std::min<float>((fConst46 * fTemp3), (((fConst45 - fTemp3) / fSlow7) + 1.0f))))) - (fConst47 * ((((fConst52 * fRec6[1]) + (fConst53 * fRec6[2])) + (fConst54 * fRec6[3])) + (fConst55 * fRec6[4]))));
			fRec6[0] = ((std::fabs(fTempFTZ0) > 1.17549435e-38f) ? fTempFTZ0 : 0.0f);
			float fTemp4 = (fSlow4 * ((fTemp0 * fSlow8) * fTemp1));
			fVec2[0] = fTemp4;
			float fTempFTZ1 = (0.0f - (fConst57 * ((fConst58 * fRec9[1]) - (fTemp4 + fVec2[1]))));
			fRec9[0] = ((std::fabs(fTempFTZ1) > 1.17549435e-38f) ? fTempFTZ1 : 0.0f);
			float fTempFTZ2 = (0.0f - (((fRec10[1] * fSlow10) - (fRec5[1] + fRec5[2])) / fSlow11));
			fRec10[0] = ((std::fabs(fTempFTZ2) > 1.17549435e-38f) ? fTempFTZ2 : 0.0f);
			float fElse9 = std::cos((4.19999981f * std::max<float>(0.0f, std::min<float>((fConst63 * fTemp3), (1.0f - (fConst64 * (fTemp3 - fConst62)))))));
			float fTemp5 = std::max<float>(2.0f, (fConst0 / std::max<float>(85.0f, (fSlow12 * (1.0f - ((fSlow16 * std::max<float>(0.0f, std::min<float>((fConst61 * fTemp3), (((fConst60 - fTemp3) / fSlow18) + 1.0f)))) * (iSlow14 ? fElse9 : 1.0f)))))));
			float fTemp6 = ((fConst42 * (fSlow3 * (((fConst44 * fRec6[2]) + (fConst35 * fRec6[0])) + (fConst35 * fRec6[4])))) + (fRec9[0] + (fRec10[0] * std::pow(0.00100000005f, (fConst27 * (fTemp5 / fSlow19))))));
			fVec3[(IOTA & 4095)] = fTemp6;
			float fTemp7 = (fTemp5 + -0.999994993f);
			int iTemp8 = int(fTemp7);
			float fTemp9 = std::floor(fTemp7);
			float fTemp10 = (fTemp5 + (-1.0f - fTemp9));
			float fTemp11 = (fTemp5 + (-2.0f - fTemp9));
			float fTemp12 = (fTemp5 + (-3.0f - fTemp9));
			float fTempFTZ3 = ((((fVec3[((IOTA - std::min<int>(4096, int(std::max<int>(0, int(iTemp8))))) & 4095)] * (0.0f - fTemp10)) * (0.0f - (0.5f * fTemp11))) * (0.0f - (0.333333343f * fTemp12))) + ((fTemp5 - fTemp9) * ((((fVec3[((IOTA - std::min<int>(4096, int(std::max<int>(0, int((iTemp8 + 1)))))) & 4095)] * (0.0f - fTemp11)) * (0.0f - (0.5f * fTemp12))) + (0.5f * ((fTemp10 * fVec3[((IOTA - std::min<int>(4096, int(std::max<int>(0, int((iTemp8 + 2)))))) & 4095)]) * (0.0f - fTemp12)))) + (0.166666672f * ((fTemp10 * fTemp11) * fVec3[((IOTA - std::min<int>(4096, int(std::max<int>(0, int((iTemp8 + 3)))))) & 4095)])))));
			fRec5[0] = ((std::fabs(fTempFTZ3) > 1.17549435e-38f) ? fTempFTZ3 : 0.0f);
			float fTempFTZ4 = (fRec5[0] - (fConst24 * ((fConst65 * fRec4[2]) + (fConst66 * fRec4[1]))));
			fRec4[0] = ((std::fabs(fTempFTZ4) > 1.17549435e-38f) ? fTempFTZ4 : 0.0f);
			float fTemp13 = (fConst21 * fRec3[1]);
			float fTempFTZ5 = ((fConst24 * (((fConst26 * fRec4[0]) + (fConst67 * fRec4[1])) + (fConst26 * fRec4[2]))) - (fConst20 * ((fConst68 * fRec3[2]) + fTemp13)));
			fRec3[0] = ((std::fabs(fTempFTZ5) > 1.17549435e-38f) ? fTempFTZ5 : 0.0f);
			float fTemp14 = (fConst15 * fRec2[1]);
			float fTempFTZ6 = ((fConst20 * ((fTemp13 + (fConst70 * fRec3[0])) + (fConst71 * fRec3[2]))) - (fConst14 * ((fConst72 * fRec2[2]) + fTemp14)));
			fRec2[0] = ((std::fabs(fTempFTZ6) > 1.17549435e-38f) ? fTempFTZ6 : 0.0f);
			float fTemp15 = (fConst9 * fRec1[1]);
			float fTempFTZ7 = ((fConst14 * ((fTemp14 + (fConst74 * fRec2[0])) + (fConst75 * fRec2[2]))) - (fConst8 * ((fConst76 * fRec1[2]) + fTemp15)));
			fRec1[0] = ((std::fabs(fTempFTZ7) > 1.17549435e-38f) ? fTempFTZ7 : 0.0f);
			float fTemp16 = ((fTemp15 + (fConst78 * fRec1[0])) + (fConst79 * fRec1[2]));
			fVec4[0] = fTemp16;
			float fTempFTZ8 = (0.0f - (fConst2 * ((fConst3 * fRec0[1]) - (fConst8 * (fTemp16 + fVec4[1])))));
			fRec0[0] = ((std::fabs(fTempFTZ8) > 1.17549435e-38f) ? fTempFTZ8 : 0.0f);
			output0[i0] = FAUSTFLOAT(std::max<float>(-0.949999988f, std::min<float>(0.949999988f, (fSlow0 * fRec0[0]))));
			iRec7[1] = iRec7[0];
			fVec0[1] = fVec0[0];
			fVec1[1] = fVec1[0];
			iRec8[1] = iRec8[0];
			for (int j0 = 4; (j0 > 0); j0 = (j0 - 1)) {
				fRec6[j0] = fRec6[(j0 - 1)];
			}
			fVec2[1] = fVec2[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			IOTA = (IOTA + 1);
			fRec5[2] = fRec5[1];
			fRec5[1] = fRec5[0];
			fRec4[2] = fRec4[1];
			fRec4[1] = fRec4[0];
			fRec3[2] = fRec3[1];
			fRec3[1] = fRec3[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
			fVec4[1] = fVec4[0];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
