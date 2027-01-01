/* ------------------------------------------------------------
copyright: "Copyright (c) 2026 Shashank Khare, MIT License"
name: "dholak"
Code generated with Faust 2.37.3 (https://faust.grame.fr)
Compilation options: -lang cpp -es 1 -single -ftz 1
------------------------------------------------------------ */

#ifndef  __FaustDholakDSP_H__
#define  __FaustDholakDSP_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

/* link with : "" */
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <float.h>
#include <math.h>

static float FaustDholakDSP_faustpower2_f(float value) {
	return (value * value);
}
static float FaustDholakDSP_faustpower3_f(float value) {
	return ((value * value) * value);
}
static float FaustDholakDSP_faustpower4_f(float value) {
	return (((value * value) * value) * value);
}

#ifndef FAUSTCLASS 
#define FAUSTCLASS FaustDholakDSP
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

class FaustDholakDSP : public dsp {
	
 private:
	
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst2;
	float fConst3;
	float fConst5;
	float fConst7;
	float fConst8;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst9;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fConst10;
	float fConst11;
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fVec1[2];
	int iRec3[2];
	float fConst12;
	float fConst13;
	float fConst16;
	float fConst17;
	float fConst18;
	float fRec4[3];
	float fConst19;
	float fConst27;
	float fConst34;
	float fConst36;
	int iRec6[2];
	float fConst37;
	float fConst38;
	float fConst39;
	float fConst45;
	float fConst46;
	float fConst47;
	float fConst48;
	float fRec5[5];
	float fRec2[3];
	float fRec7[3];
	float fRec8[3];
	float fRec9[3];
	float fRec10[3];
	float fRec11[3];
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT fHslider6;
	float fConst49;
	float fConst50;
	float fVec2[2];
	int iRec13[2];
	float fConst51;
	float fConst52;
	float fRec14[3];
	float fConst59;
	float fConst66;
	float fConst68;
	float fConst69;
	float fConst70;
	float fVec3[2];
	int iRec16[2];
	float fConst71;
	float fConst76;
	float fConst77;
	float fConst78;
	float fConst79;
	float fRec15[5];
	float fRec12[3];
	float fRec17[3];
	float fRec18[3];
	float fRec19[3];
	float fConst80;
	float fConst81;
	float fRec20[3];
	float fVec4[2];
	float fConst82;
	float fConst83;
	float fRec1[2];
	float fRec0[2];
	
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
		m->declare("filename", "dholak.dsp");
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
		m->declare("name", "dholak");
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
		float fConst1 = (1.0f / std::tan((20420.3516f / fConst0)));
		fConst2 = (1.0f / (fConst1 + 1.0f));
		fConst3 = (1.0f - fConst1);
		float fConst4 = std::tan((141.371674f / fConst0));
		fConst5 = (1.0f / fConst4);
		float fConst6 = (fConst5 + 1.0f);
		fConst7 = (0.0f - (1.0f / (fConst4 * fConst6)));
		fConst8 = (1.0f / fConst0);
		fConst9 = (6.28318548f / fConst0);
		fConst10 = std::max<float>(1.0f, (0.00100000005f * fConst0));
		fConst11 = (1.0f / fConst10);
		fConst12 = (1.0f / std::max<float>(1.0f, (0.0250000004f * fConst0)));
		fConst13 = (0.449999988f * fConst0);
		float fConst14 = std::tan((13194.6895f / fConst0));
		float fConst15 = (1.0f / fConst14);
		fConst16 = (1.0f / (((fConst15 + 1.41421354f) / fConst14) + 1.0f));
		fConst17 = (((fConst15 + -1.41421354f) / fConst14) + 1.0f);
		fConst18 = (2.0f * (1.0f - (1.0f / FaustDholakDSP_faustpower2_f(fConst14))));
		fConst19 = FaustDholakDSP_faustpower2_f(fConst8);
		float fConst20 = std::tan((16336.2822f / fConst0));
		float fConst21 = (fConst0 * fConst20);
		float fConst22 = FaustDholakDSP_faustpower2_f(fConst0);
		float fConst23 = std::sqrt((4.0f * ((fConst22 * fConst20) * std::tan((6911.50391f / fConst0)))));
		float fConst24 = FaustDholakDSP_faustpower2_f(fConst23);
		float fConst25 = ((2.0f * fConst21) - (0.5f * (fConst24 / fConst21)));
		float fConst26 = FaustDholakDSP_faustpower2_f(fConst25);
		fConst27 = (4.0f * fConst26);
		float fConst28 = (fConst27 + (8.0f * fConst24));
		float fConst29 = (fConst8 * fConst24);
		float fConst30 = (2.82842708f * fConst25);
		float fConst31 = (fConst25 / fConst0);
		float fConst32 = (11.3137083f * fConst31);
		float fConst33 = (((fConst19 * (fConst28 + (fConst29 * (fConst30 + fConst29)))) + fConst32) + 16.0f);
		fConst34 = (fConst19 / fConst33);
		float fConst35 = (8.0f * fConst26);
		fConst36 = (0.0f - fConst35);
		fConst37 = std::max<float>(1.0f, (0.000199999995f * fConst0));
		fConst38 = (1.0f / fConst37);
		fConst39 = (1.0f / fConst33);
		float fConst40 = FaustDholakDSP_faustpower3_f(fConst8);
		float fConst41 = (fConst40 * fConst24);
		float fConst42 = (5.65685415f * fConst25);
		float fConst43 = (4.0f * fConst29);
		float fConst44 = (22.6274166f * fConst31);
		fConst45 = ((fConst41 * (fConst42 + fConst43)) + (-64.0f - fConst44));
		fConst46 = ((fConst19 * ((0.0f - (fConst35 + (16.0f * fConst24))) + (6.0f * (fConst19 * FaustDholakDSP_faustpower4_f(fConst23))))) + 96.0f);
		fConst47 = ((fConst44 + (fConst41 * (fConst43 - fConst42))) + -64.0f);
		fConst48 = ((fConst19 * (fConst28 + (fConst29 * (fConst29 - fConst30)))) + (16.0f - fConst32));
		fConst49 = std::max<float>(1.0f, (0.0850000009f * fConst0));
		fConst50 = (1.0f / fConst49);
		fConst51 = (1.0f / std::max<float>(1.0f, (0.340000004f * fConst0)));
		fConst52 = (3.14159274f / fConst0);
		float fConst53 = std::tan((6283.18555f / fConst0));
		float fConst54 = (fConst0 * fConst53);
		float fConst55 = std::sqrt((4.0f * ((fConst22 * fConst53) * std::tan((1570.79639f / fConst0)))));
		float fConst56 = FaustDholakDSP_faustpower2_f(fConst55);
		float fConst57 = ((2.0f * fConst54) - (0.5f * (fConst56 / fConst54)));
		float fConst58 = FaustDholakDSP_faustpower2_f(fConst57);
		fConst59 = (4.0f * fConst58);
		float fConst60 = (fConst59 + (8.0f * fConst56));
		float fConst61 = (fConst8 * fConst56);
		float fConst62 = (2.82842708f * fConst57);
		float fConst63 = (fConst57 / fConst0);
		float fConst64 = (11.3137083f * fConst63);
		float fConst65 = (((fConst19 * (fConst60 + (fConst61 * (fConst62 + fConst61)))) + fConst64) + 16.0f);
		fConst66 = (fConst19 / fConst65);
		float fConst67 = (8.0f * fConst58);
		fConst68 = (0.0f - fConst67);
		fConst69 = std::max<float>(1.0f, (0.00039999999f * fConst0));
		fConst70 = (1.0f / fConst69);
		fConst71 = (1.0f / fConst65);
		float fConst72 = (fConst40 * fConst56);
		float fConst73 = (5.65685415f * fConst57);
		float fConst74 = (4.0f * fConst61);
		float fConst75 = (22.6274166f * fConst63);
		fConst76 = ((fConst72 * (fConst73 + fConst74)) + (-64.0f - fConst75));
		fConst77 = ((fConst19 * ((0.0f - (fConst67 + (16.0f * fConst56))) + (6.0f * (fConst19 * FaustDholakDSP_faustpower4_f(fConst55))))) + 96.0f);
		fConst78 = ((fConst75 + (fConst72 * (fConst74 - fConst73))) + -64.0f);
		fConst79 = ((fConst19 * (fConst60 + (fConst61 * (fConst61 - fConst62)))) + (16.0f - fConst64));
		fConst80 = std::pow(0.00100000005f, (9.090909f / fConst0));
		fConst81 = (2.0f * std::cos((6.28318548f * (std::min<float>(210.0f, fConst13) / fConst0))));
		fConst82 = (1.0f / fConst6);
		fConst83 = (1.0f - fConst5);
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fHslider2 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(330.0f);
		fHslider4 = FAUSTFLOAT(1.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider5 = FAUSTFLOAT(95.0f);
		fHslider6 = FAUSTFLOAT(0.65000000000000002f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; (l0 < 2); l0 = (l0 + 1)) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; (l1 < 2); l1 = (l1 + 1)) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; (l2 < 2); l2 = (l2 + 1)) {
			iRec3[l2] = 0;
		}
		for (int l3 = 0; (l3 < 3); l3 = (l3 + 1)) {
			fRec4[l3] = 0.0f;
		}
		for (int l4 = 0; (l4 < 2); l4 = (l4 + 1)) {
			iRec6[l4] = 0;
		}
		for (int l5 = 0; (l5 < 5); l5 = (l5 + 1)) {
			fRec5[l5] = 0.0f;
		}
		for (int l6 = 0; (l6 < 3); l6 = (l6 + 1)) {
			fRec2[l6] = 0.0f;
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
			fRec11[l11] = 0.0f;
		}
		for (int l12 = 0; (l12 < 2); l12 = (l12 + 1)) {
			fVec2[l12] = 0.0f;
		}
		for (int l13 = 0; (l13 < 2); l13 = (l13 + 1)) {
			iRec13[l13] = 0;
		}
		for (int l14 = 0; (l14 < 3); l14 = (l14 + 1)) {
			fRec14[l14] = 0.0f;
		}
		for (int l15 = 0; (l15 < 2); l15 = (l15 + 1)) {
			fVec3[l15] = 0.0f;
		}
		for (int l16 = 0; (l16 < 2); l16 = (l16 + 1)) {
			iRec16[l16] = 0;
		}
		for (int l17 = 0; (l17 < 5); l17 = (l17 + 1)) {
			fRec15[l17] = 0.0f;
		}
		for (int l18 = 0; (l18 < 3); l18 = (l18 + 1)) {
			fRec12[l18] = 0.0f;
		}
		for (int l19 = 0; (l19 < 3); l19 = (l19 + 1)) {
			fRec17[l19] = 0.0f;
		}
		for (int l20 = 0; (l20 < 3); l20 = (l20 + 1)) {
			fRec18[l20] = 0.0f;
		}
		for (int l21 = 0; (l21 < 3); l21 = (l21 + 1)) {
			fRec19[l21] = 0.0f;
		}
		for (int l22 = 0; (l22 < 3); l22 = (l22 + 1)) {
			fRec20[l22] = 0.0f;
		}
		for (int l23 = 0; (l23 < 2); l23 = (l23 + 1)) {
			fVec4[l23] = 0.0f;
		}
		for (int l24 = 0; (l24 < 2); l24 = (l24 + 1)) {
			fRec1[l24] = 0.0f;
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
	
	virtual FaustDholakDSP* clone() {
		return new FaustDholakDSP();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("dholak");
		ui_interface->addHorizontalSlider("decay_scale", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.100000001f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0500000007f));
		ui_interface->declare(&fHslider5, "unit", "Hz");
		ui_interface->addHorizontalSlider("freq", &fHslider5, FAUSTFLOAT(95.0f), FAUSTFLOAT(65.0f), FAUSTFLOAT(300.0f), FAUSTFLOAT(0.100000001f));
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("freq_right", &fHslider3, FAUSTFLOAT(330.0f), FAUSTFLOAT(150.0f), FAUSTFLOAT(500.0f), FAUSTFLOAT(0.100000001f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->addHorizontalSlider("meend", &fHslider6, FAUSTFLOAT(0.649999976f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("strike", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("velocity", &fHslider4, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = (1.14999998f * float(fHslider0));
		float fSlow1 = float(fHslider1);
		float fSlow2 = float(fHslider2);
		int iSlow3 = (fSlow2 == 3.0f);
		int iSlow4 = iSlow3;
		float fSlow5 = (iSlow4 ? 0.180000007f : 1.0f);
		float fSlow6 = std::pow(0.00100000005f, (fConst8 / std::max<float>(0.00100000005f, ((0.319999993f * fSlow1) * fSlow5))));
		float fSlow7 = float(fHslider3);
		float fSlow8 = float(fHslider4);
		float fSlow9 = (0.0399999991f * fSlow8);
		int iSlow10 = (fSlow2 == 4.0f);
		float fSlow11 = float(((iSlow3 + ((iSlow10 + (fSlow2 == 2.0f)) > 0)) > 0));
		float fSlow12 = float(fButton0);
		float fSlow13 = (0.400000006f * (fSlow8 * fSlow11));
		float fSlow14 = (4.65661287e-10f * fSlow8);
		float fSlow15 = (iSlow4 ? 0.119999997f : 0.0700000003f);
		float fSlow16 = std::max<float>(1.0f, (fConst0 * (iSlow4 ? 0.00400000019f : 0.00300000003f)));
		float fSlow17 = std::pow(0.00100000005f, (fConst8 / std::max<float>(0.00100000005f, ((0.200000003f * fSlow1) * fSlow5))));
		float fSlow18 = (1.59000003f * fSlow7);
		float fSlow19 = std::pow(0.00100000005f, (fConst8 / std::max<float>(0.00100000005f, ((0.129999995f * fSlow1) * fSlow5))));
		float fSlow20 = (2.1400001f * fSlow7);
		float fSlow21 = std::pow(0.00100000005f, (fConst8 / std::max<float>(0.00100000005f, ((0.0900000036f * fSlow1) * fSlow5))));
		float fSlow22 = (2.29999995f * fSlow7);
		float fSlow23 = std::pow(0.00100000005f, (fConst8 / std::max<float>(0.00100000005f, ((0.0599999987f * fSlow1) * fSlow5))));
		float fSlow24 = (2.6500001f * fSlow7);
		float fSlow25 = std::pow(0.00100000005f, (fConst8 / std::max<float>(0.00100000005f, ((0.0399999991f * fSlow1) * fSlow5))));
		float fSlow26 = (2.92000008f * fSlow7);
		int iSlow27 = (fSlow2 == 1.0f);
		int iSlow28 = iSlow27;
		float fSlow29 = (iSlow28 ? 0.180000007f : 1.0f);
		float fSlow30 = std::pow(0.00100000005f, (fConst8 / std::max<float>(0.00100000005f, ((0.779999971f * fSlow1) * fSlow29))));
		float fSlow31 = float(fHslider5);
		float fSlow32 = (0.324999988f * (float(fHslider6) * (fSlow8 + 1.0f)));
		int iSlow33 = ((iSlow10 + (fSlow2 == 0.0f)) > 0);
		float fSlow34 = float(iSlow33);
		float fSlow35 = float(((iSlow27 + iSlow33) > 0));
		float fSlow36 = (0.449999988f * (fSlow8 * fSlow35));
		float fSlow37 = std::tan((fConst52 * (iSlow28 ? 900.0f : 260.0f)));
		float fSlow38 = (1.0f / fSlow37);
		float fSlow39 = (((fSlow38 + -1.41421354f) / fSlow37) + 1.0f);
		float fSlow40 = (1.0f - (1.0f / FaustDholakDSP_faustpower2_f(fSlow37)));
		float fSlow41 = (((fSlow38 + 1.41421354f) / fSlow37) + 1.0f);
		float fSlow42 = (iSlow28 ? 0.140000001f : 0.0399999991f);
		float fSlow43 = std::max<float>(1.0f, (fConst0 * (iSlow28 ? 0.00600000005f : 0.00400000019f)));
		float fSlow44 = std::pow(0.00100000005f, (fConst8 / std::max<float>(0.00100000005f, ((0.400000006f * fSlow1) * fSlow29))));
		float fSlow45 = (1.59000003f * fSlow31);
		float fSlow46 = std::pow(0.00100000005f, (fConst8 / std::max<float>(0.00100000005f, ((0.180000007f * fSlow1) * fSlow29))));
		float fSlow47 = (2.1400001f * fSlow31);
		float fSlow48 = std::pow(0.00100000005f, (fConst8 / std::max<float>(0.00100000005f, ((0.0799999982f * fSlow1) * fSlow29))));
		float fSlow49 = (2.6500001f * fSlow31);
		for (int i0 = 0; (i0 < count); i0 = (i0 + 1)) {
			fVec0[0] = fSlow12;
			float fTemp0 = (fSlow12 - fVec0[1]);
			float fTemp1 = (fTemp0 * float((fTemp0 > 0.0f)));
			float fTemp2 = (fSlow11 * fTemp1);
			fVec1[0] = fTemp2;
			iRec3[0] = (((iRec3[1] + (iRec3[1] > 0)) * (fTemp2 <= fVec1[1])) + (fTemp2 > fVec1[1]));
			float fTemp3 = float(iRec3[0]);
			float fTemp4 = ((fSlow9 * std::max<float>(0.0f, std::min<float>((fConst11 * fTemp3), (1.0f - (fConst12 * (fTemp3 - fConst10)))))) + 1.0f);
			float fTempFTZ0 = ((fSlow13 * fTemp1) - (fConst16 * ((fConst17 * fRec4[2]) + (fConst18 * fRec4[1]))));
			fRec4[0] = ((std::fabs(fTempFTZ0) > 1.17549435e-38f) ? fTempFTZ0 : 0.0f);
			float fTemp5 = (fConst16 * (fRec4[2] + (fRec4[0] + (2.0f * fRec4[1]))));
			iRec6[0] = ((1103515245 * iRec6[1]) + 12345);
			float fTemp6 = float(iRec6[0]);
			float fTempFTZ1 = ((fSlow14 * ((fSlow15 * fTemp6) * std::max<float>(0.0f, std::min<float>((fConst38 * fTemp3), (((fConst37 - fTemp3) / fSlow16) + 1.0f))))) - (fConst39 * ((((fConst45 * fRec5[1]) + (fConst46 * fRec5[2])) + (fConst47 * fRec5[3])) + (fConst48 * fRec5[4]))));
			fRec5[0] = ((std::fabs(fTempFTZ1) > 1.17549435e-38f) ? fTempFTZ1 : 0.0f);
			float fTemp7 = (((fConst36 * fRec5[2]) + (fConst27 * fRec5[0])) + (fConst27 * fRec5[4]));
			float fTemp8 = (0.00200000009f * (fTemp5 + (fConst34 * fTemp7)));
			float fTempFTZ2 = ((fSlow6 * ((2.0f * (std::cos((fConst9 * std::min<float>((fSlow7 * fTemp4), fConst13))) * fRec2[1])) - (fSlow6 * fRec2[2]))) + fTemp8);
			fRec2[0] = ((std::fabs(fTempFTZ2) > 1.17549435e-38f) ? fTempFTZ2 : 0.0f);
			float fTempFTZ3 = (fTemp8 + (fSlow17 * ((2.0f * (std::cos((fConst9 * std::min<float>((fSlow18 * fTemp4), fConst13))) * fRec7[1])) - (fSlow17 * fRec7[2]))));
			fRec7[0] = ((std::fabs(fTempFTZ3) > 1.17549435e-38f) ? fTempFTZ3 : 0.0f);
			float fTempFTZ4 = (fTemp8 + (fSlow19 * ((2.0f * (std::cos((fConst9 * std::min<float>((fSlow20 * fTemp4), fConst13))) * fRec8[1])) - (fSlow19 * fRec8[2]))));
			fRec8[0] = ((std::fabs(fTempFTZ4) > 1.17549435e-38f) ? fTempFTZ4 : 0.0f);
			float fTempFTZ5 = (fTemp8 + (fSlow21 * ((2.0f * (std::cos((fConst9 * std::min<float>((fSlow22 * fTemp4), fConst13))) * fRec9[1])) - (fSlow21 * fRec9[2]))));
			fRec9[0] = ((std::fabs(fTempFTZ5) > 1.17549435e-38f) ? fTempFTZ5 : 0.0f);
			float fTempFTZ6 = (fTemp8 + (fSlow23 * ((2.0f * (std::cos((fConst9 * std::min<float>((fSlow24 * fTemp4), fConst13))) * fRec10[1])) - (fSlow23 * fRec10[2]))));
			fRec10[0] = ((std::fabs(fTempFTZ6) > 1.17549435e-38f) ? fTempFTZ6 : 0.0f);
			float fTempFTZ7 = (fTemp8 + (fSlow25 * ((2.0f * (std::cos((fConst9 * std::min<float>((fSlow26 * fTemp4), fConst13))) * fRec11[1])) - (fSlow25 * fRec11[2]))));
			fRec11[0] = ((std::fabs(fTempFTZ7) > 1.17549435e-38f) ? fTempFTZ7 : 0.0f);
			float fTemp9 = (fSlow34 * fTemp1);
			fVec2[0] = fTemp9;
			iRec13[0] = (((iRec13[1] + (iRec13[1] > 0)) * (fTemp9 <= fVec2[1])) + (fTemp9 > fVec2[1]));
			float fTemp10 = float(iRec13[0]);
			float fTemp11 = ((fSlow32 * std::max<float>(0.0f, std::min<float>((fConst50 * fTemp10), (1.0f - (fConst51 * (fTemp10 - fConst49)))))) + 1.0f);
			float fTempFTZ8 = ((fSlow36 * fTemp1) - (((fRec14[2] * fSlow39) + (2.0f * (fRec14[1] * fSlow40))) / fSlow41));
			fRec14[0] = ((std::fabs(fTempFTZ8) > 1.17549435e-38f) ? fTempFTZ8 : 0.0f);
			float fTemp12 = ((fRec14[2] + (fRec14[0] + (2.0f * fRec14[1]))) / fSlow41);
			float fTemp13 = (fSlow35 * fTemp1);
			fVec3[0] = fTemp13;
			iRec16[0] = (((iRec16[1] + (iRec16[1] > 0)) * (fTemp13 <= fVec3[1])) + (fTemp13 > fVec3[1]));
			float fTemp14 = float(iRec16[0]);
			float fTempFTZ9 = ((fSlow14 * ((fTemp6 * fSlow42) * std::max<float>(0.0f, std::min<float>((fConst70 * fTemp14), (((fConst69 - fTemp14) / fSlow43) + 1.0f))))) - (fConst71 * ((((fConst76 * fRec15[1]) + (fConst77 * fRec15[2])) + (fConst78 * fRec15[3])) + (fConst79 * fRec15[4]))));
			fRec15[0] = ((std::fabs(fTempFTZ9) > 1.17549435e-38f) ? fTempFTZ9 : 0.0f);
			float fTemp15 = (((fConst68 * fRec15[2]) + (fConst59 * fRec15[0])) + (fConst59 * fRec15[4]));
			float fTemp16 = (0.00200000009f * (fTemp12 + (fConst66 * fTemp15)));
			float fTempFTZ10 = ((fSlow30 * ((2.0f * (std::cos((fConst9 * std::min<float>((fSlow31 * fTemp11), fConst13))) * fRec12[1])) - (fSlow30 * fRec12[2]))) + fTemp16);
			fRec12[0] = ((std::fabs(fTempFTZ10) > 1.17549435e-38f) ? fTempFTZ10 : 0.0f);
			float fTempFTZ11 = (fTemp16 + (fSlow44 * ((2.0f * (std::cos((fConst9 * std::min<float>((fSlow45 * fTemp11), fConst13))) * fRec17[1])) - (fSlow44 * fRec17[2]))));
			fRec17[0] = ((std::fabs(fTempFTZ11) > 1.17549435e-38f) ? fTempFTZ11 : 0.0f);
			float fTempFTZ12 = (fTemp16 + (fSlow46 * ((2.0f * (std::cos((fConst9 * std::min<float>((fSlow47 * fTemp11), fConst13))) * fRec18[1])) - (fSlow46 * fRec18[2]))));
			fRec18[0] = ((std::fabs(fTempFTZ12) > 1.17549435e-38f) ? fTempFTZ12 : 0.0f);
			float fTempFTZ13 = (fTemp16 + (fSlow48 * ((2.0f * (std::cos((fConst9 * std::min<float>((fSlow49 * fTemp11), fConst13))) * fRec19[1])) - (fSlow48 * fRec19[2]))));
			fRec19[0] = ((std::fabs(fTempFTZ13) > 1.17549435e-38f) ? fTempFTZ13 : 0.0f);
			float fTempFTZ14 = ((fConst80 * ((fConst81 * fRec20[1]) - (fConst80 * fRec20[2]))) + (0.000500000024f * ((fConst19 * ((fConst71 * fTemp15) + (fConst39 * fTemp7))) + (fTemp12 + fTemp5))));
			fRec20[0] = ((std::fabs(fTempFTZ14) > 1.17549435e-38f) ? fTempFTZ14 : 0.0f);
			float fTemp17 = float(tanhf(float((5.0f * ((1.14999998f * (((((fRec2[0] + (0.600000024f * fRec7[0])) + (0.360000014f * fRec8[0])) + (0.219999999f * fRec9[0])) + (0.140000001f * fRec10[0])) + (0.0799999982f * fRec11[0]))) + ((1.04999995f * (((fRec12[0] + (0.479999989f * fRec17[0])) + (0.219999999f * fRec18[0])) + (0.100000001f * fRec19[0]))) + (0.122500002f * fRec20[0])))))));
			fVec4[0] = fTemp17;
			float fTempFTZ15 = ((fConst7 * fVec4[1]) - (fConst82 * ((fConst83 * fRec1[1]) - (fConst5 * fTemp17))));
			fRec1[0] = ((std::fabs(fTempFTZ15) > 1.17549435e-38f) ? fTempFTZ15 : 0.0f);
			float fTempFTZ16 = (0.0f - (fConst2 * ((fConst3 * fRec0[1]) - (fRec1[0] + fRec1[1]))));
			fRec0[0] = ((std::fabs(fTempFTZ16) > 1.17549435e-38f) ? fTempFTZ16 : 0.0f);
			output0[i0] = FAUSTFLOAT((fSlow0 * fRec0[0]));
			fVec0[1] = fVec0[0];
			fVec1[1] = fVec1[0];
			iRec3[1] = iRec3[0];
			fRec4[2] = fRec4[1];
			fRec4[1] = fRec4[0];
			iRec6[1] = iRec6[0];
			for (int j0 = 4; (j0 > 0); j0 = (j0 - 1)) {
				fRec5[j0] = fRec5[(j0 - 1)];
			}
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec7[2] = fRec7[1];
			fRec7[1] = fRec7[0];
			fRec8[2] = fRec8[1];
			fRec8[1] = fRec8[0];
			fRec9[2] = fRec9[1];
			fRec9[1] = fRec9[0];
			fRec10[2] = fRec10[1];
			fRec10[1] = fRec10[0];
			fRec11[2] = fRec11[1];
			fRec11[1] = fRec11[0];
			fVec2[1] = fVec2[0];
			iRec13[1] = iRec13[0];
			fRec14[2] = fRec14[1];
			fRec14[1] = fRec14[0];
			fVec3[1] = fVec3[0];
			iRec16[1] = iRec16[0];
			for (int j1 = 4; (j1 > 0); j1 = (j1 - 1)) {
				fRec15[j1] = fRec15[(j1 - 1)];
			}
			fRec12[2] = fRec12[1];
			fRec12[1] = fRec12[0];
			fRec17[2] = fRec17[1];
			fRec17[1] = fRec17[0];
			fRec18[2] = fRec18[1];
			fRec18[1] = fRec18[0];
			fRec19[2] = fRec19[1];
			fRec19[1] = fRec19[0];
			fRec20[2] = fRec20[1];
			fRec20[1] = fRec20[0];
			fVec4[1] = fVec4[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
