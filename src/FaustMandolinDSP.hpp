/* ------------------------------------------------------------
copyright: "Copyright (c) 2026 Shashank Khare, MIT License"
name: "mandolin"
Code generated with Faust 2.37.3 (https://faust.grame.fr)
Compilation options: -lang cpp -es 1 -single -ftz 1
------------------------------------------------------------ */

#ifndef  __FaustMandolinDSP_H__
#define  __FaustMandolinDSP_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <float.h>
#include <math.h>

class FaustMandolinDSPSIG0 {
	
  private:
	
	int iVec0[2];
	int iRec8[2];
	
  public:
	
	int getNumInputsFaustMandolinDSPSIG0() {
		return 0;
	}
	int getNumOutputsFaustMandolinDSPSIG0() {
		return 1;
	}
	
	void instanceInitFaustMandolinDSPSIG0(int sample_rate) {
		for (int l1 = 0; (l1 < 2); l1 = (l1 + 1)) {
			iVec0[l1] = 0;
		}
		for (int l2 = 0; (l2 < 2); l2 = (l2 + 1)) {
			iRec8[l2] = 0;
		}
	}
	
	void fillFaustMandolinDSPSIG0(int count, float* table) {
		for (int i1 = 0; (i1 < count); i1 = (i1 + 1)) {
			iVec0[0] = 1;
			iRec8[0] = ((iVec0[1] + iRec8[1]) % 65536);
			table[i1] = std::sin((9.58738019e-05f * float(iRec8[0])));
			iVec0[1] = iVec0[0];
			iRec8[1] = iRec8[0];
		}
	}

};

static FaustMandolinDSPSIG0* newFaustMandolinDSPSIG0() { return (FaustMandolinDSPSIG0*)new FaustMandolinDSPSIG0(); }
static void deleteFaustMandolinDSPSIG0(FaustMandolinDSPSIG0* dsp) { delete dsp; }

static float FaustMandolinDSP_faustpower2_f(float value) {
	return (value * value);
}
static float ftbl0FaustMandolinDSPSIG0[65536];
static float FaustMandolinDSP_faustpower3_f(float value) {
	return ((value * value) * value);
}
static float FaustMandolinDSP_faustpower4_f(float value) {
	return (((value * value) * value) * value);
}

#ifndef FAUSTCLASS 
#define FAUSTCLASS FaustMandolinDSP
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

class FaustMandolinDSP : public dsp {
	
 private:
	
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fConst6;
	float fConst7;
	float fConst12;
	float fConst13;
	float fConst18;
	float fConst19;
	float fConst22;
	float fConst24;
	FAUSTFLOAT fHslider2;
	float fConst25;
	float fConst26;
	FAUSTFLOAT fHslider3;
	int iRec7[2];
	float fConst27;
	float fRec9[2];
	float fConst28;
	float fConst29;
	FAUSTFLOAT fButton0;
	float fVec1[2];
	float fConst30;
	float fRec11[2];
	float fVec2[2];
	int iRec10[2];
	float fConst31;
	float fConst32;
	float fConst33;
	float fConst34;
	float fConst35;
	float fConst36;
	float fConst37;
	float fConst38;
	float fRec6[5];
	float fVec3[2];
	float fRec12[2];
	float fRec13[2];
	FAUSTFLOAT fHslider4;
	int IOTA;
	float fVec4[512];
	float fVec5[1024];
	float fRec5[3];
	FAUSTFLOAT fHslider5;
	float fConst39;
	float fRec15[2];
	float fConst40;
	float fVec6[128];
	float fVec7[1024];
	float fRec14[3];
	float fConst41;
	float fConst42;
	float fRec4[3];
	float fConst43;
	float fConst44;
	float fRec3[3];
	float fConst46;
	float fConst47;
	float fConst48;
	float fRec2[3];
	float fConst50;
	float fConst51;
	float fConst52;
	float fRec1[3];
	float fConst54;
	float fConst55;
	float fVec8[2];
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
		m->declare("filename", "mandolin.dsp");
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
		m->declare("name", "mandolin");
		m->declare("noises.lib/name", "Faust Noise Generator Library");
		m->declare("noises.lib/version", "0.1");
		m->declare("oscillators.lib/name", "Faust Oscillator Library");
		m->declare("oscillators.lib/version", "0.1");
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
		FaustMandolinDSPSIG0* sig0 = newFaustMandolinDSPSIG0();
		sig0->instanceInitFaustMandolinDSPSIG0(sample_rate);
		sig0->fillFaustMandolinDSPSIG0(65536, ftbl0FaustMandolinDSPSIG0);
		deleteFaustMandolinDSPSIG0(sig0);
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(192000.0f, std::max<float>(1.0f, float(fSampleRate)));
		fConst1 = (3.14159274f / fConst0);
		float fConst2 = std::tan((3015.92896f / fConst0));
		float fConst3 = (1.0f / fConst2);
		float fConst4 = (fConst0 * std::sin((6031.85791f / fConst0)));
		float fConst5 = (1822.12378f / fConst4);
		fConst6 = (1.0f / (((fConst3 + fConst5) / fConst2) + 1.0f));
		fConst7 = (2.0f * (1.0f - (1.0f / FaustMandolinDSP_faustpower2_f(fConst2))));
		float fConst8 = std::tan((1335.17688f / fConst0));
		float fConst9 = (1.0f / fConst8);
		float fConst10 = (fConst0 * std::sin((2670.35376f / fConst0)));
		float fConst11 = (659.734436f / fConst10);
		fConst12 = (1.0f / (((fConst9 + fConst11) / fConst8) + 1.0f));
		fConst13 = (2.0f * (1.0f - (1.0f / FaustMandolinDSP_faustpower2_f(fConst8))));
		float fConst14 = std::tan((973.893738f / fConst0));
		float fConst15 = (1.0f / fConst14);
		float fConst16 = (fConst0 * std::sin((1947.78748f / fConst0)));
		float fConst17 = (439.822968f / fConst16);
		fConst18 = (1.0f / (((fConst15 + fConst17) / fConst14) + 1.0f));
		fConst19 = (2.0f * (1.0f - (1.0f / FaustMandolinDSP_faustpower2_f(fConst14))));
		float fConst20 = std::tan((518.362793f / fConst0));
		float fConst21 = (1.0f / fConst20);
		fConst22 = (1.0f / (((fConst21 + 1.41421354f) / fConst20) + 1.0f));
		float fConst23 = FaustMandolinDSP_faustpower2_f(fConst20);
		fConst24 = (1.0f / fConst23);
		fConst25 = (1.0f / fConst0);
		fConst26 = FaustMandolinDSP_faustpower2_f(fConst25);
		fConst27 = (5.75f / fConst0);
		fConst28 = std::max<float>(1.0f, (0.000150000007f * fConst0));
		fConst29 = (1.0f / fConst28);
		fConst30 = (11.5f / fConst0);
		fConst31 = FaustMandolinDSP_faustpower3_f(fConst25);
		fConst32 = (4.0f * (FaustMandolinDSP_faustpower2_f(fConst0) * std::tan((5026.54834f / fConst0))));
		fConst33 = (2.0f * fConst0);
		fConst34 = (0.5f / fConst0);
		fConst35 = (4.0f * fConst25);
		fConst36 = (22.6274166f / fConst0);
		fConst37 = (6.0f * fConst26);
		fConst38 = (11.3137083f / fConst0);
		fConst39 = (2.95309711f / fConst0);
		fConst40 = (0.847457647f / fConst0);
		fConst41 = (((fConst21 + -1.41421354f) / fConst20) + 1.0f);
		fConst42 = (2.0f * (1.0f - fConst24));
		fConst43 = (0.0f - (2.0f / fConst23));
		fConst44 = (((fConst15 - fConst17) / fConst14) + 1.0f);
		float fConst45 = (738.376587f / fConst16);
		fConst46 = (((fConst15 + fConst45) / fConst14) + 1.0f);
		fConst47 = (((fConst15 - fConst45) / fConst14) + 1.0f);
		fConst48 = (((fConst9 - fConst11) / fConst8) + 1.0f);
		float fConst49 = (987.118225f / fConst10);
		fConst50 = (((fConst9 + fConst49) / fConst8) + 1.0f);
		fConst51 = (((fConst9 - fConst49) / fConst8) + 1.0f);
		fConst52 = (((fConst3 - fConst5) / fConst2) + 1.0f);
		float fConst53 = (2573.81812f / fConst4);
		fConst54 = (((fConst3 + fConst53) / fConst2) + 1.0f);
		fConst55 = (((fConst3 - fConst53) / fConst2) + 1.0f);
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.80000000000000004f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(440.0f);
		fHslider3 = FAUSTFLOAT(1.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider4 = FAUSTFLOAT(1.0f);
		fHslider5 = FAUSTFLOAT(6.0f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; (l0 < 2); l0 = (l0 + 1)) {
			iRec7[l0] = 0;
		}
		for (int l3 = 0; (l3 < 2); l3 = (l3 + 1)) {
			fRec9[l3] = 0.0f;
		}
		for (int l4 = 0; (l4 < 2); l4 = (l4 + 1)) {
			fVec1[l4] = 0.0f;
		}
		for (int l5 = 0; (l5 < 2); l5 = (l5 + 1)) {
			fRec11[l5] = 0.0f;
		}
		for (int l6 = 0; (l6 < 2); l6 = (l6 + 1)) {
			fVec2[l6] = 0.0f;
		}
		for (int l7 = 0; (l7 < 2); l7 = (l7 + 1)) {
			iRec10[l7] = 0;
		}
		for (int l8 = 0; (l8 < 5); l8 = (l8 + 1)) {
			fRec6[l8] = 0.0f;
		}
		for (int l9 = 0; (l9 < 2); l9 = (l9 + 1)) {
			fVec3[l9] = 0.0f;
		}
		for (int l10 = 0; (l10 < 2); l10 = (l10 + 1)) {
			fRec12[l10] = 0.0f;
		}
		for (int l11 = 0; (l11 < 2); l11 = (l11 + 1)) {
			fRec13[l11] = 0.0f;
		}
		IOTA = 0;
		for (int l12 = 0; (l12 < 512); l12 = (l12 + 1)) {
			fVec4[l12] = 0.0f;
		}
		for (int l13 = 0; (l13 < 1024); l13 = (l13 + 1)) {
			fVec5[l13] = 0.0f;
		}
		for (int l14 = 0; (l14 < 3); l14 = (l14 + 1)) {
			fRec5[l14] = 0.0f;
		}
		for (int l15 = 0; (l15 < 2); l15 = (l15 + 1)) {
			fRec15[l15] = 0.0f;
		}
		for (int l16 = 0; (l16 < 128); l16 = (l16 + 1)) {
			fVec6[l16] = 0.0f;
		}
		for (int l17 = 0; (l17 < 1024); l17 = (l17 + 1)) {
			fVec7[l17] = 0.0f;
		}
		for (int l18 = 0; (l18 < 3); l18 = (l18 + 1)) {
			fRec14[l18] = 0.0f;
		}
		for (int l19 = 0; (l19 < 3); l19 = (l19 + 1)) {
			fRec4[l19] = 0.0f;
		}
		for (int l20 = 0; (l20 < 3); l20 = (l20 + 1)) {
			fRec3[l20] = 0.0f;
		}
		for (int l21 = 0; (l21 < 3); l21 = (l21 + 1)) {
			fRec2[l21] = 0.0f;
		}
		for (int l22 = 0; (l22 < 3); l22 = (l22 + 1)) {
			fRec1[l22] = 0.0f;
		}
		for (int l23 = 0; (l23 < 2); l23 = (l23 + 1)) {
			fVec8[l23] = 0.0f;
		}
		for (int l24 = 0; (l24 < 2); l24 = (l24 + 1)) {
			fRec0[l24] = 0.0f;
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
	
	virtual FaustMandolinDSP* clone() {
		return new FaustMandolinDSP();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("mandolin");
		ui_interface->addHorizontalSlider("decay_scale", &fHslider4, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.200000003f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0500000007f));
		ui_interface->addHorizontalSlider("detune", &fHslider5, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(10.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(440.0f), FAUSTFLOAT(196.0f), FAUSTFLOAT(1600.0f), FAUSTFLOAT(0.100000001f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(0.800000012f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->declare(&fHslider1, "style", "knob");
		ui_interface->addHorizontalSlider("strike", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("velocity", &fHslider3, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = (330.0f * float(fHslider0));
		float fSlow1 = float(fHslider1);
		int iSlow2 = (fSlow1 == 3.0f);
		float fSlow3 = (1.0f / std::tan((fConst1 * (iSlow2 ? 3800.0f : 5800.0f))));
		float fSlow4 = (1.0f - fSlow3);
		float fSlow5 = std::max<float>(180.0f, float(fHslider2));
		float fSlow6 = (fConst0 / fSlow5);
		float fSlow7 = std::max<float>(2.0f, fSlow6);
		float fSlow8 = (fSlow7 + -0.999994993f);
		float fSlow9 = std::floor(fSlow8);
		float fSlow10 = (fSlow7 + (-1.0f - fSlow9));
		float fSlow11 = (fSlow7 + (-2.0f - fSlow9));
		float fSlow12 = (fSlow7 + (-3.0f - fSlow9));
		float fSlow13 = (((0.0f - fSlow10) * (0.0f - (0.5f * fSlow11))) * (0.0f - (0.333333343f * fSlow12)));
		float fSlow14 = (iSlow2 ? 0.349999994f : 0.850000024f);
		float fSlow15 = float(fHslider3);
		float fSlow16 = (4.65661287e-10f * fSlow15);
		int iSlow17 = (fSlow1 == 2.0f);
		float fSlow18 = float(fButton0);
		float fSlow19 = std::max<float>(1.0f, (fConst0 * (iSlow2 ? 0.00419999985f : 0.00219999999f)));
		float fSlow20 = std::tan((fConst1 * (iSlow2 ? 3800.0f : 7500.0f)));
		float fSlow21 = std::sqrt((fConst32 * fSlow20));
		float fSlow22 = FaustMandolinDSP_faustpower2_f(fSlow21);
		float fSlow23 = ((fConst33 * fSlow20) - (fConst34 * (fSlow22 / fSlow20)));
		float fSlow24 = (5.65685415f * fSlow23);
		float fSlow25 = (fConst35 * fSlow22);
		float fSlow26 = (fConst36 * fSlow23);
		float fSlow27 = ((fConst31 * (fSlow22 * (fSlow24 + fSlow25))) + (-64.0f - fSlow26));
		float fSlow28 = FaustMandolinDSP_faustpower2_f(fSlow23);
		float fSlow29 = (8.0f * fSlow28);
		float fSlow30 = ((fConst26 * ((0.0f - (fSlow29 + (16.0f * fSlow22))) + (fConst37 * FaustMandolinDSP_faustpower4_f(fSlow21)))) + 96.0f);
		float fSlow31 = ((fSlow26 + (fConst31 * (fSlow22 * (fSlow25 - fSlow24)))) + -64.0f);
		float fSlow32 = ((4.0f * fSlow28) + (8.0f * fSlow22));
		float fSlow33 = (fConst25 * fSlow22);
		float fSlow34 = (2.82842708f * fSlow23);
		float fSlow35 = (fConst38 * fSlow23);
		float fSlow36 = ((fConst26 * (fSlow32 + (fConst25 * (fSlow22 * (fSlow33 - fSlow34))))) + (16.0f - fSlow35));
		float fSlow37 = (((fConst26 * (fSlow32 + (fConst25 * (fSlow22 * (fSlow33 + fSlow34))))) + fSlow35) + 16.0f);
		float fSlow38 = (0.0f - fSlow29);
		float fSlow39 = (1.0f / std::tan((fConst1 * (iSlow2 ? 2600.0f : 7200.0f))));
		float fSlow40 = (1.0f - fSlow39);
		int iSlow41 = (fSlow1 == 1.0f);
		float fThen8 = (iSlow2 ? 0.419999987f : 0.699999988f);
		float fSlow42 = (iSlow41 ? 0.949999988f : fThen8);
		float fSlow43 = (fSlow39 + 1.0f);
		float fThen9 = std::max<float>(((3200.0f * fSlow15) + 5200.0f), (6.0f * fSlow5));
		float fElse9 = ((1400.0f * fSlow15) + 3000.0f);
		float fThen10 = (iSlow2 ? fElse9 : fThen9);
		float fElse10 = ((1200.0f * fSlow15) + 2600.0f);
		float fSlow44 = (iSlow41 ? fElse10 : fThen10);
		float fSlow45 = (1.0f / std::tan((fConst1 * fSlow44)));
		float fSlow46 = (1.0f - fSlow45);
		float fSlow47 = (fSlow45 + 1.0f);
		float fSlow48 = std::max<float>(0.419999987f, (1.5f * (std::pow((440.0f / fSlow5), 0.349999994f) * float(fHslider4))));
		float fElse11 = (0.550000012f * fSlow48);
		float fThen12 = (iSlow17 ? fElse11 : fSlow48);
		float fSlow49 = (iSlow41 ? 0.109999999f : fThen12);
		float fSlow50 = std::pow(0.00100000005f, ((fConst25 * fSlow7) / fSlow49));
		float fSlow51 = std::max<float>(1.0f, std::min<float>(512.0f, (fSlow6 * (iSlow2 ? 0.340000004f : 0.159999996f))));
		float fSlow52 = (fSlow51 + 4.99999987e-06f);
		int iSlow53 = int(fSlow52);
		int iSlow54 = std::min<int>(512, std::max<int>(0, iSlow53));
		float fSlow55 = std::floor(fSlow52);
		float fSlow56 = (0.0f - (fSlow51 + (-1.0f - fSlow55)));
		float fSlow57 = (fSlow51 - fSlow55);
		int iSlow58 = std::min<int>(512, std::max<int>(0, (iSlow53 + 1)));
		int iSlow59 = int(fSlow8);
		int iSlow60 = std::min<int>(4096, std::max<int>(0, iSlow59));
		float fSlow61 = (fSlow7 - fSlow9);
		float fSlow62 = ((0.0f - fSlow11) * (0.0f - (0.5f * fSlow12)));
		int iSlow63 = std::min<int>(4096, std::max<int>(0, (iSlow59 + 1)));
		float fSlow64 = (0.5f * (fSlow10 * (0.0f - fSlow12)));
		int iSlow65 = std::min<int>(4096, std::max<int>(0, (iSlow59 + 2)));
		float fSlow66 = (0.166666672f * (fSlow10 * fSlow11));
		int iSlow67 = std::min<int>(4096, std::max<int>(0, (iSlow59 + 3)));
		float fSlow68 = std::max<float>(2.0f, (fConst0 / (fSlow5 * std::pow(2.0f, (0.000833333354f * float(fHslider5))))));
		float fSlow69 = (fSlow68 + -0.999994993f);
		float fSlow70 = std::floor(fSlow69);
		float fSlow71 = (fSlow68 + (-1.0f - fSlow70));
		float fSlow72 = (fSlow68 + (-2.0f - fSlow70));
		float fSlow73 = (fSlow68 + (-3.0f - fSlow70));
		float fSlow74 = (((0.0f - fSlow71) * (0.0f - (0.5f * fSlow72))) * (0.0f - (0.333333343f * fSlow73)));
		float fSlow75 = (1.0f / std::tan((fConst39 * fSlow44)));
		float fSlow76 = (1.0f - fSlow75);
		float fSlow77 = (fSlow75 + 1.0f);
		float fSlow78 = std::pow(0.00100000005f, ((fConst40 * fSlow68) / fSlow49));
		int iSlow79 = int(fSlow69);
		int iSlow80 = std::min<int>(4096, std::max<int>(0, iSlow79));
		float fSlow81 = (fSlow68 - fSlow70);
		float fSlow82 = ((0.0f - fSlow72) * (0.0f - (0.5f * fSlow73)));
		int iSlow83 = std::min<int>(4096, std::max<int>(0, (iSlow79 + 1)));
		float fSlow84 = (0.5f * (fSlow71 * (0.0f - fSlow73)));
		int iSlow85 = std::min<int>(4096, std::max<int>(0, (iSlow79 + 2)));
		float fSlow86 = (0.166666672f * (fSlow71 * fSlow72));
		int iSlow87 = std::min<int>(4096, std::max<int>(0, (iSlow79 + 3)));
		float fSlow88 = (fSlow3 + 1.0f);
		for (int i0 = 0; (i0 < count); i0 = (i0 + 1)) {
			iRec7[0] = ((1103515245 * iRec7[1]) + 12345);
			float fTempFTZ0 = (fConst27 + (fRec9[1] - std::floor((fConst27 + fRec9[1]))));
			fRec9[0] = ((std::fabs(fTempFTZ0) > 1.17549435e-38f) ? fTempFTZ0 : 0.0f);
			float fElse2 = (0.600000024f * ((0.119999997f * (ftbl0FaustMandolinDSPSIG0[int((65536.0f * fRec9[0]))] + 1.0f)) + 0.75999999f));
			float fTemp0 = (iSlow17 ? fElse2 : 1.0f);
			fVec1[0] = fSlow18;
			float fTemp1 = (fSlow18 - fVec1[1]);
			float fTemp2 = (fTemp1 * float((fTemp1 > 0.0f)));
			float fTempFTZ1 = (fConst30 + (fRec11[1] - std::floor((fConst30 + fRec11[1]))));
			fRec11[0] = ((std::fabs(fTempFTZ1) > 1.17549435e-38f) ? fTempFTZ1 : 0.0f);
			float fElse3 = std::max<float>(fTemp2, float(((fSlow18 * float(((fRec11[0] - fRec11[1]) < 0.0f))) > 0.5f)));
			float fTemp3 = (iSlow17 ? fElse3 : fTemp2);
			fVec2[0] = fTemp3;
			iRec10[0] = (((iRec10[1] + (iRec10[1] > 0)) * (fTemp3 <= fVec2[1])) + (fTemp3 > fVec2[1]));
			float fTemp4 = float(iRec10[0]);
			float fTempFTZ2 = ((fSlow16 * ((float(iRec7[0]) * fTemp0) * std::max<float>(0.0f, std::min<float>((fConst29 * fTemp4), (((fConst28 - fTemp4) / fSlow19) + 1.0f))))) - (((((fRec6[1] * fSlow27) + (fRec6[2] * fSlow30)) + (fRec6[3] * fSlow31)) + (fRec6[4] * fSlow36)) / fSlow37));
			fRec6[0] = ((std::fabs(fTempFTZ2) > 1.17549435e-38f) ? fTempFTZ2 : 0.0f);
			float fTemp5 = (fConst26 * ((fSlow14 * (((fRec6[2] * fSlow38) + (4.0f * (fRec6[0] * fSlow28))) + (4.0f * (fSlow28 * fRec6[4])))) / fSlow37));
			float fTemp6 = (fSlow15 * ((fSlow42 * fTemp3) * fTemp0));
			fVec3[0] = fTemp6;
			float fTempFTZ3 = (0.0f - (((fRec12[1] * fSlow40) - (fTemp6 + fVec3[1])) / fSlow43));
			fRec12[0] = ((std::fabs(fTempFTZ3) > 1.17549435e-38f) ? fTempFTZ3 : 0.0f);
			float fTempFTZ4 = (0.0f - (((fRec13[1] * fSlow46) - (fRec5[1] + fRec5[2])) / fSlow47));
			fRec13[0] = ((std::fabs(fTempFTZ4) > 1.17549435e-38f) ? fTempFTZ4 : 0.0f);
			float fTemp7 = (fRec12[0] + fTemp5);
			fVec4[(IOTA & 511)] = fTemp7;
			float fTemp8 = (0.779999971f * ((fVec4[((IOTA - iSlow54) & 511)] * fSlow56) + (fSlow57 * fVec4[((IOTA - iSlow58) & 511)])));
			float fTemp9 = ((fTemp5 + (fRec12[0] + (fRec13[0] * fSlow50))) - fTemp8);
			fVec5[(IOTA & 1023)] = fTemp9;
			float fTempFTZ5 = ((fSlow13 * fVec5[((IOTA - iSlow60) & 1023)]) + (fSlow61 * (((fSlow62 * fVec5[((IOTA - iSlow63) & 1023)]) + (fSlow64 * fVec5[((IOTA - iSlow65) & 1023)])) + (fSlow66 * fVec5[((IOTA - iSlow67) & 1023)]))));
			fRec5[0] = ((std::fabs(fTempFTZ5) > 1.17549435e-38f) ? fTempFTZ5 : 0.0f);
			float fTempFTZ6 = (0.0f - (((fRec15[1] * fSlow76) - (fRec14[1] + fRec14[2])) / fSlow77));
			fRec15[0] = ((std::fabs(fTempFTZ6) > 1.17549435e-38f) ? fTempFTZ6 : 0.0f);
			fVec6[(IOTA & 127)] = (fTemp7 - fTemp8);
			float fTemp10 = ((fRec15[0] * fSlow78) + (0.959999979f * fVec6[((IOTA - 86) & 127)]));
			fVec7[(IOTA & 1023)] = fTemp10;
			float fTempFTZ7 = ((fSlow74 * fVec7[((IOTA - iSlow80) & 1023)]) + (fSlow81 * (((fSlow82 * fVec7[((IOTA - iSlow83) & 1023)]) + (fSlow84 * fVec7[((IOTA - iSlow85) & 1023)])) + (fSlow86 * fVec7[((IOTA - iSlow87) & 1023)]))));
			fRec14[0] = ((std::fabs(fTempFTZ7) > 1.17549435e-38f) ? fTempFTZ7 : 0.0f);
			float fTempFTZ8 = ((0.519999981f * (fRec5[0] + fRec14[0])) - (fConst22 * ((fConst41 * fRec4[2]) + (fConst42 * fRec4[1]))));
			fRec4[0] = ((std::fabs(fTempFTZ8) > 1.17549435e-38f) ? fTempFTZ8 : 0.0f);
			float fTemp11 = (fConst19 * fRec3[1]);
			float fTempFTZ9 = ((fConst22 * (((fConst24 * fRec4[0]) + (fConst43 * fRec4[1])) + (fConst24 * fRec4[2]))) - (fConst18 * ((fConst44 * fRec3[2]) + fTemp11)));
			fRec3[0] = ((std::fabs(fTempFTZ9) > 1.17549435e-38f) ? fTempFTZ9 : 0.0f);
			float fTemp12 = (fConst13 * fRec2[1]);
			float fTempFTZ10 = ((fConst18 * ((fTemp11 + (fConst46 * fRec3[0])) + (fConst47 * fRec3[2]))) - (fConst12 * ((fConst48 * fRec2[2]) + fTemp12)));
			fRec2[0] = ((std::fabs(fTempFTZ10) > 1.17549435e-38f) ? fTempFTZ10 : 0.0f);
			float fTemp13 = (fConst7 * fRec1[1]);
			float fTempFTZ11 = ((fConst12 * ((fTemp12 + (fConst50 * fRec2[0])) + (fConst51 * fRec2[2]))) - (fConst6 * ((fConst52 * fRec1[2]) + fTemp13)));
			fRec1[0] = ((std::fabs(fTempFTZ11) > 1.17549435e-38f) ? fTempFTZ11 : 0.0f);
			float fTemp14 = ((fTemp13 + (fConst54 * fRec1[0])) + (fConst55 * fRec1[2]));
			fVec8[0] = fTemp14;
			float fTempFTZ12 = (0.0f - (((fRec0[1] * fSlow4) - (fConst6 * (fTemp14 + fVec8[1]))) / fSlow88));
			fRec0[0] = ((std::fabs(fTempFTZ12) > 1.17549435e-38f) ? fTempFTZ12 : 0.0f);
			output0[i0] = FAUSTFLOAT(std::max<float>(-0.949999988f, std::min<float>(0.949999988f, (fSlow0 * fRec0[0]))));
			iRec7[1] = iRec7[0];
			fRec9[1] = fRec9[0];
			fVec1[1] = fVec1[0];
			fRec11[1] = fRec11[0];
			fVec2[1] = fVec2[0];
			iRec10[1] = iRec10[0];
			for (int j0 = 4; (j0 > 0); j0 = (j0 - 1)) {
				fRec6[j0] = fRec6[(j0 - 1)];
			}
			fVec3[1] = fVec3[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			IOTA = (IOTA + 1);
			fRec5[2] = fRec5[1];
			fRec5[1] = fRec5[0];
			fRec15[1] = fRec15[0];
			fRec14[2] = fRec14[1];
			fRec14[1] = fRec14[0];
			fRec4[2] = fRec4[1];
			fRec4[1] = fRec4[0];
			fRec3[2] = fRec3[1];
			fRec3[1] = fRec3[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
			fVec8[1] = fVec8[0];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
