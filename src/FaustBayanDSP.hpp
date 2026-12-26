/* ------------------------------------------------------------
copyright: "Copyright (c) 2026 Shashank Khare, MIT License"
name: "bayan"
Code generated with Faust 2.37.3 (https://faust.grame.fr)
Compilation options: -lang cpp -es 1 -single -ftz 1
------------------------------------------------------------ */

#ifndef  __FaustBayanDSP_H__
#define  __FaustBayanDSP_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

/* link with : "" */
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <float.h>
#include <math.h>

static float FaustBayanDSP_faustpower2_f(float value) {
	return (value * value);
}

#ifndef FAUSTCLASS 
#define FAUSTCLASS FaustBayanDSP
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

class FaustBayanDSP : public dsp {
	
 private:
	
	int fSampleRate;
	float fConst0;
	float fConst4;
	FAUSTFLOAT fHslider0;
	float fConst7;
	float fConst9;
	FAUSTFLOAT fHslider1;
	float fConst10;
	FAUSTFLOAT fHslider2;
	float fRec3[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fConst14;
	float fConst17;
	float fConst19;
	int iRec6[2];
	int iRec7[2];
	float fConst20;
	float fConst21;
	float fRec5[3];
	float fConst22;
	float fConst23;
	float fConst24;
	float fConst25;
	float fRec4[3];
	float fConst29;
	float fConst30;
	float fConst31;
	float fConst32;
	float fRec8[3];
	int IOTA;
	float fVec1[8192];
	float fConst33;
	FAUSTFLOAT fHslider3;
	float fConst34;
	float fRec9[2];
	FAUSTFLOAT fHslider4;
	float fConst35;
	float fConst36;
	float fConst37;
	float fRec2[3];
	float fRec11[2];
	float fVec2[8192];
	FAUSTFLOAT fHslider5;
	float fRec10[3];
	float fConst38;
	float fConst39;
	float fRec12[3];
	float fConst40;
	float fRec13[3];
	float fConst41;
	float fRec14[3];
	float fConst42;
	float fRec15[3];
	float fConst46;
	float fConst47;
	FAUSTFLOAT fHslider6;
	FAUSTFLOAT fHslider7;
	float fRec17[3];
	float fConst48;
	float fConst49;
	float fConst50;
	float fRec16[3];
	float fConst51;
	float fConst52;
	float fRec1[3];
	float fConst53;
	float fConst54;
	float fConst55;
	float fConst56;
	float fRec0[3];
	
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
		m->declare("filename", "bayan.dsp");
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
		m->declare("filters.lib/version", "0.3");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LGPL with exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.5");
		m->declare("name", "bayan");
		m->declare("noises.lib/name", "Faust Noise Generator Library");
		m->declare("noises.lib/version", "0.1");
		m->declare("physics.lib/author", "Shashank Khare");
		m->declare("physics.lib/copyright", "Copyright (c) 2026 Shashank Khare, MIT License");
		m->declare("physics.lib/description", "Reusable acoustic physics formulas for modal and waveguide synthesis.");
		m->declare("physics.lib/name", "Acoustic Physics Library");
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
		fConst0 = std::min<float>(192000.0f, std::max<float>(1.0f, float(fSampleRate)));
		float fConst1 = std::tan((2984.51294f / fConst0));
		float fConst2 = (1.0f / fConst1);
		float fConst3 = (((fConst2 + 1.41421354f) / fConst1) + 1.0f);
		fConst4 = (1.54999995f / fConst3);
		float fConst5 = std::tan((78.5398178f / fConst0));
		float fConst6 = (1.0f / fConst5);
		fConst7 = (1.0f / (((fConst6 + 1.41421354f) / fConst5) + 1.0f));
		float fConst8 = FaustBayanDSP_faustpower2_f(fConst5);
		fConst9 = (1.0f / fConst8);
		fConst10 = (3.14159274f / fConst0);
		float fConst11 = std::tan((8168.14111f / fConst0));
		float fConst12 = (1.0f / fConst11);
		float fConst13 = (((fConst12 + 1.41421354f) / fConst11) + 1.0f);
		fConst14 = (0.5f / fConst13);
		float fConst15 = std::tan((691.150391f / fConst0));
		float fConst16 = (1.0f / fConst15);
		fConst17 = (1.0f / (((fConst16 + 1.41421354f) / fConst15) + 1.0f));
		float fConst18 = FaustBayanDSP_faustpower2_f(fConst15);
		fConst19 = (1.0f / fConst18);
		fConst20 = (((fConst16 + -1.41421354f) / fConst15) + 1.0f);
		fConst21 = (2.0f * (1.0f - fConst19));
		fConst22 = (0.0f - (2.0f / fConst18));
		fConst23 = (1.0f / fConst13);
		fConst24 = (((fConst12 + -1.41421354f) / fConst11) + 1.0f);
		fConst25 = (2.0f * (1.0f - (1.0f / FaustBayanDSP_faustpower2_f(fConst11))));
		float fConst26 = std::tan((1256.63708f / fConst0));
		float fConst27 = (1.0f / fConst26);
		float fConst28 = (((fConst27 + 1.41421354f) / fConst26) + 1.0f);
		fConst29 = (0.349999994f / fConst28);
		fConst30 = (1.0f / fConst28);
		fConst31 = (((fConst27 + -1.41421354f) / fConst26) + 1.0f);
		fConst32 = (2.0f * (1.0f - (1.0f / FaustBayanDSP_faustpower2_f(fConst26))));
		fConst33 = (44.0999985f / fConst0);
		fConst34 = (1.0f - fConst33);
		fConst35 = std::max<float>(1.0f, (0.0450000018f * fConst0));
		fConst36 = (1.0f / fConst35);
		fConst37 = (1.0f / std::max<float>(1.0f, (0.449999988f * fConst0)));
		fConst38 = (1.0f / fConst0);
		fConst39 = (10.0091143f / fConst0);
		fConst40 = (13.4146004f / fConst0);
		fConst41 = (14.4199104f / fConst0);
		fConst42 = (16.6692905f / fConst0);
		float fConst43 = std::tan((1130.97339f / fConst0));
		float fConst44 = (1.0f / fConst43);
		float fConst45 = (((fConst44 + 1.41421354f) / fConst43) + 1.0f);
		fConst46 = (0.349999994f / fConst45);
		fConst47 = (171.5f / fConst0);
		fConst48 = (1.0f / fConst45);
		fConst49 = (((fConst44 + -1.41421354f) / fConst43) + 1.0f);
		fConst50 = (2.0f * (1.0f - (1.0f / FaustBayanDSP_faustpower2_f(fConst43))));
		fConst51 = (((fConst6 + -1.41421354f) / fConst5) + 1.0f);
		fConst52 = (2.0f * (1.0f - fConst9));
		fConst53 = (0.0f - (2.0f / fConst8));
		fConst54 = (1.0f / fConst3);
		fConst55 = (((fConst2 + -1.41421354f) / fConst1) + 1.0f);
		fConst56 = (2.0f * (1.0f - (1.0f / FaustBayanDSP_faustpower2_f(fConst1))));
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.80000000000000004f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(1.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(110.0f);
		fHslider4 = FAUSTFLOAT(3.5f);
		fHslider5 = FAUSTFLOAT(1.02f);
		fHslider6 = FAUSTFLOAT(0.12f);
		fHslider7 = FAUSTFLOAT(0.01f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; (l0 < 2); l0 = (l0 + 1)) {
			fRec3[l0] = 0.0f;
		}
		for (int l1 = 0; (l1 < 2); l1 = (l1 + 1)) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; (l2 < 2); l2 = (l2 + 1)) {
			iRec6[l2] = 0;
		}
		for (int l3 = 0; (l3 < 2); l3 = (l3 + 1)) {
			iRec7[l3] = 0;
		}
		for (int l4 = 0; (l4 < 3); l4 = (l4 + 1)) {
			fRec5[l4] = 0.0f;
		}
		for (int l5 = 0; (l5 < 3); l5 = (l5 + 1)) {
			fRec4[l5] = 0.0f;
		}
		for (int l6 = 0; (l6 < 3); l6 = (l6 + 1)) {
			fRec8[l6] = 0.0f;
		}
		IOTA = 0;
		for (int l7 = 0; (l7 < 8192); l7 = (l7 + 1)) {
			fVec1[l7] = 0.0f;
		}
		for (int l8 = 0; (l8 < 2); l8 = (l8 + 1)) {
			fRec9[l8] = 0.0f;
		}
		for (int l9 = 0; (l9 < 3); l9 = (l9 + 1)) {
			fRec2[l9] = 0.0f;
		}
		for (int l10 = 0; (l10 < 2); l10 = (l10 + 1)) {
			fRec11[l10] = 0.0f;
		}
		for (int l11 = 0; (l11 < 8192); l11 = (l11 + 1)) {
			fVec2[l11] = 0.0f;
		}
		for (int l12 = 0; (l12 < 3); l12 = (l12 + 1)) {
			fRec10[l12] = 0.0f;
		}
		for (int l13 = 0; (l13 < 3); l13 = (l13 + 1)) {
			fRec12[l13] = 0.0f;
		}
		for (int l14 = 0; (l14 < 3); l14 = (l14 + 1)) {
			fRec13[l14] = 0.0f;
		}
		for (int l15 = 0; (l15 < 3); l15 = (l15 + 1)) {
			fRec14[l15] = 0.0f;
		}
		for (int l16 = 0; (l16 < 3); l16 = (l16 + 1)) {
			fRec15[l16] = 0.0f;
		}
		for (int l17 = 0; (l17 < 3); l17 = (l17 + 1)) {
			fRec17[l17] = 0.0f;
		}
		for (int l18 = 0; (l18 < 3); l18 = (l18 + 1)) {
			fRec16[l18] = 0.0f;
		}
		for (int l19 = 0; (l19 < 3); l19 = (l19 + 1)) {
			fRec1[l19] = 0.0f;
		}
		for (int l20 = 0; (l20 < 3); l20 = (l20 + 1)) {
			fRec0[l20] = 0.0f;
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
	
	virtual FaustBayanDSP* clone() {
		return new FaustBayanDSP();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("bayan");
		ui_interface->addHorizontalSlider("bowl_radius", &fHslider6, FAUSTFLOAT(0.119999997f), FAUSTFLOAT(0.0500000007f), FAUSTFLOAT(0.200000003f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("bowl_volume", &fHslider7, FAUSTFLOAT(0.00999999978f), FAUSTFLOAT(0.00499999989f), FAUSTFLOAT(0.0500000007f), FAUSTFLOAT(0.00100000005f));
		ui_interface->addHorizontalSlider("eccentricity", &fHslider5, FAUSTFLOAT(1.01999998f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.04999995f), FAUSTFLOAT(0.00100000005f));
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(110.0f), FAUSTFLOAT(50.0f), FAUSTFLOAT(200.0f), FAUSTFLOAT(0.100000001f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(0.800000012f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->addHorizontalSlider("meend_inc_freq", &fHslider4, FAUSTFLOAT(3.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("strike", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("velocity", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = (fConst4 * float(fHslider0));
		int iSlow1 = int((float(fHslider1) + 0.5f));
		int iSlow2 = (iSlow1 >= 3);
		int iSlow3 = (iSlow1 >= 2);
		int iSlow4 = (iSlow1 >= 1);
		float fThen1 = (iSlow4 ? 1.5f : 1.20000005f);
		int iSlow5 = (iSlow1 >= 4);
		float fThen3 = (iSlow3 ? 0.5f : fThen1);
		float fElse3 = (iSlow5 ? 1.60000002f : 1.0f);
		float fSlow6 = (iSlow2 ? fElse3 : fThen3);
		float fThen5 = (iSlow4 ? 0.200000003f : 0.5f);
		float fThen7 = (iSlow3 ? 0.0500000007f : fThen5);
		float fElse7 = (iSlow5 ? 0.100000001f : 0.400000006f);
		float fSlow7 = (iSlow2 ? fElse7 : fThen7);
		float fSlow8 = float(fHslider2);
		int iSlow9 = (iSlow1 == 0);
		int iSlow10 = (iSlow9 | (iSlow1 == 3));
		float fSlow11 = (1.0f / std::tan((fConst10 * ((1500.0f * fSlow8) + (iSlow10 ? 2400.0f : 900.0f)))));
		float fSlow12 = (1.0f - fSlow11);
		float fSlow13 = (fSlow11 + 1.0f);
		float fSlow14 = (0.0399999991f * fSlow8);
		float fThen9 = (fSlow14 + 0.930000007f);
		float fThen10 = (iSlow4 ? 0.829999983f : fThen9);
		float fThen11 = (fSlow14 + 0.879999995f);
		float fThen12 = (iSlow3 ? 0.699999988f : fThen10);
		float fElse12 = (iSlow5 ? 0.850000024f : fThen11);
		float fSlow15 = (iSlow2 ? fElse12 : fThen12);
		float fSlow16 = (0.600000024f * fSlow8);
		float fSlow17 = float(fButton0);
		float fSlow18 = (4.65661287e-10f * fSlow8);
		float fSlow19 = std::max<float>(1.0f, (fConst0 * (iSlow10 ? 0.00200000009f : 0.00100000005f)));
		float fSlow20 = std::max<float>(1.0f, (fConst0 * (iSlow10 ? 0.0160000008f : 0.00800000038f)));
		float fSlow21 = (fConst33 * float(fHslider3));
		float fSlow22 = ((std::pow(2.0f, (0.0833333358f * float(fHslider4))) + -1.0f) * ((0.449999988f * fSlow8) + 0.550000012f));
		float fSlow23 = (iSlow9 ? 1.0f : 0.0f);
		float fSlow24 = (fConst0 / float(fHslider5));
		float fThen18 = (iSlow4 ? 0.800000012f : 0.5f);
		float fThen20 = (iSlow3 ? 0.200000003f : fThen18);
		float fElse20 = (iSlow5 ? 0.899999976f : 0.600000024f);
		float fSlow25 = (iSlow2 ? fElse20 : fThen20);
		float fSlow26 = (0.25f * fSlow8);
		float fSlow27 = float(fHslider6);
		float fSlow28 = std::tan((fConst47 * std::sqrt(std::max<float>(9.99999975e-05f, (3.14159274f * (std::pow(fSlow27, 2.0f) / std::max<float>(9.99999975e-05f, (1.5f * (fSlow27 * float(fHslider7))))))))));
		float fSlow29 = (1.0f / fSlow28);
		float fSlow30 = (((fSlow29 + 0.714285731f) / fSlow28) + 1.0f);
		float fSlow31 = (1.20000005f / (fSlow28 * fSlow30));
		float fSlow32 = (1.0f / fSlow30);
		float fSlow33 = (((fSlow29 + -0.714285731f) / fSlow28) + 1.0f);
		float fSlow34 = (2.0f * (1.0f - (1.0f / FaustBayanDSP_faustpower2_f(fSlow28))));
		float fSlow35 = (0.0f - fSlow31);
		for (int i0 = 0; (i0 < count); i0 = (i0 + 1)) {
			float fTempFTZ0 = (0.0f - (((fRec3[1] * fSlow12) - (fRec2[1] + fRec2[2])) / fSlow13));
			fRec3[0] = ((std::fabs(fTempFTZ0) > 1.17549435e-38f) ? fTempFTZ0 : 0.0f);
			fVec0[0] = fSlow17;
			float fTemp0 = (fSlow17 - fVec0[1]);
			float fTemp1 = (fTemp0 * float((fTemp0 > 0.0f)));
			iRec6[0] = ((1103515245 * iRec6[1]) + 12345);
			iRec7[0] = ((fSlow17 > fVec0[1]) + ((fSlow17 <= fVec0[1]) * (iRec7[1] + (iRec7[1] > 0))));
			float fTemp2 = float(iRec7[0]);
			float fTemp3 = (fSlow18 * (float(iRec6[0]) * std::max<float>(0.0f, std::min<float>((fTemp2 / fSlow19), (1.0f - ((fTemp2 - fSlow19) / fSlow20))))));
			float fTempFTZ1 = (fTemp3 - (fConst17 * ((fConst20 * fRec5[2]) + (fConst21 * fRec5[1]))));
			fRec5[0] = ((std::fabs(fTempFTZ1) > 1.17549435e-38f) ? fTempFTZ1 : 0.0f);
			float fTempFTZ2 = ((fConst17 * (((fConst19 * fRec5[0]) + (fConst22 * fRec5[1])) + (fConst19 * fRec5[2]))) - (fConst23 * ((fConst24 * fRec4[2]) + (fConst25 * fRec4[1]))));
			fRec4[0] = ((std::fabs(fTempFTZ2) > 1.17549435e-38f) ? fTempFTZ2 : 0.0f);
			float fTempFTZ3 = (fTemp3 - (fConst30 * ((fConst31 * fRec8[2]) + (fConst32 * fRec8[1]))));
			fRec8[0] = ((std::fabs(fTempFTZ3) > 1.17549435e-38f) ? fTempFTZ3 : 0.0f);
			float fThen15 = ((fSlow16 * fTemp1) + (fConst14 * (fRec4[2] + (fRec4[0] + (2.0f * fRec4[1])))));
			float fElse15 = ((fSlow8 * fTemp1) + (fConst29 * (fRec8[2] + (fRec8[0] + (2.0f * fRec8[1])))));
			float fTemp4 = (iSlow10 ? fElse15 : fThen15);
			float fTemp5 = ((fRec3[0] * fSlow15) + fTemp4);
			fVec1[(IOTA & 8191)] = fTemp5;
			float fTempFTZ4 = (fSlow21 + (fConst34 * fRec9[1]));
			fRec9[0] = ((std::fabs(fTempFTZ4) > 1.17549435e-38f) ? fTempFTZ4 : 0.0f);
			float fTemp6 = (fSlow23 * std::max<float>(0.0f, std::min<float>((fConst36 * fTemp2), (1.0f - (fConst37 * (fTemp2 - fConst35))))));
			float fTemp7 = (fRec9[0] * ((fSlow22 * fTemp6) + 1.0f));
			float fTemp8 = (fConst0 / fTemp7);
			float fTemp9 = (fTemp8 + -0.999994993f);
			int iTemp10 = int(fTemp9);
			float fTemp11 = std::floor(fTemp9);
			float fTemp12 = (fTemp8 + (-1.0f - fTemp11));
			float fTemp13 = (fTemp8 + (-2.0f - fTemp11));
			float fTemp14 = (fTemp8 + (-3.0f - fTemp11));
			float fTempFTZ5 = ((((fVec1[((IOTA - std::min<int>(4096, int(std::max<int>(0, int(iTemp10))))) & 8191)] * (0.0f - fTemp12)) * (0.0f - (0.5f * fTemp13))) * (0.0f - (0.333333343f * fTemp14))) + ((fTemp8 - fTemp11) * ((((fVec1[((IOTA - std::min<int>(4096, int(std::max<int>(0, int((iTemp10 + 1)))))) & 8191)] * (0.0f - fTemp13)) * (0.0f - (0.5f * fTemp14))) + (0.5f * ((fTemp12 * fVec1[((IOTA - std::min<int>(4096, int(std::max<int>(0, int((iTemp10 + 2)))))) & 8191)]) * (0.0f - fTemp14)))) + (0.166666672f * ((fTemp12 * fTemp13) * fVec1[((IOTA - std::min<int>(4096, int(std::max<int>(0, int((iTemp10 + 3)))))) & 8191)])))));
			fRec2[0] = ((std::fabs(fTempFTZ5) > 1.17549435e-38f) ? fTempFTZ5 : 0.0f);
			float fTempFTZ6 = (0.0f - (((fSlow12 * fRec11[1]) - (fRec10[1] + fRec10[2])) / fSlow13));
			fRec11[0] = ((std::fabs(fTempFTZ6) > 1.17549435e-38f) ? fTempFTZ6 : 0.0f);
			float fTemp15 = (fTemp4 + (fRec11[0] * fSlow15));
			fVec2[(IOTA & 8191)] = fTemp15;
			float fTemp16 = (fSlow24 / fTemp7);
			float fTemp17 = (fTemp16 + -0.999994993f);
			int iTemp18 = int(fTemp17);
			float fTemp19 = std::floor(fTemp17);
			float fTemp20 = (fTemp16 + (-1.0f - fTemp19));
			float fTemp21 = (fTemp16 + (-2.0f - fTemp19));
			float fTemp22 = (fTemp16 + (-3.0f - fTemp19));
			float fTempFTZ7 = ((((fVec2[((IOTA - std::min<int>(4096, int(std::max<int>(0, int(iTemp18))))) & 8191)] * (0.0f - fTemp20)) * (0.0f - (0.5f * fTemp21))) * (0.0f - (0.333333343f * fTemp22))) + ((fTemp16 - fTemp19) * ((((fVec2[((IOTA - std::min<int>(4096, int(std::max<int>(0, int((iTemp18 + 1)))))) & 8191)] * (0.0f - fTemp21)) * (0.0f - (0.5f * fTemp22))) + (0.5f * ((fTemp20 * fVec2[((IOTA - std::min<int>(4096, int(std::max<int>(0, int((iTemp18 + 2)))))) & 8191)]) * (0.0f - fTemp22)))) + (0.166666672f * ((fTemp20 * fTemp21) * fVec2[((IOTA - std::min<int>(4096, int(std::max<int>(0, int((iTemp18 + 3)))))) & 8191)])))));
			fRec10[0] = ((std::fabs(fTempFTZ7) > 1.17549435e-38f) ? fTempFTZ7 : 0.0f);
			float fTemp23 = (fSlow26 + ((0.00100000005f * (200.0f - fTemp7)) + 0.150000006f));
			float fThen22 = (iSlow4 ? 0.0299999993f : fTemp23);
			float fThen23 = (0.699999988f * fTemp23);
			float fThen24 = (iSlow3 ? 0.00999999978f : fThen22);
			float fElse24 = (iSlow5 ? 0.0500000007f : fThen23);
			float fTemp24 = ((iSlow2 ? fElse24 : fThen24) * (1.0f - (0.449999988f * fTemp6)));
			float fTemp25 = std::pow(0.00100000005f, (fConst38 / std::max<float>(0.00100000005f, (0.800000012f * fTemp24))));
			float fTemp26 = (0.00999999978f * fTemp4);
			float fTempFTZ8 = ((fTemp25 * ((2.0f * (std::cos((fConst39 * fTemp7)) * fRec12[1])) - (fTemp25 * fRec12[2]))) + fTemp26);
			fRec12[0] = ((std::fabs(fTempFTZ8) > 1.17549435e-38f) ? fTempFTZ8 : 0.0f);
			float fTemp27 = std::pow(0.00100000005f, (fConst38 / std::max<float>(0.00100000005f, (0.600000024f * fTemp24))));
			float fTempFTZ9 = (fTemp26 + (fTemp27 * ((2.0f * (std::cos((fConst40 * fTemp7)) * fRec13[1])) - (fTemp27 * fRec13[2]))));
			fRec13[0] = ((std::fabs(fTempFTZ9) > 1.17549435e-38f) ? fTempFTZ9 : 0.0f);
			float fTemp28 = std::pow(0.00100000005f, (fConst38 / std::max<float>(0.00100000005f, (0.5f * fTemp24))));
			float fTempFTZ10 = (fTemp26 + (fTemp28 * ((2.0f * (std::cos((fConst41 * fTemp7)) * fRec14[1])) - (fTemp28 * fRec14[2]))));
			fRec14[0] = ((std::fabs(fTempFTZ10) > 1.17549435e-38f) ? fTempFTZ10 : 0.0f);
			float fTemp29 = std::pow(0.00100000005f, (fConst38 / std::max<float>(0.00100000005f, (0.400000006f * fTemp24))));
			float fTempFTZ11 = (fTemp26 + (fTemp29 * ((2.0f * (std::cos((fConst42 * fTemp7)) * fRec15[1])) - (fTemp29 * fRec15[2]))));
			fRec15[0] = ((std::fabs(fTempFTZ11) > 1.17549435e-38f) ? fTempFTZ11 : 0.0f);
			float fTemp30 = ((0.25f * (fSlow7 * (fRec2[0] + fRec10[0]))) + (fSlow25 * ((((0.800000012f * fRec12[0]) + (0.5f * fRec13[0])) + (0.300000012f * fRec14[0])) + (0.200000003f * fRec15[0]))));
			float fTempFTZ12 = (fTemp30 - (fSlow32 * ((fSlow33 * fRec17[2]) + (fSlow34 * fRec17[1]))));
			fRec17[0] = ((std::fabs(fTempFTZ12) > 1.17549435e-38f) ? fTempFTZ12 : 0.0f);
			float fTempFTZ13 = (((fSlow31 * fRec17[0]) + (fSlow35 * fRec17[2])) - (fConst48 * ((fConst49 * fRec16[2]) + (fConst50 * fRec16[1]))));
			fRec16[0] = ((std::fabs(fTempFTZ13) > 1.17549435e-38f) ? fTempFTZ13 : 0.0f);
			float fTempFTZ14 = ((4.0f * (fSlow6 * (fTemp30 + (fConst46 * (fRec16[2] + (fRec16[0] + (2.0f * fRec16[1]))))))) - (fConst7 * ((fConst51 * fRec1[2]) + (fConst52 * fRec1[1]))));
			fRec1[0] = ((std::fabs(fTempFTZ14) > 1.17549435e-38f) ? fTempFTZ14 : 0.0f);
			float fTempFTZ15 = (float(tanhf(float((fConst7 * (((fConst9 * fRec1[0]) + (fConst53 * fRec1[1])) + (fConst9 * fRec1[2])))))) - (fConst54 * ((fConst55 * fRec0[2]) + (fConst56 * fRec0[1]))));
			fRec0[0] = ((std::fabs(fTempFTZ15) > 1.17549435e-38f) ? fTempFTZ15 : 0.0f);
			output0[i0] = FAUSTFLOAT(std::max<float>(-0.99000001f, std::min<float>(0.99000001f, (fSlow0 * (fRec0[2] + (fRec0[0] + (2.0f * fRec0[1])))))));
			fRec3[1] = fRec3[0];
			fVec0[1] = fVec0[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			fRec5[2] = fRec5[1];
			fRec5[1] = fRec5[0];
			fRec4[2] = fRec4[1];
			fRec4[1] = fRec4[0];
			fRec8[2] = fRec8[1];
			fRec8[1] = fRec8[0];
			IOTA = (IOTA + 1);
			fRec9[1] = fRec9[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec11[1] = fRec11[0];
			fRec10[2] = fRec10[1];
			fRec10[1] = fRec10[0];
			fRec12[2] = fRec12[1];
			fRec12[1] = fRec12[0];
			fRec13[2] = fRec13[1];
			fRec13[1] = fRec13[0];
			fRec14[2] = fRec14[1];
			fRec14[1] = fRec14[0];
			fRec15[2] = fRec15[1];
			fRec15[1] = fRec15[0];
			fRec17[2] = fRec17[1];
			fRec17[1] = fRec17[0];
			fRec16[2] = fRec16[1];
			fRec16[1] = fRec16[0];
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
			fRec0[2] = fRec0[1];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
