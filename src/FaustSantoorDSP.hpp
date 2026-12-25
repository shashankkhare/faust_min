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
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	int fSampleRate;
	float fConst0;
	float fConst2;
	float fConst3;
	float fConst5;
	float fConst7;
	float fConst11;
	float fConst12;
	float fConst16;
	float fConst18;
	float fConst22;
	float fConst23;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fConst24;
	float fRec8[2];
	float fConst25;
	float fConst26;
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
	int iVec1[2];
	float fRec7[2];
	float fConst40;
	float fRec9[2];
	int iRec10[2];
	float fConst41;
	float fConst42;
	float fConst43;
	float fRec6[3];
	float fConst47;
	float fConst48;
	float fConst49;
	float fConst50;
	float fConst51;
	float fRec11[3];
	float fConst52;
	float fRec14[2];
	float fVec2[2];
	float fRec13[2];
	float fConst53;
	float fConst54;
	float fRec15[2];
	float fRec16[3];
	int IOTA;
	float fRec12[2048];
	float fConst55;
	float fRec19[2];
	float fVec3[2];
	float fRec18[2];
	float fRec17[2048];
	float fConst56;
	float fRec22[2];
	float fVec4[2];
	float fRec21[2];
	float fRec20[2048];
	float fVec5[256];
	float fConst57;
	float fConst58;
	float fRec5[3];
	float fConst59;
	float fConst60;
	float fConst61;
	float fConst62;
	float fRec4[3];
	float fConst66;
	float fConst67;
	float fConst68;
	float fConst69;
	float fConst70;
	float fRec23[3];
	float fConst74;
	float fConst75;
	float fConst76;
	float fConst77;
	float fConst78;
	float fRec24[3];
	float fConst83;
	float fConst84;
	float fConst85;
	float fConst86;
	float fRec25[3];
	float fConst91;
	float fConst92;
	float fConst93;
	float fConst94;
	float fRec26[3];
	float fConst95;
	float fConst100;
	float fConst101;
	float fConst102;
	float fConst103;
	float fRec27[3];
	float fConst108;
	float fConst109;
	float fConst110;
	float fConst111;
	float fRec28[3];
	float fConst112;
	float fConst113;
	float fConst114;
	float fConst115;
	float fVec6[2];
	float fConst116;
	float fConst117;
	float fRec3[2];
	float fRec2[2];
	float fConst118;
	float fVec7[2];
	float fRec29[2];
	float fConst119;
	float fConst120;
	float fRec30[2];
	float fRec1[2048];
	float fVec8[2];
	float fRec32[2];
	float fRec31[2048];
	float fVec9[2];
	float fRec34[2];
	float fRec33[2048];
	float fVec10[2];
	float fRec36[2];
	float fRec35[2048];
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
		float fConst1 = (1.0f / std::tan((23561.9453f / fConst0)));
		fConst2 = (1.0f / (fConst1 + 1.0f));
		fConst3 = (1.0f - fConst1);
		float fConst4 = std::tan((439.822968f / fConst0));
		fConst5 = (1.0f / fConst4);
		float fConst6 = (fConst5 + 1.0f);
		fConst7 = (0.0f - (1.0f / (fConst4 * fConst6)));
		float fConst8 = std::tan((15079.6445f / fConst0));
		float fConst9 = (1.0f / fConst8);
		float fConst10 = (((fConst9 + 0.25f) / fConst8) + 1.0f);
		fConst11 = (0.0799999982f / (fConst8 * fConst10));
		fConst12 = (0.0f - fConst11);
		float fConst13 = std::tan((486.946869f / fConst0));
		float fConst14 = (1.0f / fConst13);
		float fConst15 = (((fConst14 + 1.41421354f) / fConst13) + 1.0f);
		fConst16 = (1.0f / fConst15);
		float fConst17 = FaustSantoorDSP_faustpower2_f(fConst13);
		fConst18 = (1.0f / fConst17);
		float fConst19 = std::tan((2324.77856f / fConst0));
		float fConst20 = (1.0f / fConst19);
		float fConst21 = (((fConst20 + 0.166666672f) / fConst19) + 1.0f);
		fConst22 = (0.699999988f / (fConst19 * fConst21));
		fConst23 = (0.0f - fConst22);
		fConst24 = (4.0f * fConst0);
		fConst25 = float(int((0.115000002f * fConst0)));
		fConst26 = float(int((0.207000002f * fConst0)));
		fConst27 = float(int((0.280999988f * fConst0)));
		fConst28 = float(int((0.340000004f * fConst0)));
		fConst29 = float(int((0.386999995f * fConst0)));
		fConst30 = float(int((0.425000012f * fConst0)));
		fConst31 = (0.140000001f * fConst0);
		fConst32 = float(int(fConst31));
		fConst33 = float(int((0.254000008f * fConst0)));
		fConst34 = float(int((0.345999986f * fConst0)));
		fConst35 = float(int((0.421000004f * fConst0)));
		fConst36 = float(int((0.481999993f * fConst0)));
		fConst37 = float(int((0.532000005f * fConst0)));
		fConst38 = float(int((0.573000014f * fConst0)));
		fConst39 = float(int((0.606000006f * fConst0)));
		fConst40 = (0.620000005f * fConst0);
		fConst41 = (1.0f / fConst21);
		fConst42 = (((fConst20 + -0.166666672f) / fConst19) + 1.0f);
		fConst43 = (2.0f * (1.0f - (1.0f / FaustSantoorDSP_faustpower2_f(fConst19))));
		float fConst44 = std::tan((1115.26538f / fConst0));
		float fConst45 = (1.0f / fConst44);
		float fConst46 = (((fConst45 + 0.200000003f) / fConst44) + 1.0f);
		fConst47 = (1.0f / (fConst44 * fConst46));
		fConst48 = (0.0f - fConst47);
		fConst49 = (1.0f / fConst46);
		fConst50 = (((fConst45 + -0.200000003f) / fConst44) + 1.0f);
		fConst51 = (2.0f * (1.0f - (1.0f / FaustSantoorDSP_faustpower2_f(fConst44))));
		fConst52 = (3.14159274f / fConst0);
		fConst53 = std::exp((0.0f - (125.0f / fConst0)));
		fConst54 = (1.0f - fConst53);
		fConst55 = (0.99930048f * fConst0);
		fConst56 = (1.00070047f * fConst0);
		fConst57 = (((fConst14 + -1.41421354f) / fConst13) + 1.0f);
		fConst58 = (2.0f * (1.0f - fConst18));
		fConst59 = (0.0f - (2.0f / fConst17));
		fConst60 = (1.0f / fConst10);
		fConst61 = (((fConst9 + -0.25f) / fConst8) + 1.0f);
		fConst62 = (2.0f * (1.0f - (1.0f / FaustSantoorDSP_faustpower2_f(fConst8))));
		float fConst63 = std::tan((10524.335f / fConst0));
		float fConst64 = (1.0f / fConst63);
		float fConst65 = (((fConst64 + 0.222222224f) / fConst63) + 1.0f);
		fConst66 = (0.119999997f / (fConst63 * fConst65));
		fConst67 = (0.0f - fConst66);
		fConst68 = (1.0f / fConst65);
		fConst69 = (((fConst64 + -0.222222224f) / fConst63) + 1.0f);
		fConst70 = (2.0f * (1.0f - (1.0f / FaustSantoorDSP_faustpower2_f(fConst63))));
		float fConst71 = std::tan((5811.94629f / fConst0));
		float fConst72 = (1.0f / fConst71);
		float fConst73 = (((fConst72 + 0.166666672f) / fConst71) + 1.0f);
		fConst74 = (0.150000006f / (fConst71 * fConst73));
		fConst75 = (0.0f - fConst74);
		fConst76 = (1.0f / fConst73);
		fConst77 = (((fConst72 + -0.166666672f) / fConst71) + 1.0f);
		fConst78 = (2.0f * (1.0f - (1.0f / FaustSantoorDSP_faustpower2_f(fConst71))));
		float fConst79 = std::tan((1696.46008f / fConst0));
		float fConst80 = (1.0f / fConst79);
		float fConst81 = (((fConst80 + 0.181818187f) / fConst79) + 1.0f);
		float fConst82 = (fConst79 * fConst81);
		fConst83 = (1.0f / fConst82);
		fConst84 = (1.0f / fConst81);
		fConst85 = (((fConst80 + -0.181818187f) / fConst79) + 1.0f);
		fConst86 = (2.0f * (1.0f - (1.0f / FaustSantoorDSP_faustpower2_f(fConst79))));
		float fConst87 = std::tan((3895.57495f / fConst0));
		float fConst88 = (1.0f / fConst87);
		float fConst89 = (((fConst88 + 0.142857149f) / fConst87) + 1.0f);
		float fConst90 = (fConst87 * fConst89);
		fConst91 = (1.0f / fConst90);
		fConst92 = (1.0f / fConst89);
		fConst93 = (((fConst88 + -0.142857149f) / fConst87) + 1.0f);
		fConst94 = (2.0f * (1.0f - (1.0f / FaustSantoorDSP_faustpower2_f(fConst87))));
		fConst95 = (0.0f - (0.180000007f / fConst90));
		float fConst96 = std::tan((1083.84949f / fConst0));
		float fConst97 = (1.0f / fConst96);
		float fConst98 = (((fConst97 + 0.222222224f) / fConst96) + 1.0f);
		float fConst99 = (fConst96 * fConst98);
		fConst100 = (1.0f / fConst99);
		fConst101 = (1.0f / fConst98);
		fConst102 = (((fConst97 + -0.222222224f) / fConst96) + 1.0f);
		fConst103 = (2.0f * (1.0f - (1.0f / FaustSantoorDSP_faustpower2_f(fConst96))));
		float fConst104 = std::tan((2560.39795f / fConst0));
		float fConst105 = (1.0f / fConst104);
		float fConst106 = (((fConst105 + 0.15384616f) / fConst104) + 1.0f);
		float fConst107 = (fConst104 * fConst106);
		fConst108 = (1.0f / fConst107);
		fConst109 = (1.0f / fConst106);
		fConst110 = (((fConst105 + -0.15384616f) / fConst104) + 1.0f);
		fConst111 = (2.0f * (1.0f - (1.0f / FaustSantoorDSP_faustpower2_f(fConst104))));
		fConst112 = (0.0f - (0.200000003f / fConst107));
		fConst113 = (0.0f - (0.180000007f / fConst82));
		fConst114 = (0.419999987f / fConst15);
		fConst115 = (0.0f - (0.200000003f / fConst99));
		fConst116 = (1.0f / fConst6);
		fConst117 = (1.0f - fConst5);
		fConst118 = (0.419999987f * fConst0);
		fConst119 = std::exp((0.0f - (100.0f / fConst0)));
		fConst120 = (1.0f - fConst119);
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(440.0f);
		fHslider2 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(0.80000000000000004f);
		fEntry0 = FAUSTFLOAT(0.0f);
		fButton0 = FAUSTFLOAT(0.0f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; (l0 < 2); l0 = (l0 + 1)) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; (l1 < 2); l1 = (l1 + 1)) {
			fRec8[l1] = 0.0f;
		}
		for (int l2 = 0; (l2 < 2); l2 = (l2 + 1)) {
			iVec1[l2] = 0;
		}
		for (int l3 = 0; (l3 < 2); l3 = (l3 + 1)) {
			fRec7[l3] = 0.0f;
		}
		for (int l4 = 0; (l4 < 2); l4 = (l4 + 1)) {
			fRec9[l4] = 0.0f;
		}
		for (int l5 = 0; (l5 < 2); l5 = (l5 + 1)) {
			iRec10[l5] = 0;
		}
		for (int l6 = 0; (l6 < 3); l6 = (l6 + 1)) {
			fRec6[l6] = 0.0f;
		}
		for (int l7 = 0; (l7 < 3); l7 = (l7 + 1)) {
			fRec11[l7] = 0.0f;
		}
		for (int l8 = 0; (l8 < 2); l8 = (l8 + 1)) {
			fRec14[l8] = 0.0f;
		}
		for (int l9 = 0; (l9 < 2); l9 = (l9 + 1)) {
			fVec2[l9] = 0.0f;
		}
		for (int l10 = 0; (l10 < 2); l10 = (l10 + 1)) {
			fRec13[l10] = 0.0f;
		}
		for (int l11 = 0; (l11 < 2); l11 = (l11 + 1)) {
			fRec15[l11] = 0.0f;
		}
		for (int l12 = 0; (l12 < 3); l12 = (l12 + 1)) {
			fRec16[l12] = 0.0f;
		}
		IOTA = 0;
		for (int l13 = 0; (l13 < 2048); l13 = (l13 + 1)) {
			fRec12[l13] = 0.0f;
		}
		for (int l14 = 0; (l14 < 2); l14 = (l14 + 1)) {
			fRec19[l14] = 0.0f;
		}
		for (int l15 = 0; (l15 < 2); l15 = (l15 + 1)) {
			fVec3[l15] = 0.0f;
		}
		for (int l16 = 0; (l16 < 2); l16 = (l16 + 1)) {
			fRec18[l16] = 0.0f;
		}
		for (int l17 = 0; (l17 < 2048); l17 = (l17 + 1)) {
			fRec17[l17] = 0.0f;
		}
		for (int l18 = 0; (l18 < 2); l18 = (l18 + 1)) {
			fRec22[l18] = 0.0f;
		}
		for (int l19 = 0; (l19 < 2); l19 = (l19 + 1)) {
			fVec4[l19] = 0.0f;
		}
		for (int l20 = 0; (l20 < 2); l20 = (l20 + 1)) {
			fRec21[l20] = 0.0f;
		}
		for (int l21 = 0; (l21 < 2048); l21 = (l21 + 1)) {
			fRec20[l21] = 0.0f;
		}
		for (int l22 = 0; (l22 < 256); l22 = (l22 + 1)) {
			fVec5[l22] = 0.0f;
		}
		for (int l23 = 0; (l23 < 3); l23 = (l23 + 1)) {
			fRec5[l23] = 0.0f;
		}
		for (int l24 = 0; (l24 < 3); l24 = (l24 + 1)) {
			fRec4[l24] = 0.0f;
		}
		for (int l25 = 0; (l25 < 3); l25 = (l25 + 1)) {
			fRec23[l25] = 0.0f;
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
		for (int l31 = 0; (l31 < 2); l31 = (l31 + 1)) {
			fVec6[l31] = 0.0f;
		}
		for (int l32 = 0; (l32 < 2); l32 = (l32 + 1)) {
			fRec3[l32] = 0.0f;
		}
		for (int l33 = 0; (l33 < 2); l33 = (l33 + 1)) {
			fRec2[l33] = 0.0f;
		}
		for (int l34 = 0; (l34 < 2); l34 = (l34 + 1)) {
			fVec7[l34] = 0.0f;
		}
		for (int l35 = 0; (l35 < 2); l35 = (l35 + 1)) {
			fRec29[l35] = 0.0f;
		}
		for (int l36 = 0; (l36 < 2); l36 = (l36 + 1)) {
			fRec30[l36] = 0.0f;
		}
		for (int l37 = 0; (l37 < 2048); l37 = (l37 + 1)) {
			fRec1[l37] = 0.0f;
		}
		for (int l38 = 0; (l38 < 2); l38 = (l38 + 1)) {
			fVec8[l38] = 0.0f;
		}
		for (int l39 = 0; (l39 < 2); l39 = (l39 + 1)) {
			fRec32[l39] = 0.0f;
		}
		for (int l40 = 0; (l40 < 2048); l40 = (l40 + 1)) {
			fRec31[l40] = 0.0f;
		}
		for (int l41 = 0; (l41 < 2); l41 = (l41 + 1)) {
			fVec9[l41] = 0.0f;
		}
		for (int l42 = 0; (l42 < 2); l42 = (l42 + 1)) {
			fRec34[l42] = 0.0f;
		}
		for (int l43 = 0; (l43 < 2048); l43 = (l43 + 1)) {
			fRec33[l43] = 0.0f;
		}
		for (int l44 = 0; (l44 < 2); l44 = (l44 + 1)) {
			fVec10[l44] = 0.0f;
		}
		for (int l45 = 0; (l45 < 2); l45 = (l45 + 1)) {
			fRec36[l45] = 0.0f;
		}
		for (int l46 = 0; (l46 < 2048); l46 = (l46 + 1)) {
			fRec35[l46] = 0.0f;
		}
		for (int l47 = 0; (l47 < 2); l47 = (l47 + 1)) {
			fVec11[l47] = 0.0f;
		}
		for (int l48 = 0; (l48 < 2); l48 = (l48 + 1)) {
			fRec0[l48] = 0.0f;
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
		ui_interface->addHorizontalSlider("calibration", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(-100.0f), FAUSTFLOAT(100.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(440.0f), FAUSTFLOAT(130.0f), FAUSTFLOAT(1046.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->addNumEntry("strike", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("velocity", &fHslider3, FAUSTFLOAT(0.800000012f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = (17.5f * float(fHslider0));
		float fSlow1 = (float(fHslider1) * std::pow(2.0f, (0.000833333354f * float(fHslider2))));
		float fSlow2 = (0.5f * fSlow1);
		float fSlow3 = ((fSlow2 >= 130.0f) ? 1.0f : 0.0f);
		float fSlow4 = float(fHslider3);
		float fSlow5 = (5.02914203e-11f * fSlow4);
		float fSlow6 = float(fEntry0);
		int iSlow7 = (fSlow6 >= 1.5f);
		int iSlow8 = (fSlow6 >= 0.5f);
		float fSlow9 = float(fButton0);
		int iSlow10 = (fSlow9 > 0.0f);
		float fSlow11 = std::max<float>(10.0f, std::min<float>(96.0f, (fConst40 / fSlow1)));
		float fSlow12 = (1.0f / fSlow11);
		float fSlow13 = (1.0f / std::tan((fConst52 * std::min<float>(16000.0f, ((9.0f * fSlow1) + 4800.0f)))));
		float fSlow14 = (1.0f / (fSlow13 + 1.0f));
		float fSlow15 = (1.0f - fSlow13);
		float fSlow16 = (0.0549999997f * std::max<float>(0.0f, (1.0f - (0.000384615385f * fSlow1))));
		float fSlow17 = std::sin(fSlow16);
		float fSlow18 = std::max<float>(2.0f, ((fConst0 / fSlow1) + -1.85000002f));
		float fSlow19 = std::floor(fSlow18);
		float fSlow20 = (fSlow19 + (1.0f - fSlow18));
		int iSlow21 = int(fSlow18);
		int iSlow22 = (std::min<int>(4097, std::max<int>(0, iSlow21)) + 1);
		float fSlow23 = (fSlow18 - fSlow19);
		int iSlow24 = (std::min<int>(4097, std::max<int>(0, (iSlow21 + 1))) + 1);
		float fSlow25 = std::cos(fSlow16);
		int iSlow26 = iSlow10;
		float fElse5 = std::max<float>(1.89999998f, (3.4000001f - (0.00124282984f * fSlow1)));
		float fSlow27 = (fConst54 * (iSlow26 ? fElse5 : 0.0599999987f));
		float fSlow28 = (6500.0f * fSlow4);
		float fSlow29 = (1.0f / std::tan((fConst52 * std::min<float>(16000.0f, ((9.00629997f * fSlow1) + 4800.0f)))));
		float fSlow30 = (1.0f / (fSlow29 + 1.0f));
		float fSlow31 = (1.0f - fSlow29);
		float fSlow32 = (0.0549999997f * std::max<float>(0.0f, (1.0f - (0.000384884625f * fSlow1))));
		float fSlow33 = std::sin(fSlow32);
		float fSlow34 = std::max<float>(2.0f, ((fConst55 / fSlow1) + -1.85000002f));
		float fSlow35 = std::floor(fSlow34);
		float fSlow36 = (fSlow35 + (1.0f - fSlow34));
		int iSlow37 = int(fSlow34);
		int iSlow38 = (std::min<int>(4097, std::max<int>(0, iSlow37)) + 1);
		float fSlow39 = (fSlow34 - fSlow35);
		int iSlow40 = (std::min<int>(4097, std::max<int>(0, (iSlow37 + 1))) + 1);
		float fSlow41 = std::cos(fSlow32);
		float fSlow42 = (1.0f / std::tan((fConst52 * std::min<float>(16000.0f, ((8.99370003f * fSlow1) + 4800.0f)))));
		float fSlow43 = (1.0f / (fSlow42 + 1.0f));
		float fSlow44 = (1.0f - fSlow42);
		float fSlow45 = (0.0549999997f * std::max<float>(0.0f, (1.0f - (0.000384346145f * fSlow1))));
		float fSlow46 = std::sin(fSlow45);
		float fSlow47 = std::max<float>(2.0f, ((fConst56 / fSlow1) + -1.85000002f));
		float fSlow48 = std::floor(fSlow47);
		float fSlow49 = (fSlow48 + (1.0f - fSlow47));
		int iSlow50 = int(fSlow47);
		int iSlow51 = (std::min<int>(4097, std::max<int>(0, iSlow50)) + 1);
		float fSlow52 = (fSlow47 - fSlow48);
		int iSlow53 = (std::min<int>(4097, std::max<int>(0, (iSlow50 + 1))) + 1);
		float fSlow54 = std::cos(fSlow45);
		float fSlow55 = std::max<float>(1.5f, (fConst31 / fSlow1));
		float fSlow56 = std::floor(fSlow55);
		float fSlow57 = (fSlow56 + (1.0f - fSlow55));
		int iSlow58 = int(fSlow55);
		int iSlow59 = std::min<int>(1025, std::max<int>(0, iSlow58));
		float fSlow60 = (fSlow55 - fSlow56);
		int iSlow61 = std::min<int>(1025, std::max<int>(0, (iSlow58 + 1)));
		float fSlow62 = std::max<float>(100.0f, std::min<float>(fConst118, fSlow2));
		float fSlow63 = (1.0f / std::tan((fConst52 * std::min<float>(14000.0f, ((4.0f * fSlow62) + 3200.0f)))));
		float fSlow64 = (1.0f / (fSlow63 + 1.0f));
		float fSlow65 = (1.0f - fSlow63);
		float fSlow66 = std::max<float>(2.0f, ((fConst0 / fSlow62) + -1.0f));
		float fSlow67 = std::floor(fSlow66);
		float fSlow68 = (fSlow67 + (1.0f - fSlow66));
		int iSlow69 = int(fSlow66);
		int iSlow70 = (std::min<int>(4097, std::max<int>(0, iSlow69)) + 1);
		float fSlow71 = (fSlow66 - fSlow67);
		int iSlow72 = (std::min<int>(4097, std::max<int>(0, (iSlow69 + 1))) + 1);
		float fSlow73 = (fConst120 * (iSlow26 ? 2.20000005f : 0.0799999982f));
		float fSlow74 = std::max<float>(100.0f, std::min<float>(fConst118, fSlow1));
		float fSlow75 = (1.0f / std::tan((fConst52 * std::min<float>(14000.0f, ((4.0f * fSlow74) + 3200.0f)))));
		float fSlow76 = (1.0f / (fSlow75 + 1.0f));
		float fSlow77 = (1.0f - fSlow75);
		float fSlow78 = std::max<float>(2.0f, ((fConst0 / fSlow74) + -1.0f));
		float fSlow79 = std::floor(fSlow78);
		float fSlow80 = (fSlow79 + (1.0f - fSlow78));
		int iSlow81 = int(fSlow78);
		int iSlow82 = (std::min<int>(4097, std::max<int>(0, iSlow81)) + 1);
		float fSlow83 = (fSlow78 - fSlow79);
		int iSlow84 = (std::min<int>(4097, std::max<int>(0, (iSlow81 + 1))) + 1);
		float fSlow85 = std::max<float>(100.0f, std::min<float>(fConst118, (2.0f * fSlow1)));
		float fSlow86 = (1.0f / std::tan((fConst52 * std::min<float>(14000.0f, ((4.0f * fSlow85) + 3200.0f)))));
		float fSlow87 = (1.0f / (fSlow86 + 1.0f));
		float fSlow88 = (1.0f - fSlow86);
		float fSlow89 = std::max<float>(2.0f, ((fConst0 / fSlow85) + -1.0f));
		float fSlow90 = std::floor(fSlow89);
		float fSlow91 = (fSlow90 + (1.0f - fSlow89));
		int iSlow92 = int(fSlow89);
		int iSlow93 = (std::min<int>(4097, std::max<int>(0, iSlow92)) + 1);
		float fSlow94 = (fSlow89 - fSlow90);
		int iSlow95 = (std::min<int>(4097, std::max<int>(0, (iSlow92 + 1))) + 1);
		float fSlow96 = std::max<float>(100.0f, std::min<float>(fConst118, (3.0f * fSlow1)));
		float fSlow97 = (1.0f / std::tan((fConst52 * std::min<float>(14000.0f, ((4.0f * fSlow96) + 3200.0f)))));
		float fSlow98 = (1.0f / (fSlow97 + 1.0f));
		float fSlow99 = (1.0f - fSlow97);
		float fSlow100 = std::max<float>(2.0f, ((fConst0 / fSlow96) + -1.0f));
		float fSlow101 = std::floor(fSlow100);
		float fSlow102 = (fSlow101 + (1.0f - fSlow100));
		int iSlow103 = int(fSlow100);
		int iSlow104 = (std::min<int>(4097, std::max<int>(0, iSlow103)) + 1);
		float fSlow105 = (fSlow100 - fSlow101);
		int iSlow106 = (std::min<int>(4097, std::max<int>(0, (iSlow103 + 1))) + 1);
		for (int i0 = 0; (i0 < count); i0 = (i0 + 1)) {
			fVec0[0] = fSlow9;
			int iTemp0 = ((fSlow9 - fVec0[1]) > 0.0f);
			float fTemp1 = float(iTemp0);
			float fThen1 = std::min<float>(fConst24, (fRec8[1] + 1.0f));
			float fTempFTZ0 = (iTemp0 ? 0.0f : fThen1);
			fRec8[0] = ((std::fabs(fTempFTZ0) > 1.17549435e-38f) ? fTempFTZ0 : 0.0f);
			float fElse2 = ((((((fTemp1 + (0.579999983f * float((iSlow10 * (std::fabs((fRec8[0] - fConst25)) < 0.5f))))) + (0.379999995f * float((iSlow10 * (std::fabs((fRec8[0] - fConst26)) < 0.5f))))) + (0.25f * float((iSlow10 * (std::fabs((fRec8[0] - fConst27)) < 0.5f))))) + (0.170000002f * float((iSlow10 * (std::fabs((fRec8[0] - fConst28)) < 0.5f))))) + (0.109999999f * float((iSlow10 * (std::fabs((fRec8[0] - fConst29)) < 0.5f))))) + (0.0700000003f * float((iSlow10 * (std::fabs((fRec8[0] - fConst30)) < 0.5f)))));
			float fThen3 = (iSlow8 ? fElse2 : fTemp1);
			float fElse3 = ((((((((fTemp1 + (0.649999976f * float((iSlow10 * (std::fabs((fRec8[0] - fConst32)) < 0.5f))))) + (0.460000008f * float((iSlow10 * (std::fabs((fRec8[0] - fConst33)) < 0.5f))))) + (0.330000013f * float((iSlow10 * (std::fabs((fRec8[0] - fConst34)) < 0.5f))))) + (0.239999995f * float((iSlow10 * (std::fabs((fRec8[0] - fConst35)) < 0.5f))))) + (0.170000002f * float((iSlow10 * (std::fabs((fRec8[0] - fConst36)) < 0.5f))))) + (0.119999997f * float((iSlow10 * (std::fabs((fRec8[0] - fConst37)) < 0.5f))))) + (0.0799999982f * float((iSlow10 * (std::fabs((fRec8[0] - fConst38)) < 0.5f))))) + (0.0500000007f * float((iSlow10 * (std::fabs((fRec8[0] - fConst39)) < 0.5f)))));
			float fTemp2 = (iSlow7 ? fElse3 : fThen3);
			int iTemp3 = (fTemp2 > 0.00100000005f);
			iVec1[0] = iTemp3;
			int iTemp4 = ((iVec1[1] <= 0) & (iTemp3 > 0));
			float fTempFTZ1 = ((fRec7[1] * float((1 - iTemp4))) + (fTemp2 * float(iTemp4)));
			fRec7[0] = ((std::fabs(fTempFTZ1) > 1.17549435e-38f) ? fTempFTZ1 : 0.0f);
			float fThen4 = std::max<float>(0.0f, (fRec9[1] + -1.0f));
			float fTempFTZ2 = ((float(iTemp3) > 0.0f) ? fSlow11 : fThen4);
			fRec9[0] = ((std::fabs(fTempFTZ2) > 1.17549435e-38f) ? fTempFTZ2 : 0.0f);
			float fTemp5 = (fRec7[0] * float((fRec9[0] > 0.0f)));
			iRec10[0] = ((1103515245 * iRec10[1]) + 12345);
			float fTemp6 = float(iRec10[0]);
			float fTemp7 = std::sin((3.14159274f * (1.0f - (fSlow12 * fRec9[0]))));
			float fTemp8 = (fSlow5 * ((fTemp5 * fTemp6) * fTemp7));
			float fTempFTZ3 = (fTemp8 - (fConst41 * ((fConst42 * fRec6[2]) + (fConst43 * fRec6[1]))));
			fRec6[0] = ((std::fabs(fTempFTZ3) > 1.17549435e-38f) ? fTempFTZ3 : 0.0f);
			float fTempFTZ4 = (fTemp8 - (fConst49 * ((fConst50 * fRec11[2]) + (fConst51 * fRec11[1]))));
			fRec11[0] = ((std::fabs(fTempFTZ4) > 1.17549435e-38f) ? fTempFTZ4 : 0.0f);
			float fTemp9 = ((fSlow20 * fRec12[((IOTA - iSlow22) & 2047)]) + (fSlow23 * fRec12[((IOTA - iSlow24) & 2047)]));
			float fTempFTZ5 = ((fSlow25 * fTemp9) - (fSlow17 * fRec14[1]));
			fRec14[0] = ((std::fabs(fTempFTZ5) > 1.17549435e-38f) ? fTempFTZ5 : 0.0f);
			float fTemp10 = ((fSlow17 * fTemp9) + (fSlow25 * fRec14[1]));
			fVec2[0] = fTemp10;
			float fTempFTZ6 = (0.0f - (fSlow14 * ((fSlow15 * fRec13[1]) - (fTemp10 + fVec2[1]))));
			fRec13[0] = ((std::fabs(fTempFTZ6) > 1.17549435e-38f) ? fTempFTZ6 : 0.0f);
			float fTempFTZ7 = ((fConst53 * fRec15[1]) + fSlow27);
			fRec15[0] = ((std::fabs(fTempFTZ7) > 1.17549435e-38f) ? fTempFTZ7 : 0.0f);
			float fTemp11 = std::pow(0.00100000005f, (1.0f / std::max<float>(1.0f, (fSlow1 * fRec15[0]))));
			float fTemp12 = std::tan((fConst52 * ((fSlow28 * fRec7[0]) + 1800.0f)));
			float fTemp13 = (1.0f / fTemp12);
			float fTemp14 = (((fTemp13 + 1.41421354f) / fTemp12) + 1.0f);
			float fTempFTZ8 = ((fSlow4 * ((fTemp5 * fTemp7) * ((1.11758706e-10f * fTemp6) + 0.800000012f))) - (((fRec16[2] * (((fTemp13 + -1.41421354f) / fTemp12) + 1.0f)) + (2.0f * (fRec16[1] * (1.0f - (1.0f / FaustSantoorDSP_faustpower2_f(fTemp12)))))) / fTemp14));
			fRec16[0] = ((std::fabs(fTempFTZ8) > 1.17549435e-38f) ? fTempFTZ8 : 0.0f);
			float fTemp15 = ((fRec16[2] + (fRec16[0] + (2.0f * fRec16[1]))) / fTemp14);
			float fTempFTZ9 = ((fRec13[0] * fTemp11) + fTemp15);
			fRec12[(IOTA & 2047)] = ((std::fabs(fTempFTZ9) > 1.17549435e-38f) ? fTempFTZ9 : 0.0f);
			float fTemp16 = ((fSlow36 * fRec17[((IOTA - iSlow38) & 2047)]) + (fSlow39 * fRec17[((IOTA - iSlow40) & 2047)]));
			float fTempFTZ10 = ((fSlow41 * fTemp16) - (fSlow33 * fRec19[1]));
			fRec19[0] = ((std::fabs(fTempFTZ10) > 1.17549435e-38f) ? fTempFTZ10 : 0.0f);
			float fTemp17 = ((fSlow33 * fTemp16) + (fSlow41 * fRec19[1]));
			fVec3[0] = fTemp17;
			float fTempFTZ11 = (0.0f - (fSlow30 * ((fSlow31 * fRec18[1]) - (fTemp17 + fVec3[1]))));
			fRec18[0] = ((std::fabs(fTempFTZ11) > 1.17549435e-38f) ? fTempFTZ11 : 0.0f);
			float fTempFTZ12 = (fTemp15 + (fRec18[0] * fTemp11));
			fRec17[(IOTA & 2047)] = ((std::fabs(fTempFTZ12) > 1.17549435e-38f) ? fTempFTZ12 : 0.0f);
			float fTemp18 = ((fSlow49 * fRec20[((IOTA - iSlow51) & 2047)]) + (fSlow52 * fRec20[((IOTA - iSlow53) & 2047)]));
			float fTempFTZ13 = ((fSlow54 * fTemp18) - (fSlow46 * fRec22[1]));
			fRec22[0] = ((std::fabs(fTempFTZ13) > 1.17549435e-38f) ? fTempFTZ13 : 0.0f);
			float fTemp19 = ((fSlow46 * fTemp18) + (fSlow54 * fRec22[1]));
			fVec4[0] = fTemp19;
			float fTempFTZ14 = (0.0f - (fSlow43 * ((fSlow44 * fRec21[1]) - (fTemp19 + fVec4[1]))));
			fRec21[0] = ((std::fabs(fTempFTZ14) > 1.17549435e-38f) ? fTempFTZ14 : 0.0f);
			float fTempFTZ15 = (fTemp15 + (fRec21[0] * fTemp11));
			fRec20[(IOTA & 2047)] = ((std::fabs(fTempFTZ15) > 1.17549435e-38f) ? fTempFTZ15 : 0.0f);
			float fTemp20 = (fRec12[((IOTA - 0) & 2047)] + (0.920000017f * (fRec17[((IOTA - 0) & 2047)] + fRec20[((IOTA - 0) & 2047)])));
			fVec5[(IOTA & 255)] = fTemp20;
			float fTempFTZ16 = (((fConst23 * fRec6[2]) + ((fConst22 * fRec6[0]) + ((fConst48 * fRec11[2]) + ((0.352112681f * fTemp20) + (fConst47 * fRec11[0]))))) - ((0.193661973f * ((fSlow57 * fVec5[((IOTA - iSlow59) & 255)]) + (fSlow60 * fVec5[((IOTA - iSlow61) & 255)]))) + (fConst16 * ((fConst57 * fRec5[2]) + (fConst58 * fRec5[1])))));
			fRec5[0] = ((std::fabs(fTempFTZ16) > 1.17549435e-38f) ? fTempFTZ16 : 0.0f);
			float fTemp21 = (((fConst18 * fRec5[0]) + (fConst59 * fRec5[1])) + (fConst18 * fRec5[2]));
			float fTemp22 = (fConst16 * fTemp21);
			float fTempFTZ17 = (fTemp22 - (fConst60 * ((fConst61 * fRec4[2]) + (fConst62 * fRec4[1]))));
			fRec4[0] = ((std::fabs(fTempFTZ17) > 1.17549435e-38f) ? fTempFTZ17 : 0.0f);
			float fTemp23 = (fConst12 * fRec4[2]);
			float fTempFTZ18 = (fTemp22 - (fConst68 * ((fConst69 * fRec23[2]) + (fConst70 * fRec23[1]))));
			fRec23[0] = ((std::fabs(fTempFTZ18) > 1.17549435e-38f) ? fTempFTZ18 : 0.0f);
			float fTemp24 = (fConst67 * fRec23[2]);
			float fTempFTZ19 = (fTemp22 - (fConst76 * ((fConst77 * fRec24[2]) + (fConst78 * fRec24[1]))));
			fRec24[0] = ((std::fabs(fTempFTZ19) > 1.17549435e-38f) ? fTempFTZ19 : 0.0f);
			float fTemp25 = (fConst75 * fRec24[2]);
			float fTempFTZ20 = (fTemp22 - (fConst84 * ((fConst85 * fRec25[2]) + (fConst86 * fRec25[1]))));
			fRec25[0] = ((std::fabs(fTempFTZ20) > 1.17549435e-38f) ? fTempFTZ20 : 0.0f);
			float fTempFTZ21 = (fTemp22 - (fConst92 * ((fConst93 * fRec26[2]) + (fConst94 * fRec26[1]))));
			fRec26[0] = ((std::fabs(fTempFTZ21) > 1.17549435e-38f) ? fTempFTZ21 : 0.0f);
			float fTemp26 = (0.180000007f * ((fConst83 * fRec25[0]) + (fConst91 * fRec26[0])));
			float fTemp27 = (fConst95 * fRec26[2]);
			float fTempFTZ22 = (fTemp22 - (fConst101 * ((fConst102 * fRec27[2]) + (fConst103 * fRec27[1]))));
			fRec27[0] = ((std::fabs(fTempFTZ22) > 1.17549435e-38f) ? fTempFTZ22 : 0.0f);
			float fTempFTZ23 = (fTemp22 - (fConst109 * ((fConst110 * fRec28[2]) + (fConst111 * fRec28[1]))));
			fRec28[0] = ((std::fabs(fTempFTZ23) > 1.17549435e-38f) ? fTempFTZ23 : 0.0f);
			float fTemp28 = (0.200000003f * ((fConst100 * fRec27[0]) + (fConst108 * fRec28[0])));
			float fTemp29 = (fConst112 * fRec28[2]);
			float fTemp30 = (fConst113 * fRec25[2]);
			float fTemp31 = (fConst114 * fTemp21);
			float fTemp32 = (fConst115 * fRec27[2]);
			float fTemp33 = (fConst74 * fRec24[0]);
			float fTemp34 = (fConst66 * fRec23[0]);
			float fTemp35 = (fConst11 * fRec4[0]);
			float fTemp36 = (fTemp23 + ((fTemp24 + ((fTemp25 + ((fTemp26 + (fTemp27 + (fTemp28 + (fTemp29 + (fTemp30 + (fTemp31 + fTemp32)))))) + fTemp33)) + fTemp34)) + fTemp35));
			fVec6[0] = fTemp36;
			float fTempFTZ24 = ((fConst7 * fVec6[1]) - (fConst116 * ((fConst117 * fRec3[1]) - (fConst5 * fTemp36))));
			fRec3[0] = ((std::fabs(fTempFTZ24) > 1.17549435e-38f) ? fTempFTZ24 : 0.0f);
			float fTempFTZ25 = (0.0f - (fConst2 * ((fConst3 * fRec2[1]) - (fRec3[0] + fRec3[1]))));
			fRec2[0] = ((std::fabs(fTempFTZ25) > 1.17549435e-38f) ? fTempFTZ25 : 0.0f);
			float fTemp37 = ((fSlow68 * fRec1[((IOTA - iSlow70) & 2047)]) + (fSlow71 * fRec1[((IOTA - iSlow72) & 2047)]));
			fVec7[0] = fTemp37;
			float fTempFTZ26 = (0.0f - (fSlow64 * ((fSlow65 * fRec29[1]) - (fTemp37 + fVec7[1]))));
			fRec29[0] = ((std::fabs(fTempFTZ26) > 1.17549435e-38f) ? fTempFTZ26 : 0.0f);
			float fTempFTZ27 = ((fConst119 * fRec30[1]) + fSlow73);
			fRec30[0] = ((std::fabs(fTempFTZ27) > 1.17549435e-38f) ? fTempFTZ27 : 0.0f);
			float fTempFTZ28 = (fRec2[0] + (fRec29[0] * std::pow(0.00100000005f, (1.0f / std::max<float>(1.0f, (fSlow62 * fRec30[0]))))));
			fRec1[(IOTA & 2047)] = ((std::fabs(fTempFTZ28) > 1.17549435e-38f) ? fTempFTZ28 : 0.0f);
			float fTemp38 = (0.0250000004f * (fSlow3 * fRec1[((IOTA - 0) & 2047)]));
			float fTemp39 = ((fSlow80 * fRec31[((IOTA - iSlow82) & 2047)]) + (fSlow83 * fRec31[((IOTA - iSlow84) & 2047)]));
			fVec8[0] = fTemp39;
			float fTempFTZ29 = (0.0f - (fSlow76 * ((fSlow77 * fRec32[1]) - (fTemp39 + fVec8[1]))));
			fRec32[0] = ((std::fabs(fTempFTZ29) > 1.17549435e-38f) ? fTempFTZ29 : 0.0f);
			float fTempFTZ30 = (fRec2[0] + (fRec32[0] * std::pow(0.00100000005f, (1.0f / std::max<float>(1.0f, (fSlow74 * fRec30[0]))))));
			fRec31[(IOTA & 2047)] = ((std::fabs(fTempFTZ30) > 1.17549435e-38f) ? fTempFTZ30 : 0.0f);
			float fTemp40 = ((fSlow91 * fRec33[((IOTA - iSlow93) & 2047)]) + (fSlow94 * fRec33[((IOTA - iSlow95) & 2047)]));
			fVec9[0] = fTemp40;
			float fTempFTZ31 = (0.0f - (fSlow87 * ((fSlow88 * fRec34[1]) - (fTemp40 + fVec9[1]))));
			fRec34[0] = ((std::fabs(fTempFTZ31) > 1.17549435e-38f) ? fTempFTZ31 : 0.0f);
			float fTempFTZ32 = (fRec2[0] + (fRec34[0] * std::pow(0.00100000005f, (1.0f / std::max<float>(1.0f, (fSlow85 * fRec30[0]))))));
			fRec33[(IOTA & 2047)] = ((std::fabs(fTempFTZ32) > 1.17549435e-38f) ? fTempFTZ32 : 0.0f);
			float fTemp41 = ((fSlow102 * fRec35[((IOTA - iSlow104) & 2047)]) + (fSlow105 * fRec35[((IOTA - iSlow106) & 2047)]));
			fVec10[0] = fTemp41;
			float fTempFTZ33 = (0.0f - (fSlow98 * ((fSlow99 * fRec36[1]) - (fTemp41 + fVec10[1]))));
			fRec36[0] = ((std::fabs(fTempFTZ33) > 1.17549435e-38f) ? fTempFTZ33 : 0.0f);
			float fTempFTZ34 = (fRec2[0] + (fRec36[0] * std::pow(0.00100000005f, (1.0f / std::max<float>(1.0f, (fSlow96 * fRec30[0]))))));
			fRec35[(IOTA & 2047)] = ((std::fabs(fTempFTZ34) > 1.17549435e-38f) ? fTempFTZ34 : 0.0f);
			float fTemp42 = (((0.0549999997f * fRec31[((IOTA - 0) & 2047)]) + (0.0450000018f * fRec33[((IOTA - 0) & 2047)])) + (0.0280000009f * fRec35[((IOTA - 0) & 2047)]));
			fVec11[0] = (fTemp38 + (fTemp23 + (fTemp35 + (fTemp24 + (fTemp34 + (fTemp25 + (fTemp33 + (fTemp26 + (fTemp27 + (fTemp28 + (fTemp29 + (fTemp30 + (fTemp32 + (fTemp31 + fTemp42))))))))))))));
			float fTempFTZ35 = ((fTemp38 + (fTemp23 + (fTemp35 + (fTemp24 + (fTemp34 + (fTemp25 + (fTemp33 + (fTemp26 + (fTemp27 + (fTemp28 + (fTemp29 + (fTemp30 + (fTemp32 + (fTemp31 + ((0.995000005f * fRec0[1]) + fTemp42))))))))))))))) - fVec11[1]);
			fRec0[0] = ((std::fabs(fTempFTZ35) > 1.17549435e-38f) ? fTempFTZ35 : 0.0f);
			output0[i0] = FAUSTFLOAT(float(tanhf(float((fSlow0 * fRec0[0])))));
			fVec0[1] = fVec0[0];
			fRec8[1] = fRec8[0];
			iVec1[1] = iVec1[0];
			fRec7[1] = fRec7[0];
			fRec9[1] = fRec9[0];
			iRec10[1] = iRec10[0];
			fRec6[2] = fRec6[1];
			fRec6[1] = fRec6[0];
			fRec11[2] = fRec11[1];
			fRec11[1] = fRec11[0];
			fRec14[1] = fRec14[0];
			fVec2[1] = fVec2[0];
			fRec13[1] = fRec13[0];
			fRec15[1] = fRec15[0];
			fRec16[2] = fRec16[1];
			fRec16[1] = fRec16[0];
			IOTA = (IOTA + 1);
			fRec19[1] = fRec19[0];
			fVec3[1] = fVec3[0];
			fRec18[1] = fRec18[0];
			fRec22[1] = fRec22[0];
			fVec4[1] = fVec4[0];
			fRec21[1] = fRec21[0];
			fRec5[2] = fRec5[1];
			fRec5[1] = fRec5[0];
			fRec4[2] = fRec4[1];
			fRec4[1] = fRec4[0];
			fRec23[2] = fRec23[1];
			fRec23[1] = fRec23[0];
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
			fVec6[1] = fVec6[0];
			fRec3[1] = fRec3[0];
			fRec2[1] = fRec2[0];
			fVec7[1] = fVec7[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fVec8[1] = fVec8[0];
			fRec32[1] = fRec32[0];
			fVec9[1] = fVec9[0];
			fRec34[1] = fRec34[0];
			fVec10[1] = fVec10[0];
			fRec36[1] = fRec36[0];
			fVec11[1] = fVec11[0];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
