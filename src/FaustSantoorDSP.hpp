/* ------------------------------------------------------------
copyright: "Copyright (c) 2026 Shashank Khare, MIT License"
name: "santoor"
Code generated with Faust 2.37.3 (https://faust.grame.fr)
Compilation options: -lang cpp -es 1 -single -ftz 1
------------------------------------------------------------ */

#ifndef  __FaustSantoorDSP_H__
#define  __FaustSantoorDSP_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

/* link with : "" */
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <float.h>
#include <math.h>

static float FaustSantoorDSP_faustpower2_f(float value) {
	return (value * value);
}

#ifndef FAUSTCLASS 
#define FAUSTCLASS FaustSantoorDSP
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

class FaustSantoorDSP : public dsp {
	
 private:
	
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fConst2;
	float fRec1[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst4;
	float fConst5;
	float fConst7;
	float fConst9;
	float fConst13;
	float fConst14;
	float fConst18;
	float fConst20;
	float fConst24;
	float fConst25;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fConst26;
	float fRec9[2];
	float fConst27;
	float fConst28;
	float fConst29;
	float fConst30;
	float fConst31;
	float fConst32;
	float fConst33;
	float fConst34;
	float fConst35;
	float fConst36;
	float fConst37;
	float fConst38;
	float fConst39;
	float fConst40;
	float fConst41;
	int iVec1[2];
	float fRec8[2];
	float fConst42;
	float fRec10[2];
	int iRec11[2];
	float fConst43;
	float fConst44;
	float fConst45;
	float fRec7[3];
	float fConst49;
	float fConst50;
	float fConst51;
	float fConst52;
	float fConst53;
	float fRec12[3];
	float fConst54;
	float fRec15[2];
	float fVec2[2];
	float fRec14[2];
	float fConst55;
	float fConst56;
	float fRec16[2];
	float fRec17[3];
	int IOTA;
	float fRec13[2048];
	float fConst57;
	float fRec20[2];
	float fVec3[2];
	float fRec19[2];
	float fRec18[2048];
	float fConst58;
	float fRec23[2];
	float fVec4[2];
	float fRec22[2];
	float fRec21[2048];
	float fVec5[256];
	float fConst59;
	float fConst60;
	float fRec6[3];
	float fConst61;
	float fConst62;
	float fConst63;
	float fConst64;
	float fRec5[3];
	float fConst68;
	float fConst69;
	float fConst70;
	float fConst71;
	float fConst72;
	float fRec24[3];
	float fConst76;
	float fConst77;
	float fConst78;
	float fConst79;
	float fConst80;
	float fRec25[3];
	float fConst85;
	float fConst86;
	float fConst87;
	float fConst88;
	float fRec26[3];
	float fConst93;
	float fConst94;
	float fConst95;
	float fConst96;
	float fRec27[3];
	float fConst97;
	float fConst102;
	float fConst103;
	float fConst104;
	float fConst105;
	float fRec28[3];
	float fConst110;
	float fConst111;
	float fConst112;
	float fConst113;
	float fRec29[3];
	float fConst114;
	float fConst115;
	float fConst116;
	float fConst117;
	float fVec6[2];
	float fConst118;
	float fConst119;
	float fRec4[2];
	float fRec3[2];
	float fConst120;
	float fVec7[2];
	float fRec30[2];
	float fConst121;
	float fConst122;
	float fRec31[2];
	float fRec2[2048];
	float fVec8[2];
	float fRec33[2];
	float fRec32[2048];
	float fVec9[2];
	float fRec35[2];
	float fRec34[2048];
	float fVec10[2];
	float fRec37[2];
	float fRec36[2048];
	float fVec11[2];
	float fRec0[2];
	
 public:
	
	void metadata(Meta* m) { 
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "0.2");
		m->declare("compile_options", "-lang cpp -es 1 -single -ftz 1");
		m->declare("copyright", "Copyright (c) 2026 Shashank Khare, MIT License");
		m->declare("delays.lib/name", "Faust Delay Library");
		m->declare("delays.lib/version", "0.1");
		m->declare("filename", "santoor.dsp");
		m->declare("filters.lib/allpassnn:author", "Julius O. Smith III");
		m->declare("filters.lib/allpassnn:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/allpassnn:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/dcblocker:author", "Julius O. Smith III");
		m->declare("filters.lib/dcblocker:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/dcblocker:license", "MIT-style STK-4.3 license");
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
		m->declare("filters.lib/pole:author", "Julius O. Smith III");
		m->declare("filters.lib/pole:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/pole:license", "MIT-style STK-4.3 license");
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
		m->declare("filters.lib/zero:author", "Julius O. Smith III");
		m->declare("filters.lib/zero:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/zero:license", "MIT-style STK-4.3 license");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LGPL with exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.5");
		m->declare("name", "santoor");
		m->declare("noises.lib/name", "Faust Noise Generator Library");
		m->declare("noises.lib/version", "0.1");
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
		fConst1 = (44.0999985f / fConst0);
		fConst2 = (1.0f - fConst1);
		float fConst3 = (1.0f / std::tan((23561.9453f / fConst0)));
		fConst4 = (1.0f / (fConst3 + 1.0f));
		fConst5 = (1.0f - fConst3);
		float fConst6 = std::tan((439.822968f / fConst0));
		fConst7 = (1.0f / fConst6);
		float fConst8 = (fConst7 + 1.0f);
		fConst9 = (0.0f - (1.0f / (fConst6 * fConst8)));
		float fConst10 = std::tan((15079.6445f / fConst0));
		float fConst11 = (1.0f / fConst10);
		float fConst12 = (((fConst11 + 0.25f) / fConst10) + 1.0f);
		fConst13 = (0.0799999982f / (fConst10 * fConst12));
		fConst14 = (0.0f - fConst13);
		float fConst15 = std::tan((486.946869f / fConst0));
		float fConst16 = (1.0f / fConst15);
		float fConst17 = (((fConst16 + 1.41421354f) / fConst15) + 1.0f);
		fConst18 = (1.0f / fConst17);
		float fConst19 = FaustSantoorDSP_faustpower2_f(fConst15);
		fConst20 = (1.0f / fConst19);
		float fConst21 = std::tan((2324.77856f / fConst0));
		float fConst22 = (1.0f / fConst21);
		float fConst23 = (((fConst22 + 0.166666672f) / fConst21) + 1.0f);
		fConst24 = (0.699999988f / (fConst21 * fConst23));
		fConst25 = (0.0f - fConst24);
		fConst26 = (4.0f * fConst0);
		fConst27 = float(int((0.115000002f * fConst0)));
		fConst28 = float(int((0.207000002f * fConst0)));
		fConst29 = float(int((0.280999988f * fConst0)));
		fConst30 = float(int((0.340000004f * fConst0)));
		fConst31 = float(int((0.386999995f * fConst0)));
		fConst32 = float(int((0.425000012f * fConst0)));
		fConst33 = (0.140000001f * fConst0);
		fConst34 = float(int(fConst33));
		fConst35 = float(int((0.254000008f * fConst0)));
		fConst36 = float(int((0.345999986f * fConst0)));
		fConst37 = float(int((0.421000004f * fConst0)));
		fConst38 = float(int((0.481999993f * fConst0)));
		fConst39 = float(int((0.532000005f * fConst0)));
		fConst40 = float(int((0.573000014f * fConst0)));
		fConst41 = float(int((0.606000006f * fConst0)));
		fConst42 = (0.620000005f * fConst0);
		fConst43 = (1.0f / fConst23);
		fConst44 = (((fConst22 + -0.166666672f) / fConst21) + 1.0f);
		fConst45 = (2.0f * (1.0f - (1.0f / FaustSantoorDSP_faustpower2_f(fConst21))));
		float fConst46 = std::tan((1115.26538f / fConst0));
		float fConst47 = (1.0f / fConst46);
		float fConst48 = (((fConst47 + 0.200000003f) / fConst46) + 1.0f);
		fConst49 = (1.0f / (fConst46 * fConst48));
		fConst50 = (0.0f - fConst49);
		fConst51 = (1.0f / fConst48);
		fConst52 = (((fConst47 + -0.200000003f) / fConst46) + 1.0f);
		fConst53 = (2.0f * (1.0f - (1.0f / FaustSantoorDSP_faustpower2_f(fConst46))));
		fConst54 = (3.14159274f / fConst0);
		fConst55 = std::exp((0.0f - (125.0f / fConst0)));
		fConst56 = (1.0f - fConst55);
		fConst57 = (0.99930048f * fConst0);
		fConst58 = (1.00070047f * fConst0);
		fConst59 = (((fConst16 + -1.41421354f) / fConst15) + 1.0f);
		fConst60 = (2.0f * (1.0f - fConst20));
		fConst61 = (0.0f - (2.0f / fConst19));
		fConst62 = (1.0f / fConst12);
		fConst63 = (((fConst11 + -0.25f) / fConst10) + 1.0f);
		fConst64 = (2.0f * (1.0f - (1.0f / FaustSantoorDSP_faustpower2_f(fConst10))));
		float fConst65 = std::tan((10524.335f / fConst0));
		float fConst66 = (1.0f / fConst65);
		float fConst67 = (((fConst66 + 0.222222224f) / fConst65) + 1.0f);
		fConst68 = (0.119999997f / (fConst65 * fConst67));
		fConst69 = (0.0f - fConst68);
		fConst70 = (1.0f / fConst67);
		fConst71 = (((fConst66 + -0.222222224f) / fConst65) + 1.0f);
		fConst72 = (2.0f * (1.0f - (1.0f / FaustSantoorDSP_faustpower2_f(fConst65))));
		float fConst73 = std::tan((5811.94629f / fConst0));
		float fConst74 = (1.0f / fConst73);
		float fConst75 = (((fConst74 + 0.166666672f) / fConst73) + 1.0f);
		fConst76 = (0.150000006f / (fConst73 * fConst75));
		fConst77 = (0.0f - fConst76);
		fConst78 = (1.0f / fConst75);
		fConst79 = (((fConst74 + -0.166666672f) / fConst73) + 1.0f);
		fConst80 = (2.0f * (1.0f - (1.0f / FaustSantoorDSP_faustpower2_f(fConst73))));
		float fConst81 = std::tan((1696.46008f / fConst0));
		float fConst82 = (1.0f / fConst81);
		float fConst83 = (((fConst82 + 0.181818187f) / fConst81) + 1.0f);
		float fConst84 = (fConst81 * fConst83);
		fConst85 = (1.0f / fConst84);
		fConst86 = (1.0f / fConst83);
		fConst87 = (((fConst82 + -0.181818187f) / fConst81) + 1.0f);
		fConst88 = (2.0f * (1.0f - (1.0f / FaustSantoorDSP_faustpower2_f(fConst81))));
		float fConst89 = std::tan((3895.57495f / fConst0));
		float fConst90 = (1.0f / fConst89);
		float fConst91 = (((fConst90 + 0.142857149f) / fConst89) + 1.0f);
		float fConst92 = (fConst89 * fConst91);
		fConst93 = (1.0f / fConst92);
		fConst94 = (1.0f / fConst91);
		fConst95 = (((fConst90 + -0.142857149f) / fConst89) + 1.0f);
		fConst96 = (2.0f * (1.0f - (1.0f / FaustSantoorDSP_faustpower2_f(fConst89))));
		fConst97 = (0.0f - (0.180000007f / fConst92));
		float fConst98 = std::tan((1083.84949f / fConst0));
		float fConst99 = (1.0f / fConst98);
		float fConst100 = (((fConst99 + 0.222222224f) / fConst98) + 1.0f);
		float fConst101 = (fConst98 * fConst100);
		fConst102 = (1.0f / fConst101);
		fConst103 = (1.0f / fConst100);
		fConst104 = (((fConst99 + -0.222222224f) / fConst98) + 1.0f);
		fConst105 = (2.0f * (1.0f - (1.0f / FaustSantoorDSP_faustpower2_f(fConst98))));
		float fConst106 = std::tan((2560.39795f / fConst0));
		float fConst107 = (1.0f / fConst106);
		float fConst108 = (((fConst107 + 0.15384616f) / fConst106) + 1.0f);
		float fConst109 = (fConst106 * fConst108);
		fConst110 = (1.0f / fConst109);
		fConst111 = (1.0f / fConst108);
		fConst112 = (((fConst107 + -0.15384616f) / fConst106) + 1.0f);
		fConst113 = (2.0f * (1.0f - (1.0f / FaustSantoorDSP_faustpower2_f(fConst106))));
		fConst114 = (0.0f - (0.200000003f / fConst109));
		fConst115 = (0.0f - (0.180000007f / fConst84));
		fConst116 = (0.419999987f / fConst17);
		fConst117 = (0.0f - (0.200000003f / fConst101));
		fConst118 = (1.0f / fConst8);
		fConst119 = (1.0f - fConst7);
		fConst120 = (0.419999987f * fConst0);
		fConst121 = std::exp((0.0f - (100.0f / fConst0)));
		fConst122 = (1.0f - fConst121);
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fHslider2 = FAUSTFLOAT(440.0f);
		fHslider3 = FAUSTFLOAT(0.0f);
		fHslider4 = FAUSTFLOAT(0.80000000000000004f);
		fEntry0 = FAUSTFLOAT(0.0f);
		fButton0 = FAUSTFLOAT(0.0f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; (l0 < 2); l0 = (l0 + 1)) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; (l1 < 2); l1 = (l1 + 1)) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; (l2 < 2); l2 = (l2 + 1)) {
			fRec9[l2] = 0.0f;
		}
		for (int l3 = 0; (l3 < 2); l3 = (l3 + 1)) {
			iVec1[l3] = 0;
		}
		for (int l4 = 0; (l4 < 2); l4 = (l4 + 1)) {
			fRec8[l4] = 0.0f;
		}
		for (int l5 = 0; (l5 < 2); l5 = (l5 + 1)) {
			fRec10[l5] = 0.0f;
		}
		for (int l6 = 0; (l6 < 2); l6 = (l6 + 1)) {
			iRec11[l6] = 0;
		}
		for (int l7 = 0; (l7 < 3); l7 = (l7 + 1)) {
			fRec7[l7] = 0.0f;
		}
		for (int l8 = 0; (l8 < 3); l8 = (l8 + 1)) {
			fRec12[l8] = 0.0f;
		}
		for (int l9 = 0; (l9 < 2); l9 = (l9 + 1)) {
			fRec15[l9] = 0.0f;
		}
		for (int l10 = 0; (l10 < 2); l10 = (l10 + 1)) {
			fVec2[l10] = 0.0f;
		}
		for (int l11 = 0; (l11 < 2); l11 = (l11 + 1)) {
			fRec14[l11] = 0.0f;
		}
		for (int l12 = 0; (l12 < 2); l12 = (l12 + 1)) {
			fRec16[l12] = 0.0f;
		}
		for (int l13 = 0; (l13 < 3); l13 = (l13 + 1)) {
			fRec17[l13] = 0.0f;
		}
		IOTA = 0;
		for (int l14 = 0; (l14 < 2048); l14 = (l14 + 1)) {
			fRec13[l14] = 0.0f;
		}
		for (int l15 = 0; (l15 < 2); l15 = (l15 + 1)) {
			fRec20[l15] = 0.0f;
		}
		for (int l16 = 0; (l16 < 2); l16 = (l16 + 1)) {
			fVec3[l16] = 0.0f;
		}
		for (int l17 = 0; (l17 < 2); l17 = (l17 + 1)) {
			fRec19[l17] = 0.0f;
		}
		for (int l18 = 0; (l18 < 2048); l18 = (l18 + 1)) {
			fRec18[l18] = 0.0f;
		}
		for (int l19 = 0; (l19 < 2); l19 = (l19 + 1)) {
			fRec23[l19] = 0.0f;
		}
		for (int l20 = 0; (l20 < 2); l20 = (l20 + 1)) {
			fVec4[l20] = 0.0f;
		}
		for (int l21 = 0; (l21 < 2); l21 = (l21 + 1)) {
			fRec22[l21] = 0.0f;
		}
		for (int l22 = 0; (l22 < 2048); l22 = (l22 + 1)) {
			fRec21[l22] = 0.0f;
		}
		for (int l23 = 0; (l23 < 256); l23 = (l23 + 1)) {
			fVec5[l23] = 0.0f;
		}
		for (int l24 = 0; (l24 < 3); l24 = (l24 + 1)) {
			fRec6[l24] = 0.0f;
		}
		for (int l25 = 0; (l25 < 3); l25 = (l25 + 1)) {
			fRec5[l25] = 0.0f;
		}
		for (int l26 = 0; (l26 < 3); l26 = (l26 + 1)) {
			fRec24[l26] = 0.0f;
		}
		for (int l27 = 0; (l27 < 3); l27 = (l27 + 1)) {
			fRec25[l27] = 0.0f;
		}
		for (int l28 = 0; (l28 < 3); l28 = (l28 + 1)) {
			fRec26[l28] = 0.0f;
		}
		for (int l29 = 0; (l29 < 3); l29 = (l29 + 1)) {
			fRec27[l29] = 0.0f;
		}
		for (int l30 = 0; (l30 < 3); l30 = (l30 + 1)) {
			fRec28[l30] = 0.0f;
		}
		for (int l31 = 0; (l31 < 3); l31 = (l31 + 1)) {
			fRec29[l31] = 0.0f;
		}
		for (int l32 = 0; (l32 < 2); l32 = (l32 + 1)) {
			fVec6[l32] = 0.0f;
		}
		for (int l33 = 0; (l33 < 2); l33 = (l33 + 1)) {
			fRec4[l33] = 0.0f;
		}
		for (int l34 = 0; (l34 < 2); l34 = (l34 + 1)) {
			fRec3[l34] = 0.0f;
		}
		for (int l35 = 0; (l35 < 2); l35 = (l35 + 1)) {
			fVec7[l35] = 0.0f;
		}
		for (int l36 = 0; (l36 < 2); l36 = (l36 + 1)) {
			fRec30[l36] = 0.0f;
		}
		for (int l37 = 0; (l37 < 2); l37 = (l37 + 1)) {
			fRec31[l37] = 0.0f;
		}
		for (int l38 = 0; (l38 < 2048); l38 = (l38 + 1)) {
			fRec2[l38] = 0.0f;
		}
		for (int l39 = 0; (l39 < 2); l39 = (l39 + 1)) {
			fVec8[l39] = 0.0f;
		}
		for (int l40 = 0; (l40 < 2); l40 = (l40 + 1)) {
			fRec33[l40] = 0.0f;
		}
		for (int l41 = 0; (l41 < 2048); l41 = (l41 + 1)) {
			fRec32[l41] = 0.0f;
		}
		for (int l42 = 0; (l42 < 2); l42 = (l42 + 1)) {
			fVec9[l42] = 0.0f;
		}
		for (int l43 = 0; (l43 < 2); l43 = (l43 + 1)) {
			fRec35[l43] = 0.0f;
		}
		for (int l44 = 0; (l44 < 2048); l44 = (l44 + 1)) {
			fRec34[l44] = 0.0f;
		}
		for (int l45 = 0; (l45 < 2); l45 = (l45 + 1)) {
			fVec10[l45] = 0.0f;
		}
		for (int l46 = 0; (l46 < 2); l46 = (l46 + 1)) {
			fRec37[l46] = 0.0f;
		}
		for (int l47 = 0; (l47 < 2048); l47 = (l47 + 1)) {
			fRec36[l47] = 0.0f;
		}
		for (int l48 = 0; (l48 < 2); l48 = (l48 + 1)) {
			fVec11[l48] = 0.0f;
		}
		for (int l49 = 0; (l49 < 2); l49 = (l49 + 1)) {
			fRec0[l49] = 0.0f;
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
	
	virtual FaustSantoorDSP* clone() {
		return new FaustSantoorDSP();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("santoor");
		ui_interface->addHorizontalSlider("calibration", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(-100.0f), FAUSTFLOAT(100.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(440.0f), FAUSTFLOAT(130.0f), FAUSTFLOAT(1046.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->addNumEntry("strike", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("sympathetic", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("velocity", &fHslider4, FAUSTFLOAT(0.800000012f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = (17.5f * float(fHslider0));
		float fSlow1 = (fConst1 * float(fHslider1));
		float fSlow2 = (float(fHslider2) * std::pow(2.0f, (0.000833333354f * float(fHslider3))));
		float fSlow3 = (0.5f * fSlow2);
		float fSlow4 = ((fSlow3 >= 130.0f) ? 1.0f : 0.0f);
		float fSlow5 = float(fHslider4);
		float fSlow6 = (5.02914203e-11f * fSlow5);
		float fSlow7 = float(fEntry0);
		int iSlow8 = (fSlow7 >= 1.5f);
		int iSlow9 = (fSlow7 >= 0.5f);
		float fSlow10 = float(fButton0);
		int iSlow11 = (fSlow10 > 0.0f);
		float fSlow12 = std::max<float>(10.0f, std::min<float>(96.0f, (fConst42 / fSlow2)));
		float fSlow13 = (1.0f / fSlow12);
		float fSlow14 = (1.0f / std::tan((fConst54 * std::min<float>(16000.0f, ((9.0f * fSlow2) + 4800.0f)))));
		float fSlow15 = (1.0f / (fSlow14 + 1.0f));
		float fSlow16 = (1.0f - fSlow14);
		float fSlow17 = (0.0549999997f * std::max<float>(0.0f, (1.0f - (0.000384615385f * fSlow2))));
		float fSlow18 = std::sin(fSlow17);
		float fSlow19 = std::max<float>(2.0f, ((fConst0 / fSlow2) + -1.85000002f));
		float fSlow20 = std::floor(fSlow19);
		float fSlow21 = (fSlow20 + (1.0f - fSlow19));
		int iSlow22 = int(fSlow19);
		int iSlow23 = (std::min<int>(4097, std::max<int>(0, iSlow22)) + 1);
		float fSlow24 = (fSlow19 - fSlow20);
		int iSlow25 = (std::min<int>(4097, std::max<int>(0, (iSlow22 + 1))) + 1);
		float fSlow26 = std::cos(fSlow17);
		int iSlow27 = iSlow11;
		float fElse5 = std::max<float>(1.89999998f, (3.4000001f - (0.00124282984f * fSlow2)));
		float fSlow28 = (fConst56 * (iSlow27 ? fElse5 : 0.0599999987f));
		float fSlow29 = (6500.0f * fSlow5);
		float fSlow30 = (1.0f / std::tan((fConst54 * std::min<float>(16000.0f, ((9.00629997f * fSlow2) + 4800.0f)))));
		float fSlow31 = (1.0f / (fSlow30 + 1.0f));
		float fSlow32 = (1.0f - fSlow30);
		float fSlow33 = (0.0549999997f * std::max<float>(0.0f, (1.0f - (0.000384884625f * fSlow2))));
		float fSlow34 = std::sin(fSlow33);
		float fSlow35 = std::max<float>(2.0f, ((fConst57 / fSlow2) + -1.85000002f));
		float fSlow36 = std::floor(fSlow35);
		float fSlow37 = (fSlow36 + (1.0f - fSlow35));
		int iSlow38 = int(fSlow35);
		int iSlow39 = (std::min<int>(4097, std::max<int>(0, iSlow38)) + 1);
		float fSlow40 = (fSlow35 - fSlow36);
		int iSlow41 = (std::min<int>(4097, std::max<int>(0, (iSlow38 + 1))) + 1);
		float fSlow42 = std::cos(fSlow33);
		float fSlow43 = (1.0f / std::tan((fConst54 * std::min<float>(16000.0f, ((8.99370003f * fSlow2) + 4800.0f)))));
		float fSlow44 = (1.0f / (fSlow43 + 1.0f));
		float fSlow45 = (1.0f - fSlow43);
		float fSlow46 = (0.0549999997f * std::max<float>(0.0f, (1.0f - (0.000384346145f * fSlow2))));
		float fSlow47 = std::sin(fSlow46);
		float fSlow48 = std::max<float>(2.0f, ((fConst58 / fSlow2) + -1.85000002f));
		float fSlow49 = std::floor(fSlow48);
		float fSlow50 = (fSlow49 + (1.0f - fSlow48));
		int iSlow51 = int(fSlow48);
		int iSlow52 = (std::min<int>(4097, std::max<int>(0, iSlow51)) + 1);
		float fSlow53 = (fSlow48 - fSlow49);
		int iSlow54 = (std::min<int>(4097, std::max<int>(0, (iSlow51 + 1))) + 1);
		float fSlow55 = std::cos(fSlow46);
		float fSlow56 = std::max<float>(1.5f, (fConst33 / fSlow2));
		float fSlow57 = std::floor(fSlow56);
		float fSlow58 = (fSlow57 + (1.0f - fSlow56));
		int iSlow59 = int(fSlow56);
		int iSlow60 = std::min<int>(1025, std::max<int>(0, iSlow59));
		float fSlow61 = (fSlow56 - fSlow57);
		int iSlow62 = std::min<int>(1025, std::max<int>(0, (iSlow59 + 1)));
		float fSlow63 = std::max<float>(100.0f, std::min<float>(fConst120, fSlow3));
		float fSlow64 = (1.0f / std::tan((fConst54 * std::min<float>(14000.0f, ((4.0f * fSlow63) + 3200.0f)))));
		float fSlow65 = (1.0f / (fSlow64 + 1.0f));
		float fSlow66 = (1.0f - fSlow64);
		float fSlow67 = std::max<float>(2.0f, ((fConst0 / fSlow63) + -1.0f));
		float fSlow68 = std::floor(fSlow67);
		float fSlow69 = (fSlow68 + (1.0f - fSlow67));
		int iSlow70 = int(fSlow67);
		int iSlow71 = (std::min<int>(4097, std::max<int>(0, iSlow70)) + 1);
		float fSlow72 = (fSlow67 - fSlow68);
		int iSlow73 = (std::min<int>(4097, std::max<int>(0, (iSlow70 + 1))) + 1);
		float fSlow74 = (fConst122 * (iSlow27 ? 2.20000005f : 0.0799999982f));
		float fSlow75 = std::max<float>(100.0f, std::min<float>(fConst120, fSlow2));
		float fSlow76 = (1.0f / std::tan((fConst54 * std::min<float>(14000.0f, ((4.0f * fSlow75) + 3200.0f)))));
		float fSlow77 = (1.0f / (fSlow76 + 1.0f));
		float fSlow78 = (1.0f - fSlow76);
		float fSlow79 = std::max<float>(2.0f, ((fConst0 / fSlow75) + -1.0f));
		float fSlow80 = std::floor(fSlow79);
		float fSlow81 = (fSlow80 + (1.0f - fSlow79));
		int iSlow82 = int(fSlow79);
		int iSlow83 = (std::min<int>(4097, std::max<int>(0, iSlow82)) + 1);
		float fSlow84 = (fSlow79 - fSlow80);
		int iSlow85 = (std::min<int>(4097, std::max<int>(0, (iSlow82 + 1))) + 1);
		float fSlow86 = std::max<float>(100.0f, std::min<float>(fConst120, (2.0f * fSlow2)));
		float fSlow87 = (1.0f / std::tan((fConst54 * std::min<float>(14000.0f, ((4.0f * fSlow86) + 3200.0f)))));
		float fSlow88 = (1.0f / (fSlow87 + 1.0f));
		float fSlow89 = (1.0f - fSlow87);
		float fSlow90 = std::max<float>(2.0f, ((fConst0 / fSlow86) + -1.0f));
		float fSlow91 = std::floor(fSlow90);
		float fSlow92 = (fSlow91 + (1.0f - fSlow90));
		int iSlow93 = int(fSlow90);
		int iSlow94 = (std::min<int>(4097, std::max<int>(0, iSlow93)) + 1);
		float fSlow95 = (fSlow90 - fSlow91);
		int iSlow96 = (std::min<int>(4097, std::max<int>(0, (iSlow93 + 1))) + 1);
		float fSlow97 = std::max<float>(100.0f, std::min<float>(fConst120, (3.0f * fSlow2)));
		float fSlow98 = (1.0f / std::tan((fConst54 * std::min<float>(14000.0f, ((4.0f * fSlow97) + 3200.0f)))));
		float fSlow99 = (1.0f / (fSlow98 + 1.0f));
		float fSlow100 = (1.0f - fSlow98);
		float fSlow101 = std::max<float>(2.0f, ((fConst0 / fSlow97) + -1.0f));
		float fSlow102 = std::floor(fSlow101);
		float fSlow103 = (fSlow102 + (1.0f - fSlow101));
		int iSlow104 = int(fSlow101);
		int iSlow105 = (std::min<int>(4097, std::max<int>(0, iSlow104)) + 1);
		float fSlow106 = (fSlow101 - fSlow102);
		int iSlow107 = (std::min<int>(4097, std::max<int>(0, (iSlow104 + 1))) + 1);
		for (int i0 = 0; (i0 < count); i0 = (i0 + 1)) {
			float fTempFTZ0 = (fSlow1 + (fConst2 * fRec1[1]));
			fRec1[0] = ((std::fabs(fTempFTZ0) > 1.17549435e-38f) ? fTempFTZ0 : 0.0f);
			fVec0[0] = fSlow10;
			int iTemp0 = ((fSlow10 - fVec0[1]) > 0.0f);
			float fTemp1 = float(iTemp0);
			float fThen1 = std::min<float>(fConst26, (fRec9[1] + 1.0f));
			float fTempFTZ1 = (iTemp0 ? 0.0f : fThen1);
			fRec9[0] = ((std::fabs(fTempFTZ1) > 1.17549435e-38f) ? fTempFTZ1 : 0.0f);
			float fElse2 = ((((((fTemp1 + (0.579999983f * float((iSlow11 * (std::fabs((fRec9[0] - fConst27)) < 0.5f))))) + (0.379999995f * float((iSlow11 * (std::fabs((fRec9[0] - fConst28)) < 0.5f))))) + (0.25f * float((iSlow11 * (std::fabs((fRec9[0] - fConst29)) < 0.5f))))) + (0.170000002f * float((iSlow11 * (std::fabs((fRec9[0] - fConst30)) < 0.5f))))) + (0.109999999f * float((iSlow11 * (std::fabs((fRec9[0] - fConst31)) < 0.5f))))) + (0.0700000003f * float((iSlow11 * (std::fabs((fRec9[0] - fConst32)) < 0.5f)))));
			float fThen3 = (iSlow9 ? fElse2 : fTemp1);
			float fElse3 = ((((((((fTemp1 + (0.649999976f * float((iSlow11 * (std::fabs((fRec9[0] - fConst34)) < 0.5f))))) + (0.460000008f * float((iSlow11 * (std::fabs((fRec9[0] - fConst35)) < 0.5f))))) + (0.330000013f * float((iSlow11 * (std::fabs((fRec9[0] - fConst36)) < 0.5f))))) + (0.239999995f * float((iSlow11 * (std::fabs((fRec9[0] - fConst37)) < 0.5f))))) + (0.170000002f * float((iSlow11 * (std::fabs((fRec9[0] - fConst38)) < 0.5f))))) + (0.119999997f * float((iSlow11 * (std::fabs((fRec9[0] - fConst39)) < 0.5f))))) + (0.0799999982f * float((iSlow11 * (std::fabs((fRec9[0] - fConst40)) < 0.5f))))) + (0.0500000007f * float((iSlow11 * (std::fabs((fRec9[0] - fConst41)) < 0.5f)))));
			float fTemp2 = (iSlow8 ? fElse3 : fThen3);
			int iTemp3 = (fTemp2 > 0.00100000005f);
			iVec1[0] = iTemp3;
			int iTemp4 = ((iVec1[1] <= 0) & (iTemp3 > 0));
			float fTempFTZ2 = ((fRec8[1] * float((1 - iTemp4))) + (fTemp2 * float(iTemp4)));
			fRec8[0] = ((std::fabs(fTempFTZ2) > 1.17549435e-38f) ? fTempFTZ2 : 0.0f);
			float fThen4 = std::max<float>(0.0f, (fRec10[1] + -1.0f));
			float fTempFTZ3 = ((float(iTemp3) > 0.0f) ? fSlow12 : fThen4);
			fRec10[0] = ((std::fabs(fTempFTZ3) > 1.17549435e-38f) ? fTempFTZ3 : 0.0f);
			float fTemp5 = (fRec8[0] * float((fRec10[0] > 0.0f)));
			iRec11[0] = ((1103515245 * iRec11[1]) + 12345);
			float fTemp6 = float(iRec11[0]);
			float fTemp7 = std::sin((3.14159274f * (1.0f - (fSlow13 * fRec10[0]))));
			float fTemp8 = (fSlow6 * ((fTemp5 * fTemp6) * fTemp7));
			float fTempFTZ4 = (fTemp8 - (fConst43 * ((fConst44 * fRec7[2]) + (fConst45 * fRec7[1]))));
			fRec7[0] = ((std::fabs(fTempFTZ4) > 1.17549435e-38f) ? fTempFTZ4 : 0.0f);
			float fTempFTZ5 = (fTemp8 - (fConst51 * ((fConst52 * fRec12[2]) + (fConst53 * fRec12[1]))));
			fRec12[0] = ((std::fabs(fTempFTZ5) > 1.17549435e-38f) ? fTempFTZ5 : 0.0f);
			float fTemp9 = ((fSlow21 * fRec13[((IOTA - iSlow23) & 2047)]) + (fSlow24 * fRec13[((IOTA - iSlow25) & 2047)]));
			float fTempFTZ6 = ((fSlow26 * fTemp9) - (fSlow18 * fRec15[1]));
			fRec15[0] = ((std::fabs(fTempFTZ6) > 1.17549435e-38f) ? fTempFTZ6 : 0.0f);
			float fTemp10 = ((fSlow18 * fTemp9) + (fSlow26 * fRec15[1]));
			fVec2[0] = fTemp10;
			float fTempFTZ7 = (0.0f - (fSlow15 * ((fSlow16 * fRec14[1]) - (fTemp10 + fVec2[1]))));
			fRec14[0] = ((std::fabs(fTempFTZ7) > 1.17549435e-38f) ? fTempFTZ7 : 0.0f);
			float fTempFTZ8 = ((fConst55 * fRec16[1]) + fSlow28);
			fRec16[0] = ((std::fabs(fTempFTZ8) > 1.17549435e-38f) ? fTempFTZ8 : 0.0f);
			float fTemp11 = std::pow(0.00100000005f, (1.0f / std::max<float>(1.0f, (fSlow2 * fRec16[0]))));
			float fTemp12 = std::tan((fConst54 * ((fSlow29 * fRec8[0]) + 1800.0f)));
			float fTemp13 = (1.0f / fTemp12);
			float fTemp14 = (((fTemp13 + 1.41421354f) / fTemp12) + 1.0f);
			float fTempFTZ9 = ((fSlow5 * ((fTemp5 * fTemp7) * ((1.11758706e-10f * fTemp6) + 0.800000012f))) - (((fRec17[2] * (((fTemp13 + -1.41421354f) / fTemp12) + 1.0f)) + (2.0f * (fRec17[1] * (1.0f - (1.0f / FaustSantoorDSP_faustpower2_f(fTemp12)))))) / fTemp14));
			fRec17[0] = ((std::fabs(fTempFTZ9) > 1.17549435e-38f) ? fTempFTZ9 : 0.0f);
			float fTemp15 = ((fRec17[2] + (fRec17[0] + (2.0f * fRec17[1]))) / fTemp14);
			float fTempFTZ10 = ((fRec14[0] * fTemp11) + fTemp15);
			fRec13[(IOTA & 2047)] = ((std::fabs(fTempFTZ10) > 1.17549435e-38f) ? fTempFTZ10 : 0.0f);
			float fTemp16 = ((fSlow37 * fRec18[((IOTA - iSlow39) & 2047)]) + (fSlow40 * fRec18[((IOTA - iSlow41) & 2047)]));
			float fTempFTZ11 = ((fSlow42 * fTemp16) - (fSlow34 * fRec20[1]));
			fRec20[0] = ((std::fabs(fTempFTZ11) > 1.17549435e-38f) ? fTempFTZ11 : 0.0f);
			float fTemp17 = ((fSlow34 * fTemp16) + (fSlow42 * fRec20[1]));
			fVec3[0] = fTemp17;
			float fTempFTZ12 = (0.0f - (fSlow31 * ((fSlow32 * fRec19[1]) - (fTemp17 + fVec3[1]))));
			fRec19[0] = ((std::fabs(fTempFTZ12) > 1.17549435e-38f) ? fTempFTZ12 : 0.0f);
			float fTempFTZ13 = (fTemp15 + (fRec19[0] * fTemp11));
			fRec18[(IOTA & 2047)] = ((std::fabs(fTempFTZ13) > 1.17549435e-38f) ? fTempFTZ13 : 0.0f);
			float fTemp18 = ((fSlow50 * fRec21[((IOTA - iSlow52) & 2047)]) + (fSlow53 * fRec21[((IOTA - iSlow54) & 2047)]));
			float fTempFTZ14 = ((fSlow55 * fTemp18) - (fSlow47 * fRec23[1]));
			fRec23[0] = ((std::fabs(fTempFTZ14) > 1.17549435e-38f) ? fTempFTZ14 : 0.0f);
			float fTemp19 = ((fSlow47 * fTemp18) + (fSlow55 * fRec23[1]));
			fVec4[0] = fTemp19;
			float fTempFTZ15 = (0.0f - (fSlow44 * ((fSlow45 * fRec22[1]) - (fTemp19 + fVec4[1]))));
			fRec22[0] = ((std::fabs(fTempFTZ15) > 1.17549435e-38f) ? fTempFTZ15 : 0.0f);
			float fTempFTZ16 = (fTemp15 + (fRec22[0] * fTemp11));
			fRec21[(IOTA & 2047)] = ((std::fabs(fTempFTZ16) > 1.17549435e-38f) ? fTempFTZ16 : 0.0f);
			float fTemp20 = (fRec13[((IOTA - 0) & 2047)] + (0.920000017f * (fRec18[((IOTA - 0) & 2047)] + fRec21[((IOTA - 0) & 2047)])));
			fVec5[(IOTA & 255)] = fTemp20;
			float fTempFTZ17 = (((fConst25 * fRec7[2]) + ((fConst24 * fRec7[0]) + ((fConst50 * fRec12[2]) + ((0.352112681f * fTemp20) + (fConst49 * fRec12[0]))))) - ((0.193661973f * ((fSlow58 * fVec5[((IOTA - iSlow60) & 255)]) + (fSlow61 * fVec5[((IOTA - iSlow62) & 255)]))) + (fConst18 * ((fConst59 * fRec6[2]) + (fConst60 * fRec6[1])))));
			fRec6[0] = ((std::fabs(fTempFTZ17) > 1.17549435e-38f) ? fTempFTZ17 : 0.0f);
			float fTemp21 = (((fConst20 * fRec6[0]) + (fConst61 * fRec6[1])) + (fConst20 * fRec6[2]));
			float fTemp22 = (fConst18 * fTemp21);
			float fTempFTZ18 = (fTemp22 - (fConst62 * ((fConst63 * fRec5[2]) + (fConst64 * fRec5[1]))));
			fRec5[0] = ((std::fabs(fTempFTZ18) > 1.17549435e-38f) ? fTempFTZ18 : 0.0f);
			float fTemp23 = (fConst14 * fRec5[2]);
			float fTempFTZ19 = (fTemp22 - (fConst70 * ((fConst71 * fRec24[2]) + (fConst72 * fRec24[1]))));
			fRec24[0] = ((std::fabs(fTempFTZ19) > 1.17549435e-38f) ? fTempFTZ19 : 0.0f);
			float fTemp24 = (fConst69 * fRec24[2]);
			float fTempFTZ20 = (fTemp22 - (fConst78 * ((fConst79 * fRec25[2]) + (fConst80 * fRec25[1]))));
			fRec25[0] = ((std::fabs(fTempFTZ20) > 1.17549435e-38f) ? fTempFTZ20 : 0.0f);
			float fTemp25 = (fConst77 * fRec25[2]);
			float fTempFTZ21 = (fTemp22 - (fConst86 * ((fConst87 * fRec26[2]) + (fConst88 * fRec26[1]))));
			fRec26[0] = ((std::fabs(fTempFTZ21) > 1.17549435e-38f) ? fTempFTZ21 : 0.0f);
			float fTempFTZ22 = (fTemp22 - (fConst94 * ((fConst95 * fRec27[2]) + (fConst96 * fRec27[1]))));
			fRec27[0] = ((std::fabs(fTempFTZ22) > 1.17549435e-38f) ? fTempFTZ22 : 0.0f);
			float fTemp26 = (0.180000007f * ((fConst85 * fRec26[0]) + (fConst93 * fRec27[0])));
			float fTemp27 = (fConst97 * fRec27[2]);
			float fTempFTZ23 = (fTemp22 - (fConst103 * ((fConst104 * fRec28[2]) + (fConst105 * fRec28[1]))));
			fRec28[0] = ((std::fabs(fTempFTZ23) > 1.17549435e-38f) ? fTempFTZ23 : 0.0f);
			float fTempFTZ24 = (fTemp22 - (fConst111 * ((fConst112 * fRec29[2]) + (fConst113 * fRec29[1]))));
			fRec29[0] = ((std::fabs(fTempFTZ24) > 1.17549435e-38f) ? fTempFTZ24 : 0.0f);
			float fTemp28 = (0.200000003f * ((fConst102 * fRec28[0]) + (fConst110 * fRec29[0])));
			float fTemp29 = (fConst114 * fRec29[2]);
			float fTemp30 = (fConst115 * fRec26[2]);
			float fTemp31 = (fConst116 * fTemp21);
			float fTemp32 = (fConst117 * fRec28[2]);
			float fTemp33 = (fConst76 * fRec25[0]);
			float fTemp34 = (fConst68 * fRec24[0]);
			float fTemp35 = (fConst13 * fRec5[0]);
			float fTemp36 = (fTemp23 + ((fTemp24 + ((fTemp25 + ((fTemp26 + (fTemp27 + (fTemp28 + (fTemp29 + (fTemp30 + (fTemp31 + fTemp32)))))) + fTemp33)) + fTemp34)) + fTemp35));
			fVec6[0] = fTemp36;
			float fTempFTZ25 = ((fConst9 * fVec6[1]) - (fConst118 * ((fConst119 * fRec4[1]) - (fConst7 * fTemp36))));
			fRec4[0] = ((std::fabs(fTempFTZ25) > 1.17549435e-38f) ? fTempFTZ25 : 0.0f);
			float fTempFTZ26 = (0.0f - (fConst4 * ((fConst5 * fRec3[1]) - (fRec4[0] + fRec4[1]))));
			fRec3[0] = ((std::fabs(fTempFTZ26) > 1.17549435e-38f) ? fTempFTZ26 : 0.0f);
			float fTemp37 = ((fSlow69 * fRec2[((IOTA - iSlow71) & 2047)]) + (fSlow72 * fRec2[((IOTA - iSlow73) & 2047)]));
			fVec7[0] = fTemp37;
			float fTempFTZ27 = (0.0f - (fSlow65 * ((fSlow66 * fRec30[1]) - (fTemp37 + fVec7[1]))));
			fRec30[0] = ((std::fabs(fTempFTZ27) > 1.17549435e-38f) ? fTempFTZ27 : 0.0f);
			float fTempFTZ28 = ((fConst121 * fRec31[1]) + fSlow74);
			fRec31[0] = ((std::fabs(fTempFTZ28) > 1.17549435e-38f) ? fTempFTZ28 : 0.0f);
			float fTempFTZ29 = (fRec3[0] + (fRec30[0] * std::pow(0.00100000005f, (1.0f / std::max<float>(1.0f, (fSlow63 * fRec31[0]))))));
			fRec2[(IOTA & 2047)] = ((std::fabs(fTempFTZ29) > 1.17549435e-38f) ? fTempFTZ29 : 0.0f);
			float fTemp38 = ((fSlow81 * fRec32[((IOTA - iSlow83) & 2047)]) + (fSlow84 * fRec32[((IOTA - iSlow85) & 2047)]));
			fVec8[0] = fTemp38;
			float fTempFTZ30 = (0.0f - (fSlow77 * ((fSlow78 * fRec33[1]) - (fTemp38 + fVec8[1]))));
			fRec33[0] = ((std::fabs(fTempFTZ30) > 1.17549435e-38f) ? fTempFTZ30 : 0.0f);
			float fTempFTZ31 = (fRec3[0] + (fRec33[0] * std::pow(0.00100000005f, (1.0f / std::max<float>(1.0f, (fSlow75 * fRec31[0]))))));
			fRec32[(IOTA & 2047)] = ((std::fabs(fTempFTZ31) > 1.17549435e-38f) ? fTempFTZ31 : 0.0f);
			float fTemp39 = ((fSlow92 * fRec34[((IOTA - iSlow94) & 2047)]) + (fSlow95 * fRec34[((IOTA - iSlow96) & 2047)]));
			fVec9[0] = fTemp39;
			float fTempFTZ32 = (0.0f - (fSlow88 * ((fSlow89 * fRec35[1]) - (fTemp39 + fVec9[1]))));
			fRec35[0] = ((std::fabs(fTempFTZ32) > 1.17549435e-38f) ? fTempFTZ32 : 0.0f);
			float fTempFTZ33 = (fRec3[0] + (fRec35[0] * std::pow(0.00100000005f, (1.0f / std::max<float>(1.0f, (fSlow86 * fRec31[0]))))));
			fRec34[(IOTA & 2047)] = ((std::fabs(fTempFTZ33) > 1.17549435e-38f) ? fTempFTZ33 : 0.0f);
			float fTemp40 = ((fSlow103 * fRec36[((IOTA - iSlow105) & 2047)]) + (fSlow106 * fRec36[((IOTA - iSlow107) & 2047)]));
			fVec10[0] = fTemp40;
			float fTempFTZ34 = (0.0f - (fSlow99 * ((fSlow100 * fRec37[1]) - (fTemp40 + fVec10[1]))));
			fRec37[0] = ((std::fabs(fTempFTZ34) > 1.17549435e-38f) ? fTempFTZ34 : 0.0f);
			float fTempFTZ35 = (fRec3[0] + (fRec37[0] * std::pow(0.00100000005f, (1.0f / std::max<float>(1.0f, (fSlow97 * fRec31[0]))))));
			fRec36[(IOTA & 2047)] = ((std::fabs(fTempFTZ35) > 1.17549435e-38f) ? fTempFTZ35 : 0.0f);
			float fTemp41 = (fRec1[0] * ((0.0250000004f * (fSlow4 * fRec2[((IOTA - 0) & 2047)])) + (((0.0549999997f * fRec32[((IOTA - 0) & 2047)]) + (0.0450000018f * fRec34[((IOTA - 0) & 2047)])) + (0.0280000009f * fRec36[((IOTA - 0) & 2047)]))));
			fVec11[0] = (fTemp36 + fTemp41);
			float fTempFTZ36 = ((fTemp41 + (fTemp23 + (fTemp35 + (fTemp24 + (fTemp34 + (fTemp25 + (fTemp33 + (fTemp26 + (fTemp27 + (fTemp28 + (fTemp29 + (fTemp30 + (fTemp32 + ((0.995000005f * fRec0[1]) + fTemp31)))))))))))))) - fVec11[1]);
			fRec0[0] = ((std::fabs(fTempFTZ36) > 1.17549435e-38f) ? fTempFTZ36 : 0.0f);
			output0[i0] = FAUSTFLOAT(float(tanhf(float((fSlow0 * fRec0[0])))));
			fRec1[1] = fRec1[0];
			fVec0[1] = fVec0[0];
			fRec9[1] = fRec9[0];
			iVec1[1] = iVec1[0];
			fRec8[1] = fRec8[0];
			fRec10[1] = fRec10[0];
			iRec11[1] = iRec11[0];
			fRec7[2] = fRec7[1];
			fRec7[1] = fRec7[0];
			fRec12[2] = fRec12[1];
			fRec12[1] = fRec12[0];
			fRec15[1] = fRec15[0];
			fVec2[1] = fVec2[0];
			fRec14[1] = fRec14[0];
			fRec16[1] = fRec16[0];
			fRec17[2] = fRec17[1];
			fRec17[1] = fRec17[0];
			IOTA = (IOTA + 1);
			fRec20[1] = fRec20[0];
			fVec3[1] = fVec3[0];
			fRec19[1] = fRec19[0];
			fRec23[1] = fRec23[0];
			fVec4[1] = fVec4[0];
			fRec22[1] = fRec22[0];
			fRec6[2] = fRec6[1];
			fRec6[1] = fRec6[0];
			fRec5[2] = fRec5[1];
			fRec5[1] = fRec5[0];
			fRec24[2] = fRec24[1];
			fRec24[1] = fRec24[0];
			fRec25[2] = fRec25[1];
			fRec25[1] = fRec25[0];
			fRec26[2] = fRec26[1];
			fRec26[1] = fRec26[0];
			fRec27[2] = fRec27[1];
			fRec27[1] = fRec27[0];
			fRec28[2] = fRec28[1];
			fRec28[1] = fRec28[0];
			fRec29[2] = fRec29[1];
			fRec29[1] = fRec29[0];
			fVec6[1] = fVec6[0];
			fRec4[1] = fRec4[0];
			fRec3[1] = fRec3[0];
			fVec7[1] = fVec7[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			fVec8[1] = fVec8[0];
			fRec33[1] = fRec33[0];
			fVec9[1] = fVec9[0];
			fRec35[1] = fRec35[0];
			fVec10[1] = fVec10[0];
			fRec37[1] = fRec37[0];
			fVec11[1] = fVec11[0];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
