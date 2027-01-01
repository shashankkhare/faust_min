/* ------------------------------------------------------------
copyright: "Copyright (c) 2026 Shashank Khare, MIT License"
name: "dholak_dayan"
Code generated with Faust 2.37.3 (https://faust.grame.fr)
Compilation options: -lang cpp -es 1 -single -ftz 1
------------------------------------------------------------ */

#ifndef  __FaustDholak_dayanDSP_H__
#define  __FaustDholak_dayanDSP_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

/* link with : "" */
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <float.h>
#include <math.h>

static float FaustDholak_dayanDSP_faustpower2_f(float value) {
	return (value * value);
}
static float FaustDholak_dayanDSP_faustpower3_f(float value) {
	return ((value * value) * value);
}
static float FaustDholak_dayanDSP_faustpower4_f(float value) {
	return (((value * value) * value) * value);
}

#ifndef FAUSTCLASS 
#define FAUSTCLASS FaustDholak_dayanDSP
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

class FaustDholak_dayanDSP : public dsp {
	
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
	float fConst26;
	float fConst33;
	float fConst35;
	int iRec6[2];
	float fConst36;
	float fConst37;
	float fConst38;
	float fConst43;
	float fConst44;
	float fConst45;
	float fConst46;
	float fRec5[5];
	float fRec2[3];
	float fRec7[3];
	float fRec8[3];
	float fRec9[3];
	float fRec10[3];
	float fRec11[3];
	float fConst47;
	float fConst48;
	float fRec12[3];
	float fVec2[2];
	float fConst49;
	float fConst50;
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
		m->declare("filename", "dholak_dayan.dsp");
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
		m->declare("name", "dholak_dayan");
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
		float fConst4 = std::tan((376.991119f / fConst0));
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
		fConst18 = (2.0f * (1.0f - (1.0f / FaustDholak_dayanDSP_faustpower2_f(fConst14))));
		float fConst19 = FaustDholak_dayanDSP_faustpower2_f(fConst8);
		float fConst20 = std::tan((16336.2822f / fConst0));
		float fConst21 = (fConst0 * fConst20);
		float fConst22 = std::sqrt((4.0f * ((FaustDholak_dayanDSP_faustpower2_f(fConst0) * fConst20) * std::tan((6911.50391f / fConst0)))));
		float fConst23 = FaustDholak_dayanDSP_faustpower2_f(fConst22);
		float fConst24 = ((2.0f * fConst21) - (0.5f * (fConst23 / fConst21)));
		float fConst25 = FaustDholak_dayanDSP_faustpower2_f(fConst24);
		fConst26 = (4.0f * fConst25);
		float fConst27 = (fConst26 + (8.0f * fConst23));
		float fConst28 = (fConst8 * fConst23);
		float fConst29 = (2.82842708f * fConst24);
		float fConst30 = (fConst24 / fConst0);
		float fConst31 = (11.3137083f * fConst30);
		float fConst32 = (((fConst19 * (fConst27 + (fConst28 * (fConst29 + fConst28)))) + fConst31) + 16.0f);
		fConst33 = (fConst19 / fConst32);
		float fConst34 = (8.0f * fConst25);
		fConst35 = (0.0f - fConst34);
		fConst36 = std::max<float>(1.0f, (0.000199999995f * fConst0));
		fConst37 = (1.0f / fConst36);
		fConst38 = (1.0f / fConst32);
		float fConst39 = (FaustDholak_dayanDSP_faustpower3_f(fConst8) * fConst23);
		float fConst40 = (5.65685415f * fConst24);
		float fConst41 = (4.0f * fConst28);
		float fConst42 = (22.6274166f * fConst30);
		fConst43 = ((fConst39 * (fConst40 + fConst41)) + (-64.0f - fConst42));
		fConst44 = ((fConst19 * ((0.0f - (fConst34 + (16.0f * fConst23))) + (6.0f * (fConst19 * FaustDholak_dayanDSP_faustpower4_f(fConst22))))) + 96.0f);
		fConst45 = ((fConst42 + (fConst39 * (fConst41 - fConst40))) + -64.0f);
		fConst46 = ((fConst19 * (fConst27 + (fConst28 * (fConst28 - fConst29)))) + (16.0f - fConst31));
		fConst47 = std::pow(0.00100000005f, (11.1111107f / fConst0));
		fConst48 = (2.0f * std::cos((6.28318548f * (std::min<float>(215.0f, fConst13) / fConst0))));
		fConst49 = (1.0f / fConst6);
		fConst50 = (1.0f - fConst5);
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fHslider2 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(330.0f);
		fHslider4 = FAUSTFLOAT(1.0f);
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
		for (int l12 = 0; (l12 < 3); l12 = (l12 + 1)) {
			fRec12[l12] = 0.0f;
		}
		for (int l13 = 0; (l13 < 2); l13 = (l13 + 1)) {
			fVec2[l13] = 0.0f;
		}
		for (int l14 = 0; (l14 < 2); l14 = (l14 + 1)) {
			fRec1[l14] = 0.0f;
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
	
	virtual FaustDholak_dayanDSP* clone() {
		return new FaustDholak_dayanDSP();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("dholak_dayan");
		ui_interface->addHorizontalSlider("decay_scale", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.100000001f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0500000007f));
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(330.0f), FAUSTFLOAT(180.0f), FAUSTFLOAT(500.0f), FAUSTFLOAT(0.100000001f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->addHorizontalSlider("strike", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("velocity", &fHslider4, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = (18.0f * float(fHslider0));
		float fSlow1 = float(fHslider1);
		float fSlow2 = float(fHslider2);
		int iSlow3 = (((fSlow2 == 2.0f) + (fSlow2 == 1.0f)) > 0);
		float fSlow4 = (iSlow3 ? 0.180000007f : 1.0f);
		float fSlow5 = std::pow(0.00100000005f, (fConst8 / std::max<float>(0.00100000005f, ((0.340000004f * fSlow1) * fSlow4))));
		float fSlow6 = float(fHslider3);
		float fSlow7 = float(fHslider4);
		float fSlow8 = (0.0399999991f * fSlow7);
		float fSlow9 = float(fButton0);
		float fSlow10 = (0.400000006f * fSlow7);
		float fSlow11 = (4.65661287e-10f * fSlow7);
		float fSlow12 = std::max<float>(1.0f, (fConst0 * (iSlow3 ? 0.00400000019f : 0.00300000003f)));
		float fSlow13 = (iSlow3 ? 0.119999997f : 0.0700000003f);
		float fSlow14 = std::pow(0.00100000005f, (fConst8 / std::max<float>(0.00100000005f, ((0.209999993f * fSlow1) * fSlow4))));
		float fSlow15 = (1.59000003f * fSlow6);
		float fSlow16 = std::pow(0.00100000005f, (fConst8 / std::max<float>(0.00100000005f, ((0.129999995f * fSlow1) * fSlow4))));
		float fSlow17 = (2.1400001f * fSlow6);
		float fSlow18 = std::pow(0.00100000005f, (fConst8 / std::max<float>(0.00100000005f, ((0.0900000036f * fSlow1) * fSlow4))));
		float fSlow19 = (2.29999995f * fSlow6);
		float fSlow20 = std::pow(0.00100000005f, (fConst8 / std::max<float>(0.00100000005f, ((0.0599999987f * fSlow1) * fSlow4))));
		float fSlow21 = (2.6500001f * fSlow6);
		float fSlow22 = std::pow(0.00100000005f, (fConst8 / std::max<float>(0.00100000005f, ((0.0399999991f * fSlow1) * fSlow4))));
		float fSlow23 = (2.92000008f * fSlow6);
		for (int i0 = 0; (i0 < count); i0 = (i0 + 1)) {
			fVec0[0] = fSlow9;
			float fTemp0 = (fSlow9 - fVec0[1]);
			float fTemp1 = (fTemp0 * float((fTemp0 > 0.0f)));
			fVec1[0] = fTemp1;
			iRec3[0] = (((iRec3[1] + (iRec3[1] > 0)) * (fTemp1 <= fVec1[1])) + (fTemp1 > fVec1[1]));
			float fTemp2 = float(iRec3[0]);
			float fTemp3 = ((fSlow8 * std::max<float>(0.0f, std::min<float>((fConst11 * fTemp2), (1.0f - (fConst12 * (fTemp2 - fConst10)))))) + 1.0f);
			float fTempFTZ0 = ((fSlow10 * fTemp1) - (fConst16 * ((fConst17 * fRec4[2]) + (fConst18 * fRec4[1]))));
			fRec4[0] = ((std::fabs(fTempFTZ0) > 1.17549435e-38f) ? fTempFTZ0 : 0.0f);
			iRec6[0] = ((1103515245 * iRec6[1]) + 12345);
			float fTempFTZ1 = ((fSlow11 * ((float(iRec6[0]) * std::max<float>(0.0f, std::min<float>((fConst37 * fTemp2), (((fConst36 - fTemp2) / fSlow12) + 1.0f)))) * fSlow13)) - (fConst38 * ((((fConst43 * fRec5[1]) + (fConst44 * fRec5[2])) + (fConst45 * fRec5[3])) + (fConst46 * fRec5[4]))));
			fRec5[0] = ((std::fabs(fTempFTZ1) > 1.17549435e-38f) ? fTempFTZ1 : 0.0f);
			float fTemp4 = ((fConst16 * (fRec4[2] + (fRec4[0] + (2.0f * fRec4[1])))) + (fConst33 * (((fConst35 * fRec5[2]) + (fConst26 * fRec5[0])) + (fConst26 * fRec5[4]))));
			float fTemp5 = (0.00200000009f * fTemp4);
			float fTempFTZ2 = ((fSlow5 * ((2.0f * (std::cos((fConst9 * std::min<float>((fSlow6 * fTemp3), fConst13))) * fRec2[1])) - (fSlow5 * fRec2[2]))) + fTemp5);
			fRec2[0] = ((std::fabs(fTempFTZ2) > 1.17549435e-38f) ? fTempFTZ2 : 0.0f);
			float fTempFTZ3 = (fTemp5 + (fSlow14 * ((2.0f * (std::cos((fConst9 * std::min<float>((fSlow15 * fTemp3), fConst13))) * fRec7[1])) - (fSlow14 * fRec7[2]))));
			fRec7[0] = ((std::fabs(fTempFTZ3) > 1.17549435e-38f) ? fTempFTZ3 : 0.0f);
			float fTempFTZ4 = (fTemp5 + (fSlow16 * ((2.0f * (std::cos((fConst9 * std::min<float>((fSlow17 * fTemp3), fConst13))) * fRec8[1])) - (fSlow16 * fRec8[2]))));
			fRec8[0] = ((std::fabs(fTempFTZ4) > 1.17549435e-38f) ? fTempFTZ4 : 0.0f);
			float fTempFTZ5 = (fTemp5 + (fSlow18 * ((2.0f * (std::cos((fConst9 * std::min<float>((fSlow19 * fTemp3), fConst13))) * fRec9[1])) - (fSlow18 * fRec9[2]))));
			fRec9[0] = ((std::fabs(fTempFTZ5) > 1.17549435e-38f) ? fTempFTZ5 : 0.0f);
			float fTempFTZ6 = (fTemp5 + (fSlow20 * ((2.0f * (std::cos((fConst9 * std::min<float>((fSlow21 * fTemp3), fConst13))) * fRec10[1])) - (fSlow20 * fRec10[2]))));
			fRec10[0] = ((std::fabs(fTempFTZ6) > 1.17549435e-38f) ? fTempFTZ6 : 0.0f);
			float fTempFTZ7 = (fTemp5 + (fSlow22 * ((2.0f * (std::cos((fConst9 * std::min<float>((fSlow23 * fTemp3), fConst13))) * fRec11[1])) - (fSlow22 * fRec11[2]))));
			fRec11[0] = ((std::fabs(fTempFTZ7) > 1.17549435e-38f) ? fTempFTZ7 : 0.0f);
			float fTempFTZ8 = ((fConst47 * ((fConst48 * fRec12[1]) - (fConst47 * fRec12[2]))) + (0.000500000024f * fTemp4));
			fRec12[0] = ((std::fabs(fTempFTZ8) > 1.17549435e-38f) ? fTempFTZ8 : 0.0f);
			float fTemp6 = float(tanhf(float((5.0f * ((((((fRec2[0] + (0.579999983f * fRec7[0])) + (0.349999994f * fRec8[0])) + (0.219999999f * fRec9[0])) + (0.140000001f * fRec10[0])) + (0.0799999982f * fRec11[0])) + (0.180000007f * fRec12[0]))))));
			fVec2[0] = fTemp6;
			float fTempFTZ9 = ((fConst7 * fVec2[1]) - (fConst49 * ((fConst50 * fRec1[1]) - (fConst5 * fTemp6))));
			fRec1[0] = ((std::fabs(fTempFTZ9) > 1.17549435e-38f) ? fTempFTZ9 : 0.0f);
			float fTempFTZ10 = (0.0f - (fConst2 * ((fConst3 * fRec0[1]) - (fRec1[0] + fRec1[1]))));
			fRec0[0] = ((std::fabs(fTempFTZ10) > 1.17549435e-38f) ? fTempFTZ10 : 0.0f);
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
			fRec12[2] = fRec12[1];
			fRec12[1] = fRec12[0];
			fVec2[1] = fVec2[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
