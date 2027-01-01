/* ------------------------------------------------------------
copyright: "Copyright (c) 2026 Shashank Khare, MIT License"
name: "ghungroo"
Code generated with Faust 2.37.3 (https://faust.grame.fr)
Compilation options: -lang cpp -es 1 -single -ftz 1
------------------------------------------------------------ */

#ifndef  __FaustGhungrooDSP_H__
#define  __FaustGhungrooDSP_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <float.h>
#include <math.h>

static float FaustGhungrooDSP_faustpower2_f(float value) {
	return (value * value);
}

#ifndef FAUSTCLASS 
#define FAUSTCLASS FaustGhungrooDSP
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

class FaustGhungrooDSP : public dsp {
	
 private:
	
	int fSampleRate;
	float fConst0;
	float fConst4;
	FAUSTFLOAT fHslider0;
	float fConst6;
	float fConst7;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst8;
	FAUSTFLOAT fHslider3;
	float fConst9;
	float fConst11;
	float fConst13;
	float fConst15;
	float fConst16;
	FAUSTFLOAT fHslider4;
	int iRec4[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fVec1[2];
	int iRec10[2];
	int IOTA;
	float fVec2[2048];
	float fVec3[2];
	float fRec3[2];
	float fConst17;
	float fConst18;
	float fRec2[2];
	float fRec1[3];
	float fRec11[3];
	float fRec12[3];
	float fVec4[2];
	float fRec15[2];
	float fRec14[2];
	float fRec13[3];
	float fRec16[3];
	float fRec17[3];
	float fVec5[2];
	float fRec20[2];
	float fRec19[2];
	float fRec18[3];
	float fRec21[3];
	float fRec22[3];
	float fVec6[2];
	float fRec25[2];
	float fRec24[2];
	float fRec23[3];
	float fRec26[3];
	float fRec27[3];
	float fVec7[2];
	float fRec30[2];
	float fRec29[2];
	float fRec28[3];
	float fRec31[3];
	float fRec32[3];
	float fVec8[2];
	float fRec35[2];
	float fRec34[2];
	float fRec33[3];
	float fRec36[3];
	float fRec37[3];
	float fConst19;
	float fConst20;
	float fConst21;
	float fRec0[3];
	float fConst22;
	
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
		m->declare("filename", "ghungroo.dsp");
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
		m->declare("filters.lib/version", "0.3");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LGPL with exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.5");
		m->declare("name", "ghungroo");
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
		float fConst1 = std::tan((10995.5742f / fConst0));
		float fConst2 = (1.0f / fConst1);
		float fConst3 = (((fConst2 + 1.41421354f) / fConst1) + 1.0f);
		fConst4 = (10.1999998f / fConst3);
		float fConst5 = FaustGhungrooDSP_faustpower2_f(fConst1);
		fConst6 = (1.0f / fConst5);
		fConst7 = (1.0f / fConst0);
		fConst8 = (6.28318548f / fConst0);
		fConst9 = (0.439999998f * fConst0);
		float fConst10 = std::tan((12566.3711f / fConst0));
		fConst11 = (1.0f / fConst10);
		float fConst12 = (fConst11 + 1.0f);
		fConst13 = (0.0f - (1.0f / (fConst10 * fConst12)));
		float fConst14 = (1.0f / std::tan((34557.5195f / fConst0)));
		fConst15 = (1.0f / (fConst14 + 1.0f));
		fConst16 = (1.0f - fConst14);
		fConst17 = (1.0f / fConst12);
		fConst18 = (1.0f - fConst11);
		fConst19 = (1.0f / fConst3);
		fConst20 = (((fConst2 + -1.41421354f) / fConst1) + 1.0f);
		fConst21 = (2.0f * (1.0f - fConst6));
		fConst22 = (0.0f - (2.0f / fConst5));
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.80000000000000004f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fHslider2 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(500.0f);
		fHslider4 = FAUSTFLOAT(1.0f);
		fButton0 = FAUSTFLOAT(0.0f);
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
			iRec10[l3] = 0;
		}
		IOTA = 0;
		for (int l4 = 0; (l4 < 2048); l4 = (l4 + 1)) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; (l5 < 2); l5 = (l5 + 1)) {
			fVec3[l5] = 0.0f;
		}
		for (int l6 = 0; (l6 < 2); l6 = (l6 + 1)) {
			fRec3[l6] = 0.0f;
		}
		for (int l7 = 0; (l7 < 2); l7 = (l7 + 1)) {
			fRec2[l7] = 0.0f;
		}
		for (int l8 = 0; (l8 < 3); l8 = (l8 + 1)) {
			fRec1[l8] = 0.0f;
		}
		for (int l9 = 0; (l9 < 3); l9 = (l9 + 1)) {
			fRec11[l9] = 0.0f;
		}
		for (int l10 = 0; (l10 < 3); l10 = (l10 + 1)) {
			fRec12[l10] = 0.0f;
		}
		for (int l11 = 0; (l11 < 2); l11 = (l11 + 1)) {
			fVec4[l11] = 0.0f;
		}
		for (int l12 = 0; (l12 < 2); l12 = (l12 + 1)) {
			fRec15[l12] = 0.0f;
		}
		for (int l13 = 0; (l13 < 2); l13 = (l13 + 1)) {
			fRec14[l13] = 0.0f;
		}
		for (int l14 = 0; (l14 < 3); l14 = (l14 + 1)) {
			fRec13[l14] = 0.0f;
		}
		for (int l15 = 0; (l15 < 3); l15 = (l15 + 1)) {
			fRec16[l15] = 0.0f;
		}
		for (int l16 = 0; (l16 < 3); l16 = (l16 + 1)) {
			fRec17[l16] = 0.0f;
		}
		for (int l17 = 0; (l17 < 2); l17 = (l17 + 1)) {
			fVec5[l17] = 0.0f;
		}
		for (int l18 = 0; (l18 < 2); l18 = (l18 + 1)) {
			fRec20[l18] = 0.0f;
		}
		for (int l19 = 0; (l19 < 2); l19 = (l19 + 1)) {
			fRec19[l19] = 0.0f;
		}
		for (int l20 = 0; (l20 < 3); l20 = (l20 + 1)) {
			fRec18[l20] = 0.0f;
		}
		for (int l21 = 0; (l21 < 3); l21 = (l21 + 1)) {
			fRec21[l21] = 0.0f;
		}
		for (int l22 = 0; (l22 < 3); l22 = (l22 + 1)) {
			fRec22[l22] = 0.0f;
		}
		for (int l23 = 0; (l23 < 2); l23 = (l23 + 1)) {
			fVec6[l23] = 0.0f;
		}
		for (int l24 = 0; (l24 < 2); l24 = (l24 + 1)) {
			fRec25[l24] = 0.0f;
		}
		for (int l25 = 0; (l25 < 2); l25 = (l25 + 1)) {
			fRec24[l25] = 0.0f;
		}
		for (int l26 = 0; (l26 < 3); l26 = (l26 + 1)) {
			fRec23[l26] = 0.0f;
		}
		for (int l27 = 0; (l27 < 3); l27 = (l27 + 1)) {
			fRec26[l27] = 0.0f;
		}
		for (int l28 = 0; (l28 < 3); l28 = (l28 + 1)) {
			fRec27[l28] = 0.0f;
		}
		for (int l29 = 0; (l29 < 2); l29 = (l29 + 1)) {
			fVec7[l29] = 0.0f;
		}
		for (int l30 = 0; (l30 < 2); l30 = (l30 + 1)) {
			fRec30[l30] = 0.0f;
		}
		for (int l31 = 0; (l31 < 2); l31 = (l31 + 1)) {
			fRec29[l31] = 0.0f;
		}
		for (int l32 = 0; (l32 < 3); l32 = (l32 + 1)) {
			fRec28[l32] = 0.0f;
		}
		for (int l33 = 0; (l33 < 3); l33 = (l33 + 1)) {
			fRec31[l33] = 0.0f;
		}
		for (int l34 = 0; (l34 < 3); l34 = (l34 + 1)) {
			fRec32[l34] = 0.0f;
		}
		for (int l35 = 0; (l35 < 2); l35 = (l35 + 1)) {
			fVec8[l35] = 0.0f;
		}
		for (int l36 = 0; (l36 < 2); l36 = (l36 + 1)) {
			fRec35[l36] = 0.0f;
		}
		for (int l37 = 0; (l37 < 2); l37 = (l37 + 1)) {
			fRec34[l37] = 0.0f;
		}
		for (int l38 = 0; (l38 < 3); l38 = (l38 + 1)) {
			fRec33[l38] = 0.0f;
		}
		for (int l39 = 0; (l39 < 3); l39 = (l39 + 1)) {
			fRec36[l39] = 0.0f;
		}
		for (int l40 = 0; (l40 < 3); l40 = (l40 + 1)) {
			fRec37[l40] = 0.0f;
		}
		for (int l41 = 0; (l41 < 3); l41 = (l41 + 1)) {
			fRec0[l41] = 0.0f;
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
	
	virtual FaustGhungrooDSP* clone() {
		return new FaustGhungrooDSP();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("ghungroo");
		ui_interface->addHorizontalSlider("decay_scale", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.100000001f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0500000007f));
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(500.0f), FAUSTFLOAT(250.0f), FAUSTFLOAT(1200.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(0.800000012f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->addHorizontalSlider("strike", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("velocity", &fHslider4, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = (fConst4 * float(fHslider0));
		float fSlow1 = float(fHslider1);
		int iSlow2 = (float(fHslider2) >= 1.0f);
		float fSlow3 = (iSlow2 ? 0.219999999f : 0.159999996f);
		float fSlow4 = std::pow(0.00100000005f, (fConst7 / std::max<float>(0.00499999989f, ((1.21000004f * fSlow1) * fSlow3))));
		float fSlow5 = float(fHslider3);
		float fSlow6 = (2.0f * std::cos((fConst8 * std::min<float>((8.80000019f * fSlow5), fConst9))));
		float fSlow7 = (4.65661287e-10f * float(fHslider4));
		float fSlow8 = float(fButton0);
		float fSlow9 = std::max<float>(1.0f, (fConst0 * (iSlow2 ? 0.0219999999f : 0.00800000038f)));
		float fSlow10 = std::max<float>(1.0f, (fConst0 * (iSlow2 ? 0.159999996f : 0.0850000009f)));
		float fSlow11 = std::pow(0.00100000005f, (fConst7 / std::max<float>(0.00499999989f, ((0.935000002f * fSlow1) * fSlow3))));
		float fSlow12 = (2.0f * std::cos((fConst8 * std::min<float>((12.408f * fSlow5), fConst9))));
		float fSlow13 = std::pow(0.00100000005f, (fConst7 / std::max<float>(0.00499999989f, ((0.714999974f * fSlow1) * fSlow3))));
		float fSlow14 = (2.0f * std::cos((fConst8 * std::min<float>((16.9839993f * fSlow5), fConst9))));
		float fSlow15 = std::pow(0.00100000005f, (fConst7 / std::max<float>(0.00499999989f, ((1.14400005f * fSlow1) * fSlow3))));
		float fSlow16 = (2.0f * std::cos((fConst8 * std::min<float>((10.0f * fSlow5), fConst9))));
		float fSlow17 = std::pow(0.00100000005f, (fConst7 / std::max<float>(0.00499999989f, ((0.884000003f * fSlow1) * fSlow3))));
		float fSlow18 = (2.0f * std::cos((fConst8 * std::min<float>((14.1000004f * fSlow5), fConst9))));
		float fSlow19 = std::pow(0.00100000005f, (fConst7 / std::max<float>(0.00499999989f, ((0.675999999f * fSlow1) * fSlow3))));
		float fSlow20 = (2.0f * std::cos((fConst8 * std::min<float>((19.2999992f * fSlow5), fConst9))));
		float fSlow21 = std::pow(0.00100000005f, (fConst7 / std::max<float>(0.00499999989f, ((1.07799995f * fSlow1) * fSlow3))));
		float fSlow22 = (2.0f * std::cos((fConst8 * std::min<float>((11.3999996f * fSlow5), fConst9))));
		float fSlow23 = std::pow(0.00100000005f, (fConst7 / std::max<float>(0.00499999989f, ((0.833000004f * fSlow1) * fSlow3))));
		float fSlow24 = (2.0f * std::cos((fConst8 * std::min<float>((16.0739994f * fSlow5), fConst9))));
		float fSlow25 = std::pow(0.00100000005f, (fConst7 / std::max<float>(0.00499999989f, ((0.637000024f * fSlow1) * fSlow3))));
		float fSlow26 = (2.0f * std::cos((fConst8 * std::min<float>((22.0020008f * fSlow5), fConst9))));
		float fSlow27 = std::pow(0.00100000005f, (fConst7 / std::max<float>(0.00499999989f, ((1.01199996f * fSlow1) * fSlow3))));
		float fSlow28 = (2.0f * std::cos((fConst8 * std::min<float>((12.8000002f * fSlow5), fConst9))));
		float fSlow29 = std::pow(0.00100000005f, (fConst7 / std::max<float>(0.00499999989f, ((0.782000005f * fSlow1) * fSlow3))));
		float fSlow30 = (2.0f * std::cos((fConst8 * std::min<float>((18.0480003f * fSlow5), fConst9))));
		float fSlow31 = std::pow(0.00100000005f, (fConst7 / std::max<float>(0.00499999989f, ((0.59799999f * fSlow1) * fSlow3))));
		float fSlow32 = (2.0f * std::cos((fConst8 * std::min<float>((24.7040005f * fSlow5), fConst9))));
		float fSlow33 = std::pow(0.00100000005f, (fConst7 / std::max<float>(0.00499999989f, ((0.94599998f * fSlow1) * fSlow3))));
		float fSlow34 = (2.0f * std::cos((fConst8 * std::min<float>((14.3999996f * fSlow5), fConst9))));
		float fSlow35 = std::pow(0.00100000005f, (fConst7 / std::max<float>(0.00499999989f, ((0.731000006f * fSlow1) * fSlow3))));
		float fSlow36 = (2.0f * std::cos((fConst8 * std::min<float>((20.3040009f * fSlow5), fConst9))));
		float fSlow37 = std::pow(0.00100000005f, (fConst7 / std::max<float>(0.00499999989f, ((0.559000015f * fSlow1) * fSlow3))));
		float fSlow38 = (2.0f * std::cos((fConst8 * std::min<float>((27.7919998f * fSlow5), fConst9))));
		float fSlow39 = std::pow(0.00100000005f, (fConst7 / std::max<float>(0.00499999989f, ((0.879999995f * fSlow1) * fSlow3))));
		float fSlow40 = (2.0f * std::cos((fConst8 * std::min<float>((16.2000008f * fSlow5), fConst9))));
		float fSlow41 = std::pow(0.00100000005f, (fConst7 / std::max<float>(0.00499999989f, ((0.680000007f * fSlow1) * fSlow3))));
		float fSlow42 = (2.0f * std::cos((fConst8 * std::min<float>((22.8419991f * fSlow5), fConst9))));
		float fSlow43 = std::pow(0.00100000005f, (fConst7 / std::max<float>(0.00499999989f, ((0.519999981f * fSlow1) * fSlow3))));
		float fSlow44 = (2.0f * std::cos((fConst8 * std::min<float>((31.2660007f * fSlow5), fConst9))));
		for (int i0 = 0; (i0 < count); i0 = (i0 + 1)) {
			int iTemp0 = (1103515245 * (iRec4[1] + 12345));
			int iTemp1 = (1103515245 * (iTemp0 + 12345));
			int iTemp2 = (1103515245 * (iTemp1 + 12345));
			int iTemp3 = (1103515245 * (iTemp2 + 12345));
			int iTemp4 = (1103515245 * (iTemp3 + 12345));
			iRec4[0] = (1103515245 * (iTemp4 + 12345));
			int iRec5 = iTemp4;
			int iRec6 = iTemp3;
			int iRec7 = iTemp2;
			int iRec8 = iTemp1;
			int iRec9 = iTemp0;
			float fTemp5 = float(iRec4[0]);
			fVec0[0] = fSlow8;
			float fTemp6 = (fSlow8 - fVec0[1]);
			float fTemp7 = (fTemp6 * float((fTemp6 > 0.0f)));
			fVec1[0] = fTemp7;
			iRec10[0] = (((iRec10[1] + (iRec10[1] > 0)) * (fTemp7 <= fVec1[1])) + (fTemp7 > fVec1[1]));
			float fTemp8 = float(iRec10[0]);
			float fTemp9 = std::max<float>(0.0f, std::min<float>((fTemp8 / fSlow9), (((fSlow9 - fTemp8) / fSlow10) + 1.0f)));
			fVec2[(IOTA & 2047)] = fTemp9;
			float fTemp10 = (0.349999994f * fTemp9);
			float fTemp11 = (fSlow7 * (((fTemp5 * fTemp9) * std::max<float>(0.0f, ((std::fabs((4.65661287e-10f * fTemp5)) + fTemp10) + -0.959999979f))) / std::max<float>(0.0399999991f, (fTemp10 + 0.0399999991f))));
			fVec3[0] = fTemp11;
			float fTempFTZ0 = (0.0f - (fConst15 * ((fConst16 * fRec3[1]) - (fTemp11 + fVec3[1]))));
			fRec3[0] = ((std::fabs(fTempFTZ0) > 1.17549435e-38f) ? fTempFTZ0 : 0.0f);
			float fTempFTZ1 = ((fConst13 * fRec3[1]) - (fConst17 * ((fConst18 * fRec2[1]) - (fConst11 * fRec3[0]))));
			fRec2[0] = ((std::fabs(fTempFTZ1) > 1.17549435e-38f) ? fTempFTZ1 : 0.0f);
			float fTemp12 = (0.00200000009f * fRec2[0]);
			float fTempFTZ2 = ((fSlow4 * ((fSlow6 * fRec1[1]) - (fSlow4 * fRec1[2]))) + fTemp12);
			fRec1[0] = ((std::fabs(fTempFTZ2) > 1.17549435e-38f) ? fTempFTZ2 : 0.0f);
			float fTempFTZ3 = (fTemp12 + (fSlow11 * ((fSlow12 * fRec11[1]) - (fSlow11 * fRec11[2]))));
			fRec11[0] = ((std::fabs(fTempFTZ3) > 1.17549435e-38f) ? fTempFTZ3 : 0.0f);
			float fTempFTZ4 = (fTemp12 + (fSlow13 * ((fSlow14 * fRec12[1]) - (fSlow13 * fRec12[2]))));
			fRec12[0] = ((std::fabs(fTempFTZ4) > 1.17549435e-38f) ? fTempFTZ4 : 0.0f);
			float fTemp13 = float(iRec5);
			float fTemp14 = fVec2[((IOTA - 160) & 2047)];
			float fTemp15 = (0.349999994f * fTemp14);
			float fTemp16 = (fSlow7 * (((fTemp13 * fTemp14) * std::max<float>(0.0f, ((std::fabs((4.65661287e-10f * fTemp13)) + fTemp15) + -0.959999979f))) / std::max<float>(0.0399999991f, (fTemp15 + 0.0399999991f))));
			fVec4[0] = fTemp16;
			float fTempFTZ5 = (0.0f - (fConst15 * ((fConst16 * fRec15[1]) - (fTemp16 + fVec4[1]))));
			fRec15[0] = ((std::fabs(fTempFTZ5) > 1.17549435e-38f) ? fTempFTZ5 : 0.0f);
			float fTempFTZ6 = ((fConst13 * fRec15[1]) - (fConst17 * ((fConst18 * fRec14[1]) - (fConst11 * fRec15[0]))));
			fRec14[0] = ((std::fabs(fTempFTZ6) > 1.17549435e-38f) ? fTempFTZ6 : 0.0f);
			float fTemp17 = (0.00200000009f * fRec14[0]);
			float fTempFTZ7 = ((fSlow15 * ((fSlow16 * fRec13[1]) - (fSlow15 * fRec13[2]))) + fTemp17);
			fRec13[0] = ((std::fabs(fTempFTZ7) > 1.17549435e-38f) ? fTempFTZ7 : 0.0f);
			float fTempFTZ8 = (fTemp17 + (fSlow17 * ((fSlow18 * fRec16[1]) - (fSlow17 * fRec16[2]))));
			fRec16[0] = ((std::fabs(fTempFTZ8) > 1.17549435e-38f) ? fTempFTZ8 : 0.0f);
			float fTempFTZ9 = (fTemp17 + (fSlow19 * ((fSlow20 * fRec17[1]) - (fSlow19 * fRec17[2]))));
			fRec17[0] = ((std::fabs(fTempFTZ9) > 1.17549435e-38f) ? fTempFTZ9 : 0.0f);
			float fTemp18 = float(iRec6);
			float fTemp19 = fVec2[((IOTA - 370) & 2047)];
			float fTemp20 = (0.349999994f * fTemp19);
			float fTemp21 = (fSlow7 * (((fTemp18 * fTemp19) * std::max<float>(0.0f, ((std::fabs((4.65661287e-10f * fTemp18)) + fTemp20) + -0.959999979f))) / std::max<float>(0.0399999991f, (fTemp20 + 0.0399999991f))));
			fVec5[0] = fTemp21;
			float fTempFTZ10 = (0.0f - (fConst15 * ((fConst16 * fRec20[1]) - (fTemp21 + fVec5[1]))));
			fRec20[0] = ((std::fabs(fTempFTZ10) > 1.17549435e-38f) ? fTempFTZ10 : 0.0f);
			float fTempFTZ11 = ((fConst13 * fRec20[1]) - (fConst17 * ((fConst18 * fRec19[1]) - (fConst11 * fRec20[0]))));
			fRec19[0] = ((std::fabs(fTempFTZ11) > 1.17549435e-38f) ? fTempFTZ11 : 0.0f);
			float fTemp22 = (0.00200000009f * fRec19[0]);
			float fTempFTZ12 = ((fSlow21 * ((fSlow22 * fRec18[1]) - (fSlow21 * fRec18[2]))) + fTemp22);
			fRec18[0] = ((std::fabs(fTempFTZ12) > 1.17549435e-38f) ? fTempFTZ12 : 0.0f);
			float fTempFTZ13 = (fTemp22 + (fSlow23 * ((fSlow24 * fRec21[1]) - (fSlow23 * fRec21[2]))));
			fRec21[0] = ((std::fabs(fTempFTZ13) > 1.17549435e-38f) ? fTempFTZ13 : 0.0f);
			float fTempFTZ14 = (fTemp22 + (fSlow25 * ((fSlow26 * fRec22[1]) - (fSlow25 * fRec22[2]))));
			fRec22[0] = ((std::fabs(fTempFTZ14) > 1.17549435e-38f) ? fTempFTZ14 : 0.0f);
			float fTemp23 = float(iRec7);
			float fTemp24 = fVec2[((IOTA - 610) & 2047)];
			float fTemp25 = (0.349999994f * fTemp24);
			float fTemp26 = (fSlow7 * (((fTemp23 * fTemp24) * std::max<float>(0.0f, ((std::fabs((4.65661287e-10f * fTemp23)) + fTemp25) + -0.959999979f))) / std::max<float>(0.0399999991f, (fTemp25 + 0.0399999991f))));
			fVec6[0] = fTemp26;
			float fTempFTZ15 = (0.0f - (fConst15 * ((fConst16 * fRec25[1]) - (fTemp26 + fVec6[1]))));
			fRec25[0] = ((std::fabs(fTempFTZ15) > 1.17549435e-38f) ? fTempFTZ15 : 0.0f);
			float fTempFTZ16 = ((fConst13 * fRec25[1]) - (fConst17 * ((fConst18 * fRec24[1]) - (fConst11 * fRec25[0]))));
			fRec24[0] = ((std::fabs(fTempFTZ16) > 1.17549435e-38f) ? fTempFTZ16 : 0.0f);
			float fTemp27 = (0.00200000009f * fRec24[0]);
			float fTempFTZ17 = ((fSlow27 * ((fSlow28 * fRec23[1]) - (fSlow27 * fRec23[2]))) + fTemp27);
			fRec23[0] = ((std::fabs(fTempFTZ17) > 1.17549435e-38f) ? fTempFTZ17 : 0.0f);
			float fTempFTZ18 = (fTemp27 + (fSlow29 * ((fSlow30 * fRec26[1]) - (fSlow29 * fRec26[2]))));
			fRec26[0] = ((std::fabs(fTempFTZ18) > 1.17549435e-38f) ? fTempFTZ18 : 0.0f);
			float fTempFTZ19 = (fTemp27 + (fSlow31 * ((fSlow32 * fRec27[1]) - (fSlow31 * fRec27[2]))));
			fRec27[0] = ((std::fabs(fTempFTZ19) > 1.17549435e-38f) ? fTempFTZ19 : 0.0f);
			float fTemp28 = float(iRec8);
			float fTemp29 = fVec2[((IOTA - 890) & 2047)];
			float fTemp30 = (0.349999994f * fTemp29);
			float fTemp31 = (fSlow7 * (((fTemp28 * fTemp29) * std::max<float>(0.0f, ((std::fabs((4.65661287e-10f * fTemp28)) + fTemp30) + -0.959999979f))) / std::max<float>(0.0399999991f, (fTemp30 + 0.0399999991f))));
			fVec7[0] = fTemp31;
			float fTempFTZ20 = (0.0f - (fConst15 * ((fConst16 * fRec30[1]) - (fTemp31 + fVec7[1]))));
			fRec30[0] = ((std::fabs(fTempFTZ20) > 1.17549435e-38f) ? fTempFTZ20 : 0.0f);
			float fTempFTZ21 = ((fConst13 * fRec30[1]) - (fConst17 * ((fConst18 * fRec29[1]) - (fConst11 * fRec30[0]))));
			fRec29[0] = ((std::fabs(fTempFTZ21) > 1.17549435e-38f) ? fTempFTZ21 : 0.0f);
			float fTemp32 = (0.00200000009f * fRec29[0]);
			float fTempFTZ22 = ((fSlow33 * ((fSlow34 * fRec28[1]) - (fSlow33 * fRec28[2]))) + fTemp32);
			fRec28[0] = ((std::fabs(fTempFTZ22) > 1.17549435e-38f) ? fTempFTZ22 : 0.0f);
			float fTempFTZ23 = (fTemp32 + (fSlow35 * ((fSlow36 * fRec31[1]) - (fSlow35 * fRec31[2]))));
			fRec31[0] = ((std::fabs(fTempFTZ23) > 1.17549435e-38f) ? fTempFTZ23 : 0.0f);
			float fTempFTZ24 = (fTemp32 + (fSlow37 * ((fSlow38 * fRec32[1]) - (fSlow37 * fRec32[2]))));
			fRec32[0] = ((std::fabs(fTempFTZ24) > 1.17549435e-38f) ? fTempFTZ24 : 0.0f);
			float fTemp33 = float(iRec9);
			float fTemp34 = fVec2[((IOTA - 1220) & 2047)];
			float fTemp35 = (0.349999994f * fTemp34);
			float fTemp36 = (fSlow7 * (((fTemp33 * fTemp34) * std::max<float>(0.0f, ((std::fabs((4.65661287e-10f * fTemp33)) + fTemp35) + -0.959999979f))) / std::max<float>(0.0399999991f, (fTemp35 + 0.0399999991f))));
			fVec8[0] = fTemp36;
			float fTempFTZ25 = (0.0f - (fConst15 * ((fConst16 * fRec35[1]) - (fTemp36 + fVec8[1]))));
			fRec35[0] = ((std::fabs(fTempFTZ25) > 1.17549435e-38f) ? fTempFTZ25 : 0.0f);
			float fTempFTZ26 = ((fConst13 * fRec35[1]) - (fConst17 * ((fConst18 * fRec34[1]) - (fConst11 * fRec35[0]))));
			fRec34[0] = ((std::fabs(fTempFTZ26) > 1.17549435e-38f) ? fTempFTZ26 : 0.0f);
			float fTemp37 = (0.00200000009f * fRec34[0]);
			float fTempFTZ27 = ((fSlow39 * ((fSlow40 * fRec33[1]) - (fSlow39 * fRec33[2]))) + fTemp37);
			fRec33[0] = ((std::fabs(fTempFTZ27) > 1.17549435e-38f) ? fTempFTZ27 : 0.0f);
			float fTempFTZ28 = (fTemp37 + (fSlow41 * ((fSlow42 * fRec36[1]) - (fSlow41 * fRec36[2]))));
			fRec36[0] = ((std::fabs(fTempFTZ28) > 1.17549435e-38f) ? fTempFTZ28 : 0.0f);
			float fTempFTZ29 = (fTemp37 + (fSlow43 * ((fSlow44 * fRec37[1]) - (fSlow43 * fRec37[2]))));
			fRec37[0] = ((std::fabs(fTempFTZ29) > 1.17549435e-38f) ? fTempFTZ29 : 0.0f);
			float fTempFTZ30 = ((3.5999999f * (((((((fRec1[0] + (0.699999988f * fRec11[0])) + (0.449999988f * fRec12[0])) + (0.939999998f * ((fRec13[0] + (0.699999988f * fRec16[0])) + (0.449999988f * fRec17[0])))) + (0.899999976f * ((fRec18[0] + (0.699999988f * fRec21[0])) + (0.449999988f * fRec22[0])))) + (0.850000024f * ((fRec23[0] + (0.699999988f * fRec26[0])) + (0.449999988f * fRec27[0])))) + (0.800000012f * ((fRec28[0] + (0.699999988f * fRec31[0])) + (0.449999988f * fRec32[0])))) + (0.74000001f * ((fRec33[0] + (0.699999988f * fRec36[0])) + (0.449999988f * fRec37[0]))))) - (fConst19 * ((fConst20 * fRec0[2]) + (fConst21 * fRec0[1]))));
			fRec0[0] = ((std::fabs(fTempFTZ30) > 1.17549435e-38f) ? fTempFTZ30 : 0.0f);
			output0[i0] = FAUSTFLOAT(std::max<float>(-0.850000024f, std::min<float>(0.850000024f, (fSlow0 * (((fConst6 * fRec0[0]) + (fConst22 * fRec0[1])) + (fConst6 * fRec0[2]))))));
			iRec4[1] = iRec4[0];
			fVec0[1] = fVec0[0];
			fVec1[1] = fVec1[0];
			iRec10[1] = iRec10[0];
			IOTA = (IOTA + 1);
			fVec3[1] = fVec3[0];
			fRec3[1] = fRec3[0];
			fRec2[1] = fRec2[0];
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
			fRec11[2] = fRec11[1];
			fRec11[1] = fRec11[0];
			fRec12[2] = fRec12[1];
			fRec12[1] = fRec12[0];
			fVec4[1] = fVec4[0];
			fRec15[1] = fRec15[0];
			fRec14[1] = fRec14[0];
			fRec13[2] = fRec13[1];
			fRec13[1] = fRec13[0];
			fRec16[2] = fRec16[1];
			fRec16[1] = fRec16[0];
			fRec17[2] = fRec17[1];
			fRec17[1] = fRec17[0];
			fVec5[1] = fVec5[0];
			fRec20[1] = fRec20[0];
			fRec19[1] = fRec19[0];
			fRec18[2] = fRec18[1];
			fRec18[1] = fRec18[0];
			fRec21[2] = fRec21[1];
			fRec21[1] = fRec21[0];
			fRec22[2] = fRec22[1];
			fRec22[1] = fRec22[0];
			fVec6[1] = fVec6[0];
			fRec25[1] = fRec25[0];
			fRec24[1] = fRec24[0];
			fRec23[2] = fRec23[1];
			fRec23[1] = fRec23[0];
			fRec26[2] = fRec26[1];
			fRec26[1] = fRec26[0];
			fRec27[2] = fRec27[1];
			fRec27[1] = fRec27[0];
			fVec7[1] = fVec7[0];
			fRec30[1] = fRec30[0];
			fRec29[1] = fRec29[0];
			fRec28[2] = fRec28[1];
			fRec28[1] = fRec28[0];
			fRec31[2] = fRec31[1];
			fRec31[1] = fRec31[0];
			fRec32[2] = fRec32[1];
			fRec32[1] = fRec32[0];
			fVec8[1] = fVec8[0];
			fRec35[1] = fRec35[0];
			fRec34[1] = fRec34[0];
			fRec33[2] = fRec33[1];
			fRec33[1] = fRec33[0];
			fRec36[2] = fRec36[1];
			fRec36[1] = fRec36[0];
			fRec37[2] = fRec37[1];
			fRec37[1] = fRec37[0];
			fRec0[2] = fRec0[1];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
