/* ------------------------------------------------------------
copyright: "Copyright (c) 2026 Shashank Khare, MIT License"
name: "benjo"
Code generated with Faust 2.37.3 (https://faust.grame.fr)
Compilation options: -lang cpp -es 1 -single -ftz 1
------------------------------------------------------------ */

#ifndef  __FaustBenjoDSP_H__
#define  __FaustBenjoDSP_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <float.h>
#include <math.h>

static float FaustBenjoDSP_faustpower2_f(float value) {
	return (value * value);
}
static float FaustBenjoDSP_faustpower3_f(float value) {
	return ((value * value) * value);
}
static float FaustBenjoDSP_faustpower4_f(float value) {
	return (((value * value) * value) * value);
}

#ifndef FAUSTCLASS 
#define FAUSTCLASS FaustBenjoDSP
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

class FaustBenjoDSP : public dsp {
	
 private:
	
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst2;
	float fConst3;
	float fConst6;
	float fConst8;
	FAUSTFLOAT fHslider1;
	float fConst9;
	float fConst17;
	float fConst24;
	float fConst26;
	FAUSTFLOAT fHslider2;
	int iRec4[2];
	float fConst27;
	float fConst28;
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fVec1[2];
	int iRec5[2];
	float fConst29;
	float fConst30;
	float fConst35;
	float fConst36;
	float fConst37;
	float fConst38;
	float fRec3[5];
	float fConst40;
	float fConst41;
	float fVec2[2];
	float fRec6[2];
	FAUSTFLOAT fHslider3;
	float fConst42;
	float fRec7[2];
	int IOTA;
	float fVec3[2048];
	float fRec2[3];
	float fConst43;
	float fRec9[2];
	float fVec4[128];
	float fVec5[2048];
	float fRec8[3];
	float fConst44;
	float fConst45;
	float fRec11[2];
	float fVec6[1024];
	float fRec10[3];
	FAUSTFLOAT fHslider4;
	float fRec13[2];
	FAUSTFLOAT fHslider5;
	float fVec7[4096];
	float fRec12[3];
	float fRec15[2];
	FAUSTFLOAT fHslider6;
	float fVec8[8192];
	float fRec14[3];
	float fConst46;
	float fConst47;
	float fRec1[3];
	float fConst48;
	float fVec9[2];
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
		m->declare("filename", "benjo.dsp");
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
		m->declare("name", "benjo");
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
		float fConst1 = (1.0f / std::tan((34557.5195f / fConst0)));
		fConst2 = (1.0f / (fConst1 + 1.0f));
		fConst3 = (1.0f - fConst1);
		float fConst4 = std::tan((439.822968f / fConst0));
		float fConst5 = (1.0f / fConst4);
		fConst6 = (1.0f / (((fConst5 + 1.41421354f) / fConst4) + 1.0f));
		float fConst7 = FaustBenjoDSP_faustpower2_f(fConst4);
		fConst8 = (1.0f / fConst7);
		fConst9 = (1.0f / fConst0);
		float fConst10 = FaustBenjoDSP_faustpower2_f(fConst9);
		float fConst11 = std::tan((28274.334f / fConst0));
		float fConst12 = (fConst0 * fConst11);
		float fConst13 = std::sqrt((4.0f * ((FaustBenjoDSP_faustpower2_f(fConst0) * fConst11) * std::tan((6911.50391f / fConst0)))));
		float fConst14 = FaustBenjoDSP_faustpower2_f(fConst13);
		float fConst15 = ((2.0f * fConst12) - (0.5f * (fConst14 / fConst12)));
		float fConst16 = FaustBenjoDSP_faustpower2_f(fConst15);
		fConst17 = (4.0f * fConst16);
		float fConst18 = (fConst17 + (8.0f * fConst14));
		float fConst19 = (fConst9 * fConst14);
		float fConst20 = (2.82842708f * fConst15);
		float fConst21 = (fConst15 / fConst0);
		float fConst22 = (11.3137083f * fConst21);
		float fConst23 = (((fConst10 * (fConst18 + (fConst19 * (fConst19 + fConst20)))) + fConst22) + 16.0f);
		fConst24 = (0.850000024f * (fConst10 / fConst23));
		float fConst25 = (8.0f * fConst16);
		fConst26 = (0.0f - fConst25);
		fConst27 = std::max<float>(1.0f, (0.000150000007f * fConst0));
		fConst28 = (1.0f / fConst27);
		fConst29 = (1.0f / std::max<float>(1.0f, (0.00249999994f * fConst0)));
		fConst30 = (1.0f / fConst23);
		float fConst31 = (FaustBenjoDSP_faustpower3_f(fConst9) * fConst14);
		float fConst32 = (4.0f * fConst19);
		float fConst33 = (5.65685415f * fConst15);
		float fConst34 = (22.6274166f * fConst21);
		fConst35 = ((fConst31 * (fConst32 + fConst33)) + (-64.0f - fConst34));
		fConst36 = ((fConst10 * ((0.0f - (fConst25 + (16.0f * fConst14))) + (6.0f * (fConst10 * FaustBenjoDSP_faustpower4_f(fConst13))))) + 96.0f);
		fConst37 = ((fConst34 + (fConst31 * (fConst32 - fConst33))) + -64.0f);
		fConst38 = ((fConst10 * (fConst18 + (fConst19 * (fConst19 - fConst20)))) + (16.0f - fConst22));
		float fConst39 = (1.0f / std::tan((29845.1309f / fConst0)));
		fConst40 = (1.0f / (fConst39 + 1.0f));
		fConst41 = (1.0f - fConst39);
		fConst42 = (3.14159274f / fConst0);
		fConst43 = (0.991080284f * fConst0);
		fConst44 = (0.499251127f * fConst0);
		fConst45 = (1.25f / fConst0);
		fConst46 = (((fConst5 + -1.41421354f) / fConst4) + 1.0f);
		fConst47 = (2.0f * (1.0f - fConst8));
		fConst48 = (0.0f - (2.0f / fConst7));
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.80000000000000004f);
		fHslider1 = FAUSTFLOAT(392.0f);
		fHslider2 = FAUSTFLOAT(1.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(1.0f);
		fHslider4 = FAUSTFLOAT(0.65000000000000002f);
		fHslider5 = FAUSTFLOAT(0.0f);
		fHslider6 = FAUSTFLOAT(1.5f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; (l0 < 2); l0 = (l0 + 1)) {
			iRec4[l0] = 0;
		}
		for (int l1 = 0; (l1 < 2); l1 = (l1 + 1)) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; (l2 < 2); l2 = (l2 + 1)) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; (l3 < 2); l3 = (l3 + 1)) {
			iRec5[l3] = 0;
		}
		for (int l4 = 0; (l4 < 5); l4 = (l4 + 1)) {
			fRec3[l4] = 0.0f;
		}
		for (int l5 = 0; (l5 < 2); l5 = (l5 + 1)) {
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; (l6 < 2); l6 = (l6 + 1)) {
			fRec6[l6] = 0.0f;
		}
		for (int l7 = 0; (l7 < 2); l7 = (l7 + 1)) {
			fRec7[l7] = 0.0f;
		}
		IOTA = 0;
		for (int l8 = 0; (l8 < 2048); l8 = (l8 + 1)) {
			fVec3[l8] = 0.0f;
		}
		for (int l9 = 0; (l9 < 3); l9 = (l9 + 1)) {
			fRec2[l9] = 0.0f;
		}
		for (int l10 = 0; (l10 < 2); l10 = (l10 + 1)) {
			fRec9[l10] = 0.0f;
		}
		for (int l11 = 0; (l11 < 128); l11 = (l11 + 1)) {
			fVec4[l11] = 0.0f;
		}
		for (int l12 = 0; (l12 < 2048); l12 = (l12 + 1)) {
			fVec5[l12] = 0.0f;
		}
		for (int l13 = 0; (l13 < 3); l13 = (l13 + 1)) {
			fRec8[l13] = 0.0f;
		}
		for (int l14 = 0; (l14 < 2); l14 = (l14 + 1)) {
			fRec11[l14] = 0.0f;
		}
		for (int l15 = 0; (l15 < 1024); l15 = (l15 + 1)) {
			fVec6[l15] = 0.0f;
		}
		for (int l16 = 0; (l16 < 3); l16 = (l16 + 1)) {
			fRec10[l16] = 0.0f;
		}
		for (int l17 = 0; (l17 < 2); l17 = (l17 + 1)) {
			fRec13[l17] = 0.0f;
		}
		for (int l18 = 0; (l18 < 4096); l18 = (l18 + 1)) {
			fVec7[l18] = 0.0f;
		}
		for (int l19 = 0; (l19 < 3); l19 = (l19 + 1)) {
			fRec12[l19] = 0.0f;
		}
		for (int l20 = 0; (l20 < 2); l20 = (l20 + 1)) {
			fRec15[l20] = 0.0f;
		}
		for (int l21 = 0; (l21 < 8192); l21 = (l21 + 1)) {
			fVec8[l21] = 0.0f;
		}
		for (int l22 = 0; (l22 < 3); l22 = (l22 + 1)) {
			fRec14[l22] = 0.0f;
		}
		for (int l23 = 0; (l23 < 3); l23 = (l23 + 1)) {
			fRec1[l23] = 0.0f;
		}
		for (int l24 = 0; (l24 < 2); l24 = (l24 + 1)) {
			fVec9[l24] = 0.0f;
		}
		for (int l25 = 0; (l25 < 2); l25 = (l25 + 1)) {
			fRec0[l25] = 0.0f;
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
	
	virtual FaustBenjoDSP* clone() {
		return new FaustBenjoDSP();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("benjo");
		ui_interface->addHorizontalSlider("decay_scale", &fHslider3, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.100000001f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0500000007f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(392.0f), FAUSTFLOAT(130.0f), FAUSTFLOAT(2200.0f), FAUSTFLOAT(0.100000001f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(0.800000012f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->addHorizontalSlider("jhala_freq", &fHslider5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2200.0f), FAUSTFLOAT(0.100000001f));
		ui_interface->addHorizontalSlider("jhala_gain", &fHslider4, FAUSTFLOAT(0.649999976f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("jhala_ratio", &fHslider6, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.5f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("velocity", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = (150.0f * float(fHslider0));
		float fSlow1 = std::max<float>(100.0f, float(fHslider1));
		float fSlow2 = std::max<float>(2.0f, (fConst0 / fSlow1));
		float fSlow3 = (fSlow2 + -0.999994993f);
		float fSlow4 = std::floor(fSlow3);
		float fSlow5 = (fSlow2 + (-1.0f - fSlow4));
		float fSlow6 = (fSlow2 + (-2.0f - fSlow4));
		float fSlow7 = (fSlow2 + (-3.0f - fSlow4));
		float fSlow8 = (((0.0f - fSlow5) * (0.0f - (0.5f * fSlow6))) * (0.0f - (0.333333343f * fSlow7)));
		float fSlow9 = float(fHslider2);
		float fSlow10 = (4.65661287e-10f * fSlow9);
		float fSlow11 = float(fButton0);
		float fSlow12 = (0.649999976f * fSlow9);
		float fSlow13 = float(fHslider3);
		float fSlow14 = std::max<float>(0.600000024f, (2.4000001f * (fSlow13 * std::pow((392.0f / fSlow1), 0.180000007f))));
		float fSlow15 = std::pow(0.00100000005f, (fConst9 * (fSlow2 / fSlow14)));
		float fSlow16 = (3500.0f * fSlow9);
		float fSlow17 = (1.0f / std::tan((fConst42 * (fSlow16 + 9500.0f))));
		float fSlow18 = (1.0f / (fSlow17 + 1.0f));
		float fSlow19 = (1.0f - fSlow17);
		int iSlow20 = int(fSlow3);
		int iSlow21 = std::min<int>(4096, std::max<int>(0, iSlow20));
		float fSlow22 = (fSlow2 - fSlow4);
		float fSlow23 = ((0.0f - fSlow6) * (0.0f - (0.5f * fSlow7)));
		int iSlow24 = std::min<int>(4096, std::max<int>(0, (iSlow20 + 1)));
		float fSlow25 = (0.5f * (fSlow5 * (0.0f - fSlow7)));
		int iSlow26 = std::min<int>(4096, std::max<int>(0, (iSlow20 + 2)));
		float fSlow27 = (0.166666672f * (fSlow5 * fSlow6));
		int iSlow28 = std::min<int>(4096, std::max<int>(0, (iSlow20 + 3)));
		float fSlow29 = std::max<float>(2.0f, (fConst43 / fSlow1));
		float fSlow30 = (fSlow29 + -0.999994993f);
		float fSlow31 = std::floor(fSlow30);
		float fSlow32 = (fSlow29 + (-1.0f - fSlow31));
		float fSlow33 = (fSlow29 + (-2.0f - fSlow31));
		float fSlow34 = (fSlow29 + (-3.0f - fSlow31));
		float fSlow35 = (((0.0f - fSlow32) * (0.0f - (0.5f * fSlow33))) * (0.0f - (0.333333343f * fSlow34)));
		float fSlow36 = std::pow(0.00100000005f, (fConst9 * (fSlow29 / fSlow14)));
		int iSlow37 = int(fSlow30);
		int iSlow38 = std::min<int>(4096, std::max<int>(0, iSlow37));
		float fSlow39 = (fSlow29 - fSlow31);
		float fSlow40 = ((0.0f - fSlow33) * (0.0f - (0.5f * fSlow34)));
		int iSlow41 = std::min<int>(4096, std::max<int>(0, (iSlow37 + 1)));
		float fSlow42 = (0.5f * (fSlow32 * (0.0f - fSlow34)));
		int iSlow43 = std::min<int>(4096, std::max<int>(0, (iSlow37 + 2)));
		float fSlow44 = (0.166666672f * (fSlow32 * fSlow33));
		int iSlow45 = std::min<int>(4096, std::max<int>(0, (iSlow37 + 3)));
		float fSlow46 = std::max<float>(2.0f, (fConst44 / fSlow1));
		float fSlow47 = (fSlow46 + -0.999994993f);
		float fSlow48 = std::floor(fSlow47);
		float fSlow49 = (fSlow46 + (-1.0f - fSlow48));
		float fSlow50 = (fSlow46 + (-2.0f - fSlow48));
		float fSlow51 = (fSlow46 + (-3.0f - fSlow48));
		float fSlow52 = (((0.0f - fSlow49) * (0.0f - (0.5f * fSlow50))) * (0.0f - (0.333333343f * fSlow51)));
		float fSlow53 = std::pow(0.00100000005f, (fConst45 * (fSlow46 / fSlow14)));
		int iSlow54 = int(fSlow47);
		int iSlow55 = std::min<int>(4096, std::max<int>(0, iSlow54));
		float fSlow56 = (fSlow46 - fSlow48);
		float fSlow57 = ((0.0f - fSlow50) * (0.0f - (0.5f * fSlow51)));
		int iSlow58 = std::min<int>(4096, std::max<int>(0, (iSlow54 + 1)));
		float fSlow59 = (0.5f * (fSlow49 * (0.0f - fSlow51)));
		int iSlow60 = std::min<int>(4096, std::max<int>(0, (iSlow54 + 2)));
		float fSlow61 = (0.166666672f * (fSlow49 * fSlow50));
		int iSlow62 = std::min<int>(4096, std::max<int>(0, (iSlow54 + 3)));
		float fSlow63 = float(fHslider4);
		float fSlow64 = (1.0f / std::tan((fConst42 * (fSlow16 + 9000.0f))));
		float fSlow65 = (1.0f / (fSlow64 + 1.0f));
		float fSlow66 = (1.0f - fSlow64);
		float fSlow67 = (fConst9 / std::max<float>(0.800000012f, (2.79999995f * fSlow13)));
		float fSlow68 = float(fHslider5);
		float fElse0 = std::max<float>(65.0f, fSlow68);
		float fSlow69 = ((fSlow68 > 0.0f) ? fElse0 : fSlow1);
		float fSlow70 = std::max<float>(2.0f, (fConst0 / fSlow69));
		float fSlow71 = std::pow(0.00100000005f, (fSlow67 * fSlow70));
		float fSlow72 = (fSlow70 + -0.999994993f);
		int iSlow73 = int(fSlow72);
		int iSlow74 = std::min<int>(4096, std::max<int>(0, iSlow73));
		float fSlow75 = std::floor(fSlow72);
		float fSlow76 = (fSlow70 + (-1.0f - fSlow75));
		float fSlow77 = (0.0f - fSlow76);
		float fSlow78 = (fSlow70 + (-2.0f - fSlow75));
		float fSlow79 = (0.0f - (0.5f * fSlow78));
		float fSlow80 = (fSlow70 + (-3.0f - fSlow75));
		float fSlow81 = (0.0f - (0.333333343f * fSlow80));
		float fSlow82 = (fSlow70 - fSlow75);
		int iSlow83 = std::min<int>(4096, std::max<int>(0, (iSlow73 + 1)));
		float fSlow84 = (0.0f - fSlow78);
		float fSlow85 = (0.0f - (0.5f * fSlow80));
		int iSlow86 = std::min<int>(4096, std::max<int>(0, (iSlow73 + 2)));
		float fSlow87 = (0.0f - fSlow80);
		float fSlow88 = (fSlow76 * fSlow78);
		int iSlow89 = std::min<int>(4096, std::max<int>(0, (iSlow73 + 3)));
		float fSlow90 = std::max<float>(2.0f, ((fConst0 / float(fHslider6)) / fSlow69));
		float fSlow91 = std::pow(0.00100000005f, (fSlow67 * fSlow90));
		float fSlow92 = (fSlow90 + -0.999994993f);
		int iSlow93 = int(fSlow92);
		int iSlow94 = std::min<int>(4096, std::max<int>(0, iSlow93));
		float fSlow95 = std::floor(fSlow92);
		float fSlow96 = (fSlow90 + (-1.0f - fSlow95));
		float fSlow97 = (0.0f - fSlow96);
		float fSlow98 = (fSlow90 + (-2.0f - fSlow95));
		float fSlow99 = (0.0f - (0.5f * fSlow98));
		float fSlow100 = (fSlow90 + (-3.0f - fSlow95));
		float fSlow101 = (0.0f - (0.333333343f * fSlow100));
		float fSlow102 = (fSlow90 - fSlow95);
		int iSlow103 = std::min<int>(4096, std::max<int>(0, (iSlow93 + 1)));
		float fSlow104 = (0.0f - fSlow98);
		float fSlow105 = (0.0f - (0.5f * fSlow100));
		int iSlow106 = std::min<int>(4096, std::max<int>(0, (iSlow93 + 2)));
		float fSlow107 = (0.0f - fSlow100);
		float fSlow108 = (fSlow96 * fSlow98);
		int iSlow109 = std::min<int>(4096, std::max<int>(0, (iSlow93 + 3)));
		for (int i0 = 0; (i0 < count); i0 = (i0 + 1)) {
			iRec4[0] = ((1103515245 * iRec4[1]) + 12345);
			fVec0[0] = fSlow11;
			float fTemp0 = (fSlow11 - fVec0[1]);
			float fTemp1 = (fTemp0 * float((fTemp0 > 0.0f)));
			fVec1[0] = fTemp1;
			iRec5[0] = (((iRec5[1] + (iRec5[1] > 0)) * (fTemp1 <= fVec1[1])) + (fTemp1 > fVec1[1]));
			float fTemp2 = float(iRec5[0]);
			float fTempFTZ0 = ((fSlow10 * (float(iRec4[0]) * std::max<float>(0.0f, std::min<float>((fConst28 * fTemp2), ((fConst29 * (fConst27 - fTemp2)) + 1.0f))))) - (fConst30 * ((((fConst35 * fRec3[1]) + (fConst36 * fRec3[2])) + (fConst37 * fRec3[3])) + (fConst38 * fRec3[4]))));
			fRec3[0] = ((std::fabs(fTempFTZ0) > 1.17549435e-38f) ? fTempFTZ0 : 0.0f);
			float fTemp3 = (fConst24 * (((fConst26 * fRec3[2]) + (fConst17 * fRec3[0])) + (fConst17 * fRec3[4])));
			float fTemp4 = (fSlow12 * fTemp1);
			fVec2[0] = fTemp4;
			float fTempFTZ1 = (0.0f - (fConst40 * ((fConst41 * fRec6[1]) - (fTemp4 + fVec2[1]))));
			fRec6[0] = ((std::fabs(fTempFTZ1) > 1.17549435e-38f) ? fTempFTZ1 : 0.0f);
			float fTempFTZ2 = (0.0f - (fSlow18 * ((fSlow19 * fRec7[1]) - (fRec2[1] + fRec2[2]))));
			fRec7[0] = ((std::fabs(fTempFTZ2) > 1.17549435e-38f) ? fTempFTZ2 : 0.0f);
			float fTemp5 = (fTemp3 + (fRec6[0] + (fSlow15 * fRec7[0])));
			fVec3[(IOTA & 2047)] = fTemp5;
			float fTempFTZ3 = ((fSlow8 * fVec3[((IOTA - iSlow21) & 2047)]) + (fSlow22 * (((fSlow23 * fVec3[((IOTA - iSlow24) & 2047)]) + (fSlow25 * fVec3[((IOTA - iSlow26) & 2047)])) + (fSlow27 * fVec3[((IOTA - iSlow28) & 2047)]))));
			fRec2[0] = ((std::fabs(fTempFTZ3) > 1.17549435e-38f) ? fTempFTZ3 : 0.0f);
			float fTempFTZ4 = (0.0f - (fSlow18 * ((fSlow19 * fRec9[1]) - (fRec8[1] + fRec8[2]))));
			fRec9[0] = ((std::fabs(fTempFTZ4) > 1.17549435e-38f) ? fTempFTZ4 : 0.0f);
			float fTemp6 = (fRec6[0] + fTemp3);
			fVec4[(IOTA & 127)] = fTemp6;
			float fTemp7 = ((fSlow36 * fRec9[0]) + (0.949999988f * fVec4[((IOTA - 22) & 127)]));
			fVec5[(IOTA & 2047)] = fTemp7;
			float fTempFTZ5 = ((fSlow35 * fVec5[((IOTA - iSlow38) & 2047)]) + (fSlow39 * (((fSlow40 * fVec5[((IOTA - iSlow41) & 2047)]) + (fSlow42 * fVec5[((IOTA - iSlow43) & 2047)])) + (fSlow44 * fVec5[((IOTA - iSlow45) & 2047)]))));
			fRec8[0] = ((std::fabs(fTempFTZ5) > 1.17549435e-38f) ? fTempFTZ5 : 0.0f);
			float fTempFTZ6 = (0.0f - (fSlow18 * ((fSlow19 * fRec11[1]) - (fRec10[1] + fRec10[2]))));
			fRec11[0] = ((std::fabs(fTempFTZ6) > 1.17549435e-38f) ? fTempFTZ6 : 0.0f);
			float fTemp8 = ((fSlow53 * fRec11[0]) + (0.419999987f * fVec4[((IOTA - 38) & 127)]));
			fVec6[(IOTA & 1023)] = fTemp8;
			float fTempFTZ7 = ((fSlow52 * fVec6[((IOTA - iSlow55) & 1023)]) + (fSlow56 * (((fSlow57 * fVec6[((IOTA - iSlow58) & 1023)]) + (fSlow59 * fVec6[((IOTA - iSlow60) & 1023)])) + (fSlow61 * fVec6[((IOTA - iSlow62) & 1023)]))));
			fRec10[0] = ((std::fabs(fTempFTZ7) > 1.17549435e-38f) ? fTempFTZ7 : 0.0f);
			float fTempFTZ8 = (0.0f - (fSlow65 * ((fSlow66 * fRec13[1]) - (fRec12[1] + fRec12[2]))));
			fRec13[0] = ((std::fabs(fTempFTZ8) > 1.17549435e-38f) ? fTempFTZ8 : 0.0f);
			float fTemp9 = ((fRec13[0] * fSlow71) + (0.850000024f * fVec4[((IOTA - 55) & 127)]));
			fVec7[(IOTA & 4095)] = fTemp9;
			float fTempFTZ9 = ((((fVec7[((IOTA - iSlow74) & 4095)] * fSlow77) * fSlow79) * fSlow81) + (fSlow82 * ((((fVec7[((IOTA - iSlow83) & 4095)] * fSlow84) * fSlow85) + (0.5f * ((fSlow76 * fVec7[((IOTA - iSlow86) & 4095)]) * fSlow87))) + (0.166666672f * (fSlow88 * fVec7[((IOTA - iSlow89) & 4095)])))));
			fRec12[0] = ((std::fabs(fTempFTZ9) > 1.17549435e-38f) ? fTempFTZ9 : 0.0f);
			float fTempFTZ10 = (0.0f - (fSlow65 * ((fSlow66 * fRec15[1]) - (fRec14[1] + fRec14[2]))));
			fRec15[0] = ((std::fabs(fTempFTZ10) > 1.17549435e-38f) ? fTempFTZ10 : 0.0f);
			float fTemp10 = ((fRec15[0] * fSlow91) + (0.75f * fVec4[((IOTA - 85) & 127)]));
			fVec8[(IOTA & 8191)] = fTemp10;
			float fTempFTZ11 = ((((fVec8[((IOTA - iSlow94) & 8191)] * fSlow97) * fSlow99) * fSlow101) + (fSlow102 * ((((fVec8[((IOTA - iSlow103) & 8191)] * fSlow104) * fSlow105) + (0.5f * ((fSlow96 * fVec8[((IOTA - iSlow106) & 8191)]) * fSlow107))) + (0.166666672f * (fSlow108 * fVec8[((IOTA - iSlow109) & 8191)])))));
			fRec14[0] = ((std::fabs(fTempFTZ11) > 1.17549435e-38f) ? fTempFTZ11 : 0.0f);
			float fTempFTZ12 = (((0.449999988f * ((fRec2[0] + fRec8[0]) + fRec10[0])) + (fSlow63 * (fRec12[0] + fRec14[0]))) - (fConst6 * ((fConst46 * fRec1[2]) + (fConst47 * fRec1[1]))));
			fRec1[0] = ((std::fabs(fTempFTZ12) > 1.17549435e-38f) ? fTempFTZ12 : 0.0f);
			float fTemp11 = (((fConst8 * fRec1[0]) + (fConst48 * fRec1[1])) + (fConst8 * fRec1[2]));
			fVec9[0] = fTemp11;
			float fTempFTZ13 = (0.0f - (fConst2 * ((fConst3 * fRec0[1]) - (fConst6 * (fTemp11 + fVec9[1])))));
			fRec0[0] = ((std::fabs(fTempFTZ13) > 1.17549435e-38f) ? fTempFTZ13 : 0.0f);
			output0[i0] = FAUSTFLOAT(std::max<float>(-0.949999988f, std::min<float>(0.949999988f, (fSlow0 * fRec0[0]))));
			iRec4[1] = iRec4[0];
			fVec0[1] = fVec0[0];
			fVec1[1] = fVec1[0];
			iRec5[1] = iRec5[0];
			for (int j0 = 4; (j0 > 0); j0 = (j0 - 1)) {
				fRec3[j0] = fRec3[(j0 - 1)];
			}
			fVec2[1] = fVec2[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			IOTA = (IOTA + 1);
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec9[1] = fRec9[0];
			fRec8[2] = fRec8[1];
			fRec8[1] = fRec8[0];
			fRec11[1] = fRec11[0];
			fRec10[2] = fRec10[1];
			fRec10[1] = fRec10[0];
			fRec13[1] = fRec13[0];
			fRec12[2] = fRec12[1];
			fRec12[1] = fRec12[0];
			fRec15[1] = fRec15[0];
			fRec14[2] = fRec14[1];
			fRec14[1] = fRec14[0];
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
			fVec9[1] = fVec9[0];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
