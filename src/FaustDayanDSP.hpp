/* ------------------------------------------------------------
copyright: "Copyright (c) 2026 Shashank Khare, MIT License"
name: "dayan"
Code generated with Faust 2.37.3 (https://faust.grame.fr)
Compilation options: -lang cpp -es 1 -single -ftz 1
------------------------------------------------------------ */

#ifndef  __FaustDayanDSP_H__
#define  __FaustDayanDSP_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

/* link with : "" */
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <float.h>
#include <math.h>

static float FaustDayanDSP_faustpower2_f(float value) {
	return (value * value);
}

#ifndef FAUSTCLASS 
#define FAUSTCLASS FaustDayanDSP
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

class FaustDayanDSP : public dsp {
	
 private:
	
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst3;
	float fConst5;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst6;
	float fConst7;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fRec1[3];
	float fConst8;
	float fRec2[3];
	float fConst9;
	float fRec3[3];
	float fConst10;
	float fRec4[3];
	float fConst11;
	float fRec5[3];
	float fRec6[3];
	float fConst12;
	float fRec7[3];
	float fConst13;
	float fRec8[3];
	float fConst14;
	float fRec9[3];
	float fConst15;
	float fRec10[3];
	float fConst16;
	float fConst17;
	float fRec0[3];
	float fConst18;
	
 public:
	
	void metadata(Meta* m) { 
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "0.2");
		m->declare("compile_options", "-lang cpp -es 1 -single -ftz 1");
		m->declare("copyright", "Copyright (c) 2026 Shashank Khare, MIT License");
		m->declare("filename", "dayan.dsp");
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
		m->declare("name", "dayan");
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
		float fConst1 = std::tan((78.5398178f / fConst0));
		float fConst2 = (1.0f / fConst1);
		fConst3 = (1.0f / (((fConst2 + 1.41421354f) / fConst1) + 1.0f));
		float fConst4 = FaustDayanDSP_faustpower2_f(fConst1);
		fConst5 = (1.0f / fConst4);
		fConst6 = (1.0f / fConst0);
		fConst7 = (6.28318548f / fConst0);
		fConst8 = (12.566371f / fConst0);
		fConst9 = (18.849556f / fConst0);
		fConst10 = (25.1327419f / fConst0);
		fConst11 = (31.415926f / fConst0);
		fConst12 = (10.0091143f / fConst0);
		fConst13 = (13.4146004f / fConst0);
		fConst14 = (14.4199104f / fConst0);
		fConst15 = (16.6692905f / fConst0);
		fConst16 = (((fConst2 + -1.41421354f) / fConst1) + 1.0f);
		fConst17 = (2.0f * (1.0f - fConst5));
		fConst18 = (0.0f - (2.0f / fConst4));
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.80000000000000004f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fHslider2 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(293.66000000000003f);
		fButton0 = FAUSTFLOAT(0.0f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; (l0 < 2); l0 = (l0 + 1)) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; (l1 < 3); l1 = (l1 + 1)) {
			fRec1[l1] = 0.0f;
		}
		for (int l2 = 0; (l2 < 3); l2 = (l2 + 1)) {
			fRec2[l2] = 0.0f;
		}
		for (int l3 = 0; (l3 < 3); l3 = (l3 + 1)) {
			fRec3[l3] = 0.0f;
		}
		for (int l4 = 0; (l4 < 3); l4 = (l4 + 1)) {
			fRec4[l4] = 0.0f;
		}
		for (int l5 = 0; (l5 < 3); l5 = (l5 + 1)) {
			fRec5[l5] = 0.0f;
		}
		for (int l6 = 0; (l6 < 3); l6 = (l6 + 1)) {
			fRec6[l6] = 0.0f;
		}
		for (int l7 = 0; (l7 < 3); l7 = (l7 + 1)) {
			fRec7[l7] = 0.0f;
		}
		for (int l8 = 0; (l8 < 3); l8 = (l8 + 1)) {
			fRec8[l8] = 0.0f;
		}
		for (int l9 = 0; (l9 < 3); l9 = (l9 + 1)) {
			fRec9[l9] = 0.0f;
		}
		for (int l10 = 0; (l10 < 3); l10 = (l10 + 1)) {
			fRec10[l10] = 0.0f;
		}
		for (int l11 = 0; (l11 < 3); l11 = (l11 + 1)) {
			fRec0[l11] = 0.0f;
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
	
	virtual FaustDayanDSP* clone() {
		return new FaustDayanDSP();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("dayan");
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(293.660004f), FAUSTFLOAT(100.0f), FAUSTFLOAT(300.0f), FAUSTFLOAT(0.100000001f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(0.800000012f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->addHorizontalSlider("strike", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("velocity", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = (2.79999995f * float(fHslider0));
		float fSlow1 = float(fHslider1);
		float fSlow2 = (4.0f * ((0.200000003f * fSlow1) + 1.0f));
		float fSlow3 = float(fHslider2);
		int iSlow4 = (fSlow3 >= 3.0f);
		int iSlow5 = (fSlow3 >= 2.0f);
		int iSlow6 = (fSlow3 >= 1.0f);
		float fThen1 = (iSlow6 ? 2.0f : 1.0f);
		int iSlow7 = (fSlow3 >= 4.0f);
		float fThen3 = (iSlow5 ? 1.20000005f : fThen1);
		float fElse3 = (iSlow7 ? 1.5f : 1.29999995f);
		float fSlow8 = (iSlow4 ? fElse3 : fThen3);
		float fThen5 = (iSlow6 ? 0.5f : 0.949999988f);
		float fThen7 = (iSlow5 ? 0.200000003f : fThen5);
		float fElse7 = (iSlow7 ? 0.699999988f : 0.300000012f);
		float fSlow9 = (iSlow4 ? fElse7 : fThen7);
		float fSlow10 = (1.0f - (0.119999997f * fSlow1));
		float fThen9 = (iSlow6 ? 0.00999999978f : 0.5f);
		float fThen11 = (iSlow5 ? 0.0299999993f : fThen9);
		float fElse11 = (iSlow7 ? 0.100000001f : 0.300000012f);
		float fSlow11 = (iSlow4 ? fElse11 : fThen11);
		float fSlow12 = std::pow(0.00100000005f, (fConst6 / std::max<float>(0.00100000005f, (3.5f * fSlow11))));
		float fSlow13 = float(fHslider3);
		float fSlow14 = (2.0f * std::cos((fConst7 * fSlow13)));
		float fSlow15 = (0.00200000009f * fSlow1);
		float fSlow16 = float(fButton0);
		float fThen13 = (iSlow6 ? 0.300000012f : 1.5f);
		float fThen15 = (iSlow5 ? 0.100000001f : fThen13);
		float fElse15 = (iSlow7 ? 0.0500000007f : 0.150000006f);
		float fSlow17 = (iSlow4 ? fElse15 : fThen15);
		float fSlow18 = ((0.0599999987f * fSlow1) + 1.0f);
		float fSlow19 = std::pow(0.00100000005f, (fConst6 / std::max<float>(0.00100000005f, (2.79999995f * fSlow11))));
		float fSlow20 = (2.0f * std::cos((fConst8 * fSlow13)));
		float fThen17 = (iSlow6 ? 0.150000006f : 0.800000012f);
		float fThen19 = (iSlow5 ? 0.0500000007f : fThen17);
		float fElse19 = (iSlow7 ? 0.300000012f : 1.0f);
		float fSlow21 = (iSlow4 ? fElse19 : fThen19);
		float fSlow22 = ((0.239999995f * fSlow1) + 1.0f);
		float fSlow23 = std::pow(0.00100000005f, (fConst6 / std::max<float>(0.00100000005f, (2.0f * fSlow11))));
		float fSlow24 = (2.0f * std::cos((fConst9 * fSlow13)));
		float fThen21 = (iSlow6 ? 0.0500000007f : 0.400000006f);
		float fThen23 = (iSlow5 ? 0.0199999996f : fThen21);
		float fElse23 = (iSlow7 ? 1.0f : 0.5f);
		float fSlow25 = (iSlow4 ? fElse23 : fThen23);
		float fSlow26 = ((0.419999987f * fSlow1) + 1.0f);
		float fSlow27 = std::pow(0.00100000005f, (fConst6 / std::max<float>(0.00100000005f, (1.39999998f * fSlow11))));
		float fSlow28 = (2.0f * std::cos((fConst10 * fSlow13)));
		float fThen25 = (iSlow6 ? 0.0199999996f : 0.25f);
		float fThen27 = (iSlow5 ? 0.00999999978f : fThen25);
		float fElse27 = (iSlow7 ? 0.600000024f : 0.200000003f);
		float fSlow29 = (iSlow4 ? fElse27 : fThen27);
		float fSlow30 = ((0.600000024f * fSlow1) + 1.0f);
		float fSlow31 = std::pow(0.00100000005f, (fConst6 / std::max<float>(0.00100000005f, (0.899999976f * fSlow11))));
		float fSlow32 = (2.0f * std::cos((fConst11 * fSlow13)));
		float fThen29 = (iSlow6 ? 0.00999999978f : 0.150000006f);
		float fThen31 = (iSlow5 ? 0.00999999978f : fThen29);
		float fElse31 = (iSlow7 ? 0.300000012f : 0.100000001f);
		float fSlow33 = (iSlow4 ? fElse31 : fThen31);
		float fSlow34 = (1.0f - fSlow9);
		float fSlow35 = std::pow(0.00100000005f, (fConst6 / std::max<float>(0.00100000005f, (2.5f * fSlow11))));
		float fThen33 = (iSlow6 ? 0.300000012f : 0.200000003f);
		float fThen35 = (iSlow5 ? 0.100000001f : fThen33);
		float fElse35 = (iSlow7 ? 0.0500000007f : 0.200000003f);
		float fSlow36 = (iSlow4 ? fElse35 : fThen35);
		float fSlow37 = (2.0f * std::cos((fConst12 * fSlow13)));
		float fThen37 = (iSlow6 ? 0.150000006f : 0.100000001f);
		float fThen39 = (iSlow5 ? 0.200000003f : fThen37);
		float fElse39 = (iSlow7 ? 0.300000012f : 0.699999988f);
		float fSlow38 = (iSlow4 ? fElse39 : fThen39);
		float fSlow39 = std::pow(0.00100000005f, (fConst6 / std::max<float>(0.00100000005f, (1.5f * fSlow11))));
		float fSlow40 = (2.0f * std::cos((fConst13 * fSlow13)));
		float fThen41 = (iSlow5 ? 0.400000006f : 0.0500000007f);
		float fSlow41 = (iSlow4 ? 1.0f : fThen41);
		float fSlow42 = std::pow(0.00100000005f, (fConst6 / std::max<float>(0.00100000005f, fSlow11)));
		float fSlow43 = (2.0f * std::cos((fConst14 * fSlow13)));
		float fThen44 = (iSlow5 ? 0.600000024f : 0.0199999996f);
		float fElse44 = (iSlow7 ? 0.600000024f : 0.5f);
		float fSlow44 = (iSlow4 ? fElse44 : fThen44);
		float fSlow45 = std::pow(0.00100000005f, (fConst6 / std::max<float>(0.00100000005f, (0.600000024f * fSlow11))));
		float fSlow46 = (2.0f * std::cos((fConst15 * fSlow13)));
		float fThen47 = (iSlow5 ? 0.800000012f : 0.00999999978f);
		float fElse47 = (iSlow7 ? 0.300000012f : 0.200000003f);
		float fSlow47 = (iSlow4 ? fElse47 : fThen47);
		for (int i0 = 0; (i0 < count); i0 = (i0 + 1)) {
			fVec0[0] = fSlow16;
			float fTemp0 = (fSlow16 - fVec0[1]);
			float fTemp1 = (fSlow15 * (fTemp0 * float((fTemp0 > 0.0f))));
			float fTempFTZ0 = ((fSlow12 * ((fSlow14 * fRec1[1]) - (fSlow12 * fRec1[2]))) + fTemp1);
			fRec1[0] = ((std::fabs(fTempFTZ0) > 1.17549435e-38f) ? fTempFTZ0 : 0.0f);
			float fTempFTZ1 = (fTemp1 + (fSlow19 * ((fSlow20 * fRec2[1]) - (fSlow19 * fRec2[2]))));
			fRec2[0] = ((std::fabs(fTempFTZ1) > 1.17549435e-38f) ? fTempFTZ1 : 0.0f);
			float fTempFTZ2 = (fTemp1 + (fSlow23 * ((fSlow24 * fRec3[1]) - (fSlow23 * fRec3[2]))));
			fRec3[0] = ((std::fabs(fTempFTZ2) > 1.17549435e-38f) ? fTempFTZ2 : 0.0f);
			float fTempFTZ3 = (fTemp1 + (fSlow27 * ((fSlow28 * fRec4[1]) - (fSlow27 * fRec4[2]))));
			fRec4[0] = ((std::fabs(fTempFTZ3) > 1.17549435e-38f) ? fTempFTZ3 : 0.0f);
			float fTempFTZ4 = (fTemp1 + (fSlow31 * ((fSlow32 * fRec5[1]) - (fSlow31 * fRec5[2]))));
			fRec5[0] = ((std::fabs(fTempFTZ4) > 1.17549435e-38f) ? fTempFTZ4 : 0.0f);
			float fTempFTZ5 = (fTemp1 + (fSlow35 * ((fSlow14 * fRec6[1]) - (fSlow35 * fRec6[2]))));
			fRec6[0] = ((std::fabs(fTempFTZ5) > 1.17549435e-38f) ? fTempFTZ5 : 0.0f);
			float fTempFTZ6 = (fTemp1 + (fSlow23 * ((fSlow37 * fRec7[1]) - (fSlow23 * fRec7[2]))));
			fRec7[0] = ((std::fabs(fTempFTZ6) > 1.17549435e-38f) ? fTempFTZ6 : 0.0f);
			float fTempFTZ7 = (fTemp1 + (fSlow39 * ((fSlow40 * fRec8[1]) - (fSlow39 * fRec8[2]))));
			fRec8[0] = ((std::fabs(fTempFTZ7) > 1.17549435e-38f) ? fTempFTZ7 : 0.0f);
			float fTempFTZ8 = (fTemp1 + (fSlow42 * ((fSlow43 * fRec9[1]) - (fSlow42 * fRec9[2]))));
			fRec9[0] = ((std::fabs(fTempFTZ8) > 1.17549435e-38f) ? fTempFTZ8 : 0.0f);
			float fTempFTZ9 = (fTemp1 + (fSlow45 * ((fSlow46 * fRec10[1]) - (fSlow45 * fRec10[2]))));
			fRec10[0] = ((std::fabs(fTempFTZ9) > 1.17549435e-38f) ? fTempFTZ9 : 0.0f);
			float fTempFTZ10 = ((fSlow2 * (fSlow8 * ((fSlow9 * (((((fSlow10 * (fRec1[0] * fSlow17)) + (fSlow18 * (fRec2[0] * fSlow21))) + (fSlow22 * (fRec3[0] * fSlow25))) + (fSlow26 * (fRec4[0] * fSlow29))) + (fSlow30 * (fRec5[0] * fSlow33)))) + (fSlow34 * (((((fSlow10 * (fRec6[0] * fSlow36)) + (fSlow18 * (fRec7[0] * fSlow38))) + (fSlow22 * (fRec8[0] * fSlow41))) + (fSlow26 * (fRec9[0] * fSlow44))) + (fSlow30 * (fRec10[0] * fSlow47))))))) - (fConst3 * ((fConst16 * fRec0[2]) + (fConst17 * fRec0[1]))));
			fRec0[0] = ((std::fabs(fTempFTZ10) > 1.17549435e-38f) ? fTempFTZ10 : 0.0f);
			output0[i0] = FAUSTFLOAT(std::max<float>(-0.99000001f, std::min<float>(0.99000001f, (fSlow0 * float(tanhf(float((fConst3 * (((fConst5 * fRec0[0]) + (fConst18 * fRec0[1])) + (fConst5 * fRec0[2]))))))))));
			fVec0[1] = fVec0[0];
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec3[2] = fRec3[1];
			fRec3[1] = fRec3[0];
			fRec4[2] = fRec4[1];
			fRec4[1] = fRec4[0];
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
			fRec0[2] = fRec0[1];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
