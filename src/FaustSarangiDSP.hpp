/* ------------------------------------------------------------
copyright: "Copyright (c) 2026 Shashank Khare, MIT License"
name: "sarangi"
Code generated with Faust 2.37.3 (https://faust.grame.fr)
Compilation options: -lang cpp -es 1 -single -ftz 1
------------------------------------------------------------ */

#ifndef  __FaustSarangiDSP_H__
#define  __FaustSarangiDSP_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

/* link with : "" */
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <float.h>
#include <math.h>

class FaustSarangiDSPSIG0 {
	
  private:
	
	int iVec1[2];
	int iRec35[2];
	
  public:
	
	int getNumInputsFaustSarangiDSPSIG0() {
		return 0;
	}
	int getNumOutputsFaustSarangiDSPSIG0() {
		return 1;
	}
	
	void instanceInitFaustSarangiDSPSIG0(int sample_rate) {
		for (int l17 = 0; (l17 < 2); l17 = (l17 + 1)) {
			iVec1[l17] = 0;
		}
		for (int l18 = 0; (l18 < 2); l18 = (l18 + 1)) {
			iRec35[l18] = 0;
		}
	}
	
	void fillFaustSarangiDSPSIG0(int count, float* table) {
		for (int i1 = 0; (i1 < count); i1 = (i1 + 1)) {
			iVec1[0] = 1;
			iRec35[0] = ((iVec1[1] + iRec35[1]) % 65536);
			table[i1] = std::sin((9.58738019e-05f * float(iRec35[0])));
			iVec1[1] = iVec1[0];
			iRec35[1] = iRec35[0];
		}
	}

};

static FaustSarangiDSPSIG0* newFaustSarangiDSPSIG0() { return (FaustSarangiDSPSIG0*)new FaustSarangiDSPSIG0(); }
static void deleteFaustSarangiDSPSIG0(FaustSarangiDSPSIG0* dsp) { delete dsp; }

static float FaustSarangiDSP_faustpower2_f(float value) {
	return (value * value);
}
static float ftbl0FaustSarangiDSPSIG0[65536];
static float FaustSarangiDSP_faustpower4_f(float value) {
	return (((value * value) * value) * value);
}

#ifndef FAUSTCLASS 
#define FAUSTCLASS FaustSarangiDSP
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

class FaustSarangiDSP : public dsp {
	
 private:
	
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider0;
	float fConst2;
	int iVec0[2];
	float fRec0[2];
	float fConst6;
	float fConst7;
	float fConst11;
	float fConst13;
	FAUSTFLOAT fHslider1;
	int iRec9[2];
	float fConst14;
	float fConst15;
	FAUSTFLOAT fHslider2;
	float fRec22[2];
	float fRec21[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fRec23[2];
	float fConst17;
	float fConst18;
	float fConst20;
	float fConst21;
	float fRec30[2];
	float fRec31[2];
	int iRec32[2];
	float fRec29[2];
	float fRec28[2];
	float fRec27[2];
	float fRec26[2];
	float fRec25[2];
	float fRec24[2];
	FAUSTFLOAT fHslider5;
	float fRec33[2];
	float fConst22;
	float fConst23;
	FAUSTFLOAT fButton0;
	float fRec34[2];
	float fConst24;
	FAUSTFLOAT fHslider6;
	float fRec37[2];
	float fRec36[2];
	float fRec18[2];
	FAUSTFLOAT fHslider7;
	float fRec39[2];
	float fRec38[2];
	float fRec40[2];
	float fRec41[4];
	int IOTA;
	float fRec42[2048];
	float fVec2[2];
	FAUSTFLOAT fHslider8;
	float fRec44[2];
	float fRec43[2];
	float fConst25;
	float fConst26;
	float fRec45[2];
	float fConst27;
	float fConst28;
	float fRec46[2];
	float fConst30;
	float fConst31;
	float fConst33;
	float fConst34;
	float fRec53[2];
	float fRec54[2];
	float fRec52[2];
	float fRec51[2];
	float fRec50[2];
	float fRec49[2];
	float fRec48[2];
	float fRec47[2];
	float fVec3[2048];
	float fRec15[2048];
	float fRec17[2];
	float fRec14[4];
	float fRec5[2048];
	float fRec3[2];
	float fRec4[2];
	float fConst36;
	float fConst37;
	float fRec55[2];
	float fConst40;
	float fConst42;
	FAUSTFLOAT fHslider9;
	float fRec57[2];
	float fConst43;
	float fConst44;
	float fRec56[3];
	float fConst45;
	float fConst46;
	float fConst47;
	float fRec2[3];
	float fConst48;
	float fConst49;
	float fConst50;
	float fConst51;
	float fConst52;
	float fRec1[3];
	float fConst57;
	float fConst58;
	float fConst59;
	float fConst60;
	float fRec58[3];
	float fConst65;
	float fConst66;
	float fConst67;
	float fConst68;
	float fRec59[3];
	float fConst73;
	float fConst74;
	float fConst75;
	float fConst76;
	float fRec60[3];
	float fConst77;
	float fConst78;
	float fConst79;
	float fConst83;
	float fConst84;
	float fConst85;
	float fConst86;
	float fConst87;
	float fRec61[3];
	float fConst88;
	float fConst94;
	FAUSTFLOAT fHslider10;
	float fRec62[2];
	float fConst95;
	float fConst98;
	float fConst100;
	float fConst102;
	float fConst103;
	float fRec66[2];
	float fConst104;
	FAUSTFLOAT fHslider11;
	float fVec4[2048];
	float fRec65[3];
	float fRec68[2];
	float fConst105;
	float fConst106;
	float fVec5[2048];
	float fRec67[3];
	float fRec70[2];
	float fConst107;
	float fConst108;
	float fVec6[1024];
	float fRec69[3];
	float fRec72[2];
	float fConst109;
	float fConst110;
	float fVec7[1024];
	float fRec71[3];
	float fConst111;
	float fConst112;
	float fRec64[3];
	float fConst113;
	float fConst114;
	float fRec63[3];
	float fConst116;
	float fConst117;
	
 public:
	
	void metadata(Meta* m) { 
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "0.2");
		m->declare("compile_options", "-lang cpp -es 1 -single -ftz 1");
		m->declare("copyright", "Copyright (c) 2026 Shashank Khare, MIT License");
		m->declare("delays.lib/name", "Faust Delay Library");
		m->declare("delays.lib/version", "0.1");
		m->declare("filename", "sarangi.dsp");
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
		m->declare("filters.lib/nlf2:author", "Julius O. Smith III");
		m->declare("filters.lib/nlf2:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/nlf2:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/peak_eq:author", "Julius O. Smith III");
		m->declare("filters.lib/peak_eq:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/peak_eq:license", "MIT-style STK-4.3 license");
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
		m->declare("name", "sarangi");
		m->declare("noises.lib/name", "Faust Noise Generator Library");
		m->declare("noises.lib/version", "0.1");
		m->declare("oscillators.lib/name", "Faust Oscillator Library");
		m->declare("oscillators.lib/version", "0.1");
		m->declare("physmodels.lib/name", "Faust Physical Models Library");
		m->declare("physmodels.lib/version", "0.1");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "0.2");
		m->declare("routes.lib/name", "Faust Signal Routing Library");
		m->declare("routes.lib/version", "0.2");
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
		FaustSarangiDSPSIG0* sig0 = newFaustSarangiDSPSIG0();
		sig0->instanceInitFaustSarangiDSPSIG0(sample_rate);
		sig0->fillFaustSarangiDSPSIG0(65536, ftbl0FaustSarangiDSPSIG0);
		deleteFaustSarangiDSPSIG0(sig0);
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(192000.0f, std::max<float>(1.0f, float(fSampleRate)));
		fConst1 = (44.0999985f / fConst0);
		fConst2 = (1.0f - fConst1);
		float fConst3 = std::tan((10681.415f / fConst0));
		float fConst4 = (1.0f / fConst3);
		float fConst5 = (((fConst4 + 0.285714298f) / fConst3) + 1.0f);
		fConst6 = (0.449999988f / (fConst3 * fConst5));
		fConst7 = (0.0f - fConst6);
		float fConst8 = std::tan((345.575195f / fConst0));
		float fConst9 = (1.0f / fConst8);
		float fConst10 = (((fConst9 + 1.41421354f) / fConst8) + 1.0f);
		fConst11 = (1.0f / fConst10);
		float fConst12 = FaustSarangiDSP_faustpower2_f(fConst8);
		fConst13 = (1.0f / fConst12);
		fConst14 = (0.00882352982f * fConst0);
		fConst15 = (0.00147058826f * fConst0);
		float fConst16 = (1.0f / std::tan((6.91150379f / fConst0)));
		fConst17 = (1.0f / (fConst16 + 1.0f));
		fConst18 = (1.0f - fConst16);
		float fConst19 = (13.8230076f / fConst0);
		fConst20 = std::sin(fConst19);
		fConst21 = std::cos(fConst19);
		fConst22 = std::exp((0.0f - (6.25f / fConst0)));
		fConst23 = (1.0f - fConst22);
		fConst24 = (1.0f / fConst0);
		fConst25 = std::exp((0.0f - (83.3333359f / fConst0)));
		fConst26 = (1.0f - fConst25);
		fConst27 = std::exp((0.0f - (27.7777786f / fConst0)));
		fConst28 = (1.0f - fConst27);
		float fConst29 = (1.0f / std::tan((50.2654839f / fConst0)));
		fConst30 = (1.0f / (fConst29 + 1.0f));
		fConst31 = (1.0f - fConst29);
		float fConst32 = (100.530968f / fConst0);
		fConst33 = std::sin(fConst32);
		fConst34 = std::cos(fConst32);
		float fConst35 = (1.0f / std::tan((16336.2822f / fConst0)));
		fConst36 = (1.0f / (fConst35 + 1.0f));
		fConst37 = (1.0f - fConst35);
		float fConst38 = std::tan((6911.50391f / fConst0));
		float fConst39 = (1.0f / fConst38);
		fConst40 = (1.0f / (((fConst39 + 1.41421354f) / fConst38) + 1.0f));
		float fConst41 = FaustSarangiDSP_faustpower2_f(fConst38);
		fConst42 = (1.0f / fConst41);
		fConst43 = (((fConst39 + -1.41421354f) / fConst38) + 1.0f);
		fConst44 = (2.0f * (1.0f - fConst42));
		fConst45 = (0.0f - (2.0f / fConst41));
		fConst46 = (((fConst9 + -1.41421354f) / fConst8) + 1.0f);
		fConst47 = (2.0f * (1.0f - fConst13));
		fConst48 = (0.0f - (2.0f / fConst12));
		fConst49 = (0.25f / FaustSarangiDSP_faustpower2_f(fConst10));
		fConst50 = (1.0f / fConst5);
		fConst51 = (((fConst4 + -0.285714298f) / fConst3) + 1.0f);
		fConst52 = (2.0f * (1.0f - (1.0f / FaustSarangiDSP_faustpower2_f(fConst3))));
		float fConst53 = std::tan((1633.62817f / fConst0));
		float fConst54 = (1.0f / fConst53);
		float fConst55 = (((fConst54 + 0.222222224f) / fConst53) + 1.0f);
		float fConst56 = (fConst53 * fConst55);
		fConst57 = (1.0f / fConst56);
		fConst58 = (1.0f / fConst55);
		fConst59 = (((fConst54 + -0.222222224f) / fConst53) + 1.0f);
		fConst60 = (2.0f * (1.0f - (1.0f / FaustSarangiDSP_faustpower2_f(fConst53))));
		float fConst61 = std::tan((3612.83154f / fConst0));
		float fConst62 = (1.0f / fConst61);
		float fConst63 = (((fConst62 + 0.222222224f) / fConst61) + 1.0f);
		float fConst64 = (fConst61 * fConst63);
		fConst65 = (1.0f / fConst64);
		fConst66 = (1.0f / fConst63);
		fConst67 = (((fConst62 + -0.222222224f) / fConst61) + 1.0f);
		fConst68 = (2.0f * (1.0f - (1.0f / FaustSarangiDSP_faustpower2_f(fConst61))));
		float fConst69 = std::tan((7225.66309f / fConst0));
		float fConst70 = (1.0f / fConst69);
		float fConst71 = (((fConst70 + 0.25f) / fConst69) + 1.0f);
		float fConst72 = (fConst69 * fConst71);
		fConst73 = (1.0f / fConst72);
		fConst74 = (1.0f / fConst71);
		fConst75 = (((fConst70 + -0.25f) / fConst69) + 1.0f);
		fConst76 = (2.0f * (1.0f - (1.0f / FaustSarangiDSP_faustpower2_f(fConst69))));
		fConst77 = (0.0f - (0.5f / fConst72));
		fConst78 = (0.0f - (0.5f / fConst64));
		fConst79 = (0.0f - (0.5f / fConst56));
		float fConst80 = std::tan((753.982239f / fConst0));
		float fConst81 = (1.0f / fConst80);
		float fConst82 = (((fConst81 + 0.25f) / fConst80) + 1.0f);
		fConst83 = (0.419999987f / (fConst80 * fConst82));
		fConst84 = (0.0f - fConst83);
		fConst85 = (1.0f / fConst82);
		fConst86 = (((fConst81 + -0.25f) / fConst80) + 1.0f);
		fConst87 = (2.0f * (1.0f - (1.0f / FaustSarangiDSP_faustpower2_f(fConst80))));
		fConst88 = (0.75f / fConst10);
		float fConst89 = std::tan((10053.0967f / fConst0));
		float fConst90 = (1.0f / fConst89);
		float fConst91 = (20106.1934f / fConst0);
		float fConst92 = (fConst0 * std::sin(fConst91));
		float fConst93 = (5026.54834f / fConst92);
		fConst94 = (1.0f / (((fConst90 + fConst93) / fConst89) + 1.0f));
		fConst95 = (2.0f * (1.0f - (1.0f / FaustSarangiDSP_faustpower2_f(fConst89))));
		float fConst96 = std::tan((816.814087f / fConst0));
		float fConst97 = (1.0f / fConst96);
		fConst98 = (1.0f / (((fConst97 + 1.41421354f) / fConst96) + 1.0f));
		float fConst99 = FaustSarangiDSP_faustpower2_f(fConst96);
		fConst100 = (1.0f / fConst99);
		float fConst101 = (1.0f / std::tan(fConst91));
		fConst102 = (1.0f / (fConst101 + 1.0f));
		fConst103 = (1.0f - fConst101);
		fConst104 = (0.625f / fConst0);
		fConst105 = (0.666666687f / fConst0);
		fConst106 = (0.666666687f * fConst0);
		fConst107 = (0.769230783f / fConst0);
		fConst108 = (0.5f * fConst0);
		fConst109 = (0.909090936f / fConst0);
		fConst110 = (0.333333343f * fConst0);
		fConst111 = (((fConst97 + -1.41421354f) / fConst96) + 1.0f);
		fConst112 = (2.0f * (1.0f - fConst100));
		fConst113 = (0.0f - (2.0f / fConst99));
		fConst114 = (((fConst90 - fConst93) / fConst89) + 1.0f);
		float fConst115 = (8938.60742f / fConst92);
		fConst116 = (((fConst90 + fConst115) / fConst89) + 1.0f);
		fConst117 = (((fConst90 - fConst115) / fConst89) + 1.0f);
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.80000000000000004f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.80000000000000004f);
		fHslider3 = FAUSTFLOAT(0.0f);
		fHslider4 = FAUSTFLOAT(293.66000000000003f);
		fHslider5 = FAUSTFLOAT(0.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider6 = FAUSTFLOAT(5.0f);
		fHslider7 = FAUSTFLOAT(0.62f);
		fHslider8 = FAUSTFLOAT(0.64000000000000001f);
		fHslider9 = FAUSTFLOAT(1.0f);
		fHslider10 = FAUSTFLOAT(0.84999999999999998f);
		fHslider11 = FAUSTFLOAT(0.0f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; (l0 < 2); l0 = (l0 + 1)) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; (l1 < 2); l1 = (l1 + 1)) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; (l2 < 2); l2 = (l2 + 1)) {
			iRec9[l2] = 0;
		}
		for (int l3 = 0; (l3 < 2); l3 = (l3 + 1)) {
			fRec22[l3] = 0.0f;
		}
		for (int l4 = 0; (l4 < 2); l4 = (l4 + 1)) {
			fRec21[l4] = 0.0f;
		}
		for (int l5 = 0; (l5 < 2); l5 = (l5 + 1)) {
			fRec23[l5] = 0.0f;
		}
		for (int l6 = 0; (l6 < 2); l6 = (l6 + 1)) {
			fRec30[l6] = 0.0f;
		}
		for (int l7 = 0; (l7 < 2); l7 = (l7 + 1)) {
			fRec31[l7] = 0.0f;
		}
		for (int l8 = 0; (l8 < 2); l8 = (l8 + 1)) {
			iRec32[l8] = 0;
		}
		for (int l9 = 0; (l9 < 2); l9 = (l9 + 1)) {
			fRec29[l9] = 0.0f;
		}
		for (int l10 = 0; (l10 < 2); l10 = (l10 + 1)) {
			fRec28[l10] = 0.0f;
		}
		for (int l11 = 0; (l11 < 2); l11 = (l11 + 1)) {
			fRec27[l11] = 0.0f;
		}
		for (int l12 = 0; (l12 < 2); l12 = (l12 + 1)) {
			fRec26[l12] = 0.0f;
		}
		for (int l13 = 0; (l13 < 2); l13 = (l13 + 1)) {
			fRec25[l13] = 0.0f;
		}
		for (int l14 = 0; (l14 < 2); l14 = (l14 + 1)) {
			fRec24[l14] = 0.0f;
		}
		for (int l15 = 0; (l15 < 2); l15 = (l15 + 1)) {
			fRec33[l15] = 0.0f;
		}
		for (int l16 = 0; (l16 < 2); l16 = (l16 + 1)) {
			fRec34[l16] = 0.0f;
		}
		for (int l19 = 0; (l19 < 2); l19 = (l19 + 1)) {
			fRec37[l19] = 0.0f;
		}
		for (int l20 = 0; (l20 < 2); l20 = (l20 + 1)) {
			fRec36[l20] = 0.0f;
		}
		for (int l21 = 0; (l21 < 2); l21 = (l21 + 1)) {
			fRec18[l21] = 0.0f;
		}
		for (int l22 = 0; (l22 < 2); l22 = (l22 + 1)) {
			fRec39[l22] = 0.0f;
		}
		for (int l23 = 0; (l23 < 2); l23 = (l23 + 1)) {
			fRec38[l23] = 0.0f;
		}
		for (int l24 = 0; (l24 < 2); l24 = (l24 + 1)) {
			fRec40[l24] = 0.0f;
		}
		for (int l25 = 0; (l25 < 4); l25 = (l25 + 1)) {
			fRec41[l25] = 0.0f;
		}
		IOTA = 0;
		for (int l26 = 0; (l26 < 2048); l26 = (l26 + 1)) {
			fRec42[l26] = 0.0f;
		}
		for (int l27 = 0; (l27 < 2); l27 = (l27 + 1)) {
			fVec2[l27] = 0.0f;
		}
		for (int l28 = 0; (l28 < 2); l28 = (l28 + 1)) {
			fRec44[l28] = 0.0f;
		}
		for (int l29 = 0; (l29 < 2); l29 = (l29 + 1)) {
			fRec43[l29] = 0.0f;
		}
		for (int l30 = 0; (l30 < 2); l30 = (l30 + 1)) {
			fRec45[l30] = 0.0f;
		}
		for (int l31 = 0; (l31 < 2); l31 = (l31 + 1)) {
			fRec46[l31] = 0.0f;
		}
		for (int l32 = 0; (l32 < 2); l32 = (l32 + 1)) {
			fRec53[l32] = 0.0f;
		}
		for (int l33 = 0; (l33 < 2); l33 = (l33 + 1)) {
			fRec54[l33] = 0.0f;
		}
		for (int l34 = 0; (l34 < 2); l34 = (l34 + 1)) {
			fRec52[l34] = 0.0f;
		}
		for (int l35 = 0; (l35 < 2); l35 = (l35 + 1)) {
			fRec51[l35] = 0.0f;
		}
		for (int l36 = 0; (l36 < 2); l36 = (l36 + 1)) {
			fRec50[l36] = 0.0f;
		}
		for (int l37 = 0; (l37 < 2); l37 = (l37 + 1)) {
			fRec49[l37] = 0.0f;
		}
		for (int l38 = 0; (l38 < 2); l38 = (l38 + 1)) {
			fRec48[l38] = 0.0f;
		}
		for (int l39 = 0; (l39 < 2); l39 = (l39 + 1)) {
			fRec47[l39] = 0.0f;
		}
		for (int l40 = 0; (l40 < 2048); l40 = (l40 + 1)) {
			fVec3[l40] = 0.0f;
		}
		for (int l41 = 0; (l41 < 2048); l41 = (l41 + 1)) {
			fRec15[l41] = 0.0f;
		}
		for (int l42 = 0; (l42 < 2); l42 = (l42 + 1)) {
			fRec17[l42] = 0.0f;
		}
		for (int l43 = 0; (l43 < 4); l43 = (l43 + 1)) {
			fRec14[l43] = 0.0f;
		}
		for (int l44 = 0; (l44 < 2048); l44 = (l44 + 1)) {
			fRec5[l44] = 0.0f;
		}
		for (int l45 = 0; (l45 < 2); l45 = (l45 + 1)) {
			fRec3[l45] = 0.0f;
		}
		for (int l46 = 0; (l46 < 2); l46 = (l46 + 1)) {
			fRec4[l46] = 0.0f;
		}
		for (int l47 = 0; (l47 < 2); l47 = (l47 + 1)) {
			fRec55[l47] = 0.0f;
		}
		for (int l48 = 0; (l48 < 2); l48 = (l48 + 1)) {
			fRec57[l48] = 0.0f;
		}
		for (int l49 = 0; (l49 < 3); l49 = (l49 + 1)) {
			fRec56[l49] = 0.0f;
		}
		for (int l50 = 0; (l50 < 3); l50 = (l50 + 1)) {
			fRec2[l50] = 0.0f;
		}
		for (int l51 = 0; (l51 < 3); l51 = (l51 + 1)) {
			fRec1[l51] = 0.0f;
		}
		for (int l52 = 0; (l52 < 3); l52 = (l52 + 1)) {
			fRec58[l52] = 0.0f;
		}
		for (int l53 = 0; (l53 < 3); l53 = (l53 + 1)) {
			fRec59[l53] = 0.0f;
		}
		for (int l54 = 0; (l54 < 3); l54 = (l54 + 1)) {
			fRec60[l54] = 0.0f;
		}
		for (int l55 = 0; (l55 < 3); l55 = (l55 + 1)) {
			fRec61[l55] = 0.0f;
		}
		for (int l56 = 0; (l56 < 2); l56 = (l56 + 1)) {
			fRec62[l56] = 0.0f;
		}
		for (int l57 = 0; (l57 < 2); l57 = (l57 + 1)) {
			fRec66[l57] = 0.0f;
		}
		for (int l58 = 0; (l58 < 2048); l58 = (l58 + 1)) {
			fVec4[l58] = 0.0f;
		}
		for (int l59 = 0; (l59 < 3); l59 = (l59 + 1)) {
			fRec65[l59] = 0.0f;
		}
		for (int l60 = 0; (l60 < 2); l60 = (l60 + 1)) {
			fRec68[l60] = 0.0f;
		}
		for (int l61 = 0; (l61 < 2048); l61 = (l61 + 1)) {
			fVec5[l61] = 0.0f;
		}
		for (int l62 = 0; (l62 < 3); l62 = (l62 + 1)) {
			fRec67[l62] = 0.0f;
		}
		for (int l63 = 0; (l63 < 2); l63 = (l63 + 1)) {
			fRec70[l63] = 0.0f;
		}
		for (int l64 = 0; (l64 < 1024); l64 = (l64 + 1)) {
			fVec6[l64] = 0.0f;
		}
		for (int l65 = 0; (l65 < 3); l65 = (l65 + 1)) {
			fRec69[l65] = 0.0f;
		}
		for (int l66 = 0; (l66 < 2); l66 = (l66 + 1)) {
			fRec72[l66] = 0.0f;
		}
		for (int l67 = 0; (l67 < 1024); l67 = (l67 + 1)) {
			fVec7[l67] = 0.0f;
		}
		for (int l68 = 0; (l68 < 3); l68 = (l68 + 1)) {
			fRec71[l68] = 0.0f;
		}
		for (int l69 = 0; (l69 < 3); l69 = (l69 + 1)) {
			fRec64[l69] = 0.0f;
		}
		for (int l70 = 0; (l70 < 3); l70 = (l70 + 1)) {
			fRec63[l70] = 0.0f;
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
	
	virtual FaustSarangiDSP* clone() {
		return new FaustSarangiDSP();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("sarangi");
		ui_interface->addHorizontalSlider("bowPosition", &fHslider2, FAUSTFLOAT(0.800000012f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("bowPressure", &fHslider8, FAUSTFLOAT(0.639999986f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("bowVelocity", &fHslider7, FAUSTFLOAT(0.620000005f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("calibration", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(-0.100000001f), FAUSTFLOAT(0.100000001f), FAUSTFLOAT(0.00100000005f));
		ui_interface->addHorizontalSlider("freq", &fHslider4, FAUSTFLOAT(293.660004f), FAUSTFLOAT(130.0f), FAUSTFLOAT(1000.0f), FAUSTFLOAT(0.100000001f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(0.800000012f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->declare(&fHslider1, "style", "knob");
		ui_interface->addHorizontalSlider("strike", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("taraf_freq", &fHslider11, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(600.0f), FAUSTFLOAT(0.100000001f));
		ui_interface->addHorizontalSlider("taraf_gain", &fHslider10, FAUSTFLOAT(0.850000024f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("velocity", &fHslider9, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("vibrato_depth", &fHslider5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0500000007f), FAUSTFLOAT(0.00100000005f));
		ui_interface->addHorizontalSlider("vibrato_rate", &fHslider6, FAUSTFLOAT(5.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.100000001f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = (fConst1 * float(fHslider0));
		float fSlow1 = float(fHslider1);
		int iSlow2 = (fSlow1 == 3.0f);
		int iSlow3 = (fSlow1 == 2.0f);
		float fSlow4 = (fConst1 * float(fHslider2));
		float fSlow5 = float(fHslider3);
		float fSlow6 = float(fHslider4);
		float fSlow7 = (0.00600000005f * fSlow6);
		float fSlow8 = (fConst1 * float(fHslider5));
		float fSlow9 = float(fButton0);
		float fSlow10 = (fConst23 * fSlow9);
		float fSlow11 = (fConst1 * float(fHslider6));
		int iSlow12 = (fSlow1 == 1.0f);
		float fSlow13 = (fConst1 * float(fHslider7));
		float fThen7 = (iSlow2 ? 0.0549999997f : 0.0240000002f);
		float fThen8 = (iSlow12 ? 0.0280000009f : 0.0549999997f);
		float fElse8 = (iSlow12 ? 0.00800000038f : fThen7);
		float fSlow14 = ((fSlow9 > 0.5f) ? fElse8 : fThen8);
		int iSlow15 = (std::fabs(fSlow14) < 1.1920929e-07f);
		float fThen10 = std::exp((0.0f - (fConst24 / (iSlow15 ? 1.0f : fSlow14))));
		float fSlow16 = (iSlow15 ? 0.0f : fThen10);
		float fSlow17 = (fSlow9 * (1.0f - fSlow16));
		float fSlow18 = (fConst1 * float(fHslider8));
		float fSlow19 = (fConst26 * fSlow9);
		float fSlow20 = (fConst28 * fSlow9);
		float fThen18 = (iSlow2 ? 0.0240000002f : 0.0480000004f);
		float fSlow21 = (iSlow3 ? 0.0680000037f : fThen18);
		float fSlow22 = (fConst1 * float(fHslider9));
		float fSlow23 = ((fConst1 * float(fHslider10)) * (iSlow2 ? 1.35000002f : 1.0f));
		float fSlow24 = float(fHslider11);
		int iSlow25 = (fSlow24 > 0.0f);
		float fSlow26 = (2.0f * std::max<float>(80.0f, fSlow24));
		for (int i0 = 0; (i0 < count); i0 = (i0 + 1)) {
			iVec0[0] = 1;
			float fTempFTZ0 = (fSlow0 + (fConst2 * fRec0[1]));
			fRec0[0] = ((std::fabs(fTempFTZ0) > 1.17549435e-38f) ? fTempFTZ0 : 0.0f);
			iRec9[0] = 0;
			float fTempFTZ1 = (float(iRec9[1]) - (0.989264667f * ((0.600000024f * fRec14[2]) + (0.200000003f * (fRec14[1] + fRec14[3])))));
			float fRec13 = ((std::fabs(fTempFTZ1) > 1.17549435e-38f) ? fTempFTZ1 : 0.0f);
			float fTempFTZ2 = (fSlow4 + (fConst2 * fRec22[1]));
			fRec22[0] = ((std::fabs(fTempFTZ2) > 1.17549435e-38f) ? fTempFTZ2 : 0.0f);
			float fThen1 = (iSlow3 ? 0.870000005f : fRec22[0]);
			float fTempFTZ3 = ((fConst2 * fRec21[1]) + (fConst1 * (iSlow2 ? 0.699999988f : fThen1)));
			fRec21[0] = ((std::fabs(fTempFTZ3) > 1.17549435e-38f) ? fTempFTZ3 : 0.0f);
			float fTempFTZ4 = (fSlow7 + (0.994000018f * fRec23[1]));
			fRec23[0] = ((std::fabs(fTempFTZ4) > 1.17549435e-38f) ? fTempFTZ4 : 0.0f);
			float fTempFTZ5 = ((fConst20 * fRec31[1]) + (fConst21 * fRec30[1]));
			fRec30[0] = ((std::fabs(fTempFTZ5) > 1.17549435e-38f) ? fTempFTZ5 : 0.0f);
			float fTemp0 = float((1 - iVec0[1]));
			float fTempFTZ6 = ((fTemp0 + (fConst21 * fRec31[1])) - (fConst20 * fRec30[1]));
			fRec31[0] = ((std::fabs(fTempFTZ6) > 1.17549435e-38f) ? fTempFTZ6 : 0.0f);
			int iTemp1 = ((fRec30[1] <= 0.0f) & (fRec30[0] > 0.0f));
			iRec32[0] = ((1103515245 * iRec32[1]) + 12345);
			float fTemp2 = float(iRec32[0]);
			float fTempFTZ7 = ((fRec29[1] * float((1 - iTemp1))) + (4.65661287e-10f * (fTemp2 * float(iTemp1))));
			fRec29[0] = ((std::fabs(fTempFTZ7) > 1.17549435e-38f) ? fTempFTZ7 : 0.0f);
			float fTempFTZ8 = (0.0f - (fConst17 * ((fConst18 * fRec28[1]) - (fRec29[0] + fRec29[1]))));
			fRec28[0] = ((std::fabs(fTempFTZ8) > 1.17549435e-38f) ? fTempFTZ8 : 0.0f);
			float fTempFTZ9 = (0.0f - (fConst17 * ((fConst18 * fRec27[1]) - (fRec28[0] + fRec28[1]))));
			fRec27[0] = ((std::fabs(fTempFTZ9) > 1.17549435e-38f) ? fTempFTZ9 : 0.0f);
			float fTempFTZ10 = (0.0f - (fConst17 * ((fConst18 * fRec26[1]) - (fRec27[0] + fRec27[1]))));
			fRec26[0] = ((std::fabs(fTempFTZ10) > 1.17549435e-38f) ? fTempFTZ10 : 0.0f);
			float fTempFTZ11 = (0.0f - (fConst17 * ((fConst18 * fRec25[1]) - (fRec26[0] + fRec26[1]))));
			fRec25[0] = ((std::fabs(fTempFTZ11) > 1.17549435e-38f) ? fTempFTZ11 : 0.0f);
			float fTempFTZ12 = (0.0f - (fConst17 * ((fConst18 * fRec24[1]) - (fRec25[0] + fRec25[1]))));
			fRec24[0] = ((std::fabs(fTempFTZ12) > 1.17549435e-38f) ? fTempFTZ12 : 0.0f);
			float fTempFTZ13 = (fSlow8 + (fConst2 * fRec33[1]));
			fRec33[0] = ((std::fabs(fTempFTZ13) > 1.17549435e-38f) ? fTempFTZ13 : 0.0f);
			float fTempFTZ14 = (fSlow10 + (fConst22 * fRec34[1]));
			fRec34[0] = ((std::fabs(fTempFTZ14) > 1.17549435e-38f) ? fTempFTZ14 : 0.0f);
			float fTempFTZ15 = (fSlow11 + (fConst2 * fRec37[1]));
			fRec37[0] = ((std::fabs(fTempFTZ15) > 1.17549435e-38f) ? fTempFTZ15 : 0.0f);
			float fTemp3 = (fRec36[1] + (fConst24 * std::max<float>(0.100000001f, fRec37[0])));
			float fTempFTZ16 = (fTemp3 - std::floor(fTemp3));
			fRec36[0] = ((std::fabs(fTempFTZ16) > 1.17549435e-38f) ? fTempFTZ16 : 0.0f);
			float fTemp4 = std::max<float>(110.0f, (fRec23[0] + (fSlow6 * ((0.00179999997f * fRec24[0]) + ((fRec33[0] * fRec34[0]) * ftbl0FaustSarangiDSPSIG0[int((65536.0f * fRec36[0]))])))));
			float fTemp5 = std::max<float>(0.0399999991f, (fSlow5 + ((340.0f / fTemp4) + -0.0799999982f)));
			float fTemp6 = (fConst15 * ((1.0f - fRec21[0]) * fTemp5));
			float fTemp7 = (fTemp6 + -1.49999499f);
			int iTemp8 = int(fTemp7);
			int iTemp9 = int(std::min<float>(fConst14, float(std::max<int>(0, int(iTemp8)))));
			float fTemp10 = std::floor(fTemp7);
			float fTemp11 = (fTemp6 + (-1.0f - fTemp10));
			float fTemp12 = (0.0f - fTemp11);
			float fTemp13 = (fTemp6 + (-2.0f - fTemp10));
			float fTemp14 = (0.0f - (0.5f * fTemp13));
			float fTemp15 = (fTemp6 + (-3.0f - fTemp10));
			float fTemp16 = (0.0f - (0.333333343f * fTemp15));
			float fTemp17 = (fTemp6 + (-4.0f - fTemp10));
			float fTemp18 = (0.0f - (0.25f * fTemp17));
			float fTemp19 = (fTemp6 - fTemp10);
			int iTemp20 = int(std::min<float>(fConst14, float(std::max<int>(0, int((iTemp8 + 1))))));
			float fTemp21 = (0.0f - fTemp13);
			float fTemp22 = (0.0f - (0.5f * fTemp15));
			float fTemp23 = (0.0f - (0.333333343f * fTemp17));
			int iTemp24 = int(std::min<float>(fConst14, float(std::max<int>(0, int((iTemp8 + 2))))));
			float fTemp25 = (0.0f - fTemp15);
			float fTemp26 = (0.0f - (0.5f * fTemp17));
			float fTemp27 = (fTemp11 * fTemp13);
			int iTemp28 = int(std::min<float>(fConst14, float(std::max<int>(0, int((iTemp8 + 3))))));
			float fTemp29 = (0.0f - fTemp17);
			float fTemp30 = (fTemp27 * fTemp15);
			int iTemp31 = int(std::min<float>(fConst14, float(std::max<int>(0, int((iTemp8 + 4))))));
			float fTempFTZ17 = (((((fRec5[((IOTA - (iTemp9 + 1)) & 2047)] * fTemp12) * fTemp14) * fTemp16) * fTemp18) + (fTemp19 * ((((((fRec5[((IOTA - (iTemp20 + 1)) & 2047)] * fTemp21) * fTemp22) * fTemp23) + (0.5f * (((fTemp11 * fRec5[((IOTA - (iTemp24 + 1)) & 2047)]) * fTemp25) * fTemp26))) + (0.166666672f * ((fTemp27 * fRec5[((IOTA - (iTemp28 + 1)) & 2047)]) * fTemp29))) + (0.0416666679f * (fTemp30 * fRec5[((IOTA - (iTemp31 + 1)) & 2047)])))));
			fRec18[0] = ((std::fabs(fTempFTZ17) > 1.17549435e-38f) ? fTempFTZ17 : 0.0f);
			float fTempFTZ18 = (fSlow13 + (fConst2 * fRec39[1]));
			fRec39[0] = ((std::fabs(fTempFTZ18) > 1.17549435e-38f) ? fTempFTZ18 : 0.0f);
			float fThen3 = (iSlow12 ? 0.680000007f : fRec39[0]);
			float fThen4 = (iSlow3 ? 0.660000026f : fThen3);
			float fTempFTZ19 = ((fConst2 * fRec38[1]) + (fConst1 * (iSlow2 ? 0.479999989f : fThen4)));
			fRec38[0] = ((std::fabs(fTempFTZ19) > 1.17549435e-38f) ? fTempFTZ19 : 0.0f);
			float fTempFTZ20 = ((fRec40[1] * fSlow16) + fSlow17);
			fRec40[0] = ((std::fabs(fTempFTZ20) > 1.17549435e-38f) ? fTempFTZ20 : 0.0f);
			float fTempFTZ21 = fRec3[1];
			fRec41[0] = ((std::fabs(fTempFTZ21) > 1.17549435e-38f) ? fTempFTZ21 : 0.0f);
			float fTempFTZ22 = (-1.0f * (0.99880147f * ((0.800000012f * fRec41[2]) + (0.100000001f * (fRec41[1] + fRec41[3])))));
			fRec42[(IOTA & 2047)] = ((std::fabs(fTempFTZ22) > 1.17549435e-38f) ? fTempFTZ22 : 0.0f);
			float fTemp32 = (fConst15 * (fRec21[0] * fTemp5));
			float fTemp33 = (fTemp32 + -1.49999499f);
			int iTemp34 = int(fTemp33);
			int iTemp35 = int(std::min<float>(fConst14, float(std::max<int>(0, int(iTemp34)))));
			float fTemp36 = std::floor(fTemp33);
			float fTemp37 = (fTemp32 + (-1.0f - fTemp36));
			float fTemp38 = (0.0f - fTemp37);
			float fTemp39 = (fTemp32 + (-2.0f - fTemp36));
			float fTemp40 = (0.0f - (0.5f * fTemp39));
			float fTemp41 = (fTemp32 + (-3.0f - fTemp36));
			float fTemp42 = (0.0f - (0.333333343f * fTemp41));
			float fTemp43 = (fTemp32 + (-4.0f - fTemp36));
			float fTemp44 = (0.0f - (0.25f * fTemp43));
			float fTemp45 = (fTemp32 - fTemp36);
			int iTemp46 = int(std::min<float>(fConst14, float(std::max<int>(0, int((iTemp34 + 1))))));
			float fTemp47 = (0.0f - fTemp39);
			float fTemp48 = (0.0f - (0.5f * fTemp41));
			float fTemp49 = (0.0f - (0.333333343f * fTemp43));
			int iTemp50 = int(std::min<float>(fConst14, float(std::max<int>(0, int((iTemp34 + 2))))));
			float fTemp51 = (0.0f - fTemp41);
			float fTemp52 = (0.0f - (0.5f * fTemp43));
			float fTemp53 = (fTemp37 * fTemp39);
			int iTemp54 = int(std::min<float>(fConst14, float(std::max<int>(0, int((iTemp34 + 3))))));
			float fTemp55 = (0.0f - fTemp43);
			float fTemp56 = (fTemp53 * fTemp41);
			int iTemp57 = int(std::min<float>(fConst14, float(std::max<int>(0, int((iTemp34 + 4))))));
			fVec2[0] = (((((fRec42[((IOTA - (iTemp35 + 2)) & 2047)] * fTemp38) * fTemp40) * fTemp42) * fTemp44) + (fTemp45 * ((((((fRec42[((IOTA - (iTemp46 + 2)) & 2047)] * fTemp47) * fTemp48) * fTemp49) + (0.5f * (((fTemp37 * fRec42[((IOTA - (iTemp50 + 2)) & 2047)]) * fTemp51) * fTemp52))) + (0.166666672f * ((fTemp53 * fRec42[((IOTA - (iTemp54 + 2)) & 2047)]) * fTemp55))) + (0.0416666679f * (fTemp56 * fRec42[((IOTA - (iTemp57 + 2)) & 2047)])))));
			float fTemp58 = ((fRec38[0] * fRec40[0]) - (fRec18[1] + fVec2[1]));
			float fTempFTZ23 = (fSlow18 + (fConst2 * fRec44[1]));
			fRec44[0] = ((std::fabs(fTempFTZ23) > 1.17549435e-38f) ? fTempFTZ23 : 0.0f);
			float fThen12 = (iSlow12 ? 0.720000029f : fRec44[0]);
			float fThen13 = (iSlow3 ? 0.779999971f : fThen12);
			float fTempFTZ24 = ((fConst2 * fRec43[1]) + (fConst1 * (iSlow2 ? 0.479999989f : fThen13)));
			fRec43[0] = ((std::fabs(fTempFTZ24) > 1.17549435e-38f) ? fTempFTZ24 : 0.0f);
			float fTempFTZ25 = (fSlow19 + (fConst25 * fRec45[1]));
			fRec45[0] = ((std::fabs(fTempFTZ25) > 1.17549435e-38f) ? fTempFTZ25 : 0.0f);
			float fTempFTZ26 = (fSlow20 + (fConst27 * fRec46[1]));
			fRec46[0] = ((std::fabs(fTempFTZ26) > 1.17549435e-38f) ? fTempFTZ26 : 0.0f);
			float fTemp59 = (fRec45[0] * (1.0f - fRec46[0]));
			float fThen14 = (0.140000001f * fTemp59);
			float fThen15 = (iSlow2 ? 0.0f : fThen14);
			float fElse15 = (0.280000001f * fTemp59);
			float fTemp60 = (fRec43[0] + (iSlow12 ? fElse15 : fThen15));
			float fTempFTZ27 = ((fConst33 * fRec54[1]) + (fConst34 * fRec53[1]));
			fRec53[0] = ((std::fabs(fTempFTZ27) > 1.17549435e-38f) ? fTempFTZ27 : 0.0f);
			float fTempFTZ28 = ((fTemp0 + (fConst34 * fRec54[1])) - (fConst33 * fRec53[1]));
			fRec54[0] = ((std::fabs(fTempFTZ28) > 1.17549435e-38f) ? fTempFTZ28 : 0.0f);
			int iTemp61 = ((fRec53[1] <= 0.0f) & (fRec53[0] > 0.0f));
			float fTempFTZ29 = ((fRec52[1] * float((1 - iTemp61))) + (4.65661287e-10f * (fTemp2 * float(iTemp61))));
			fRec52[0] = ((std::fabs(fTempFTZ29) > 1.17549435e-38f) ? fTempFTZ29 : 0.0f);
			float fTempFTZ30 = (0.0f - (fConst30 * ((fConst31 * fRec51[1]) - (fRec52[0] + fRec52[1]))));
			fRec51[0] = ((std::fabs(fTempFTZ30) > 1.17549435e-38f) ? fTempFTZ30 : 0.0f);
			float fTempFTZ31 = (0.0f - (fConst30 * ((fConst31 * fRec50[1]) - (fRec51[0] + fRec51[1]))));
			fRec50[0] = ((std::fabs(fTempFTZ31) > 1.17549435e-38f) ? fTempFTZ31 : 0.0f);
			float fTempFTZ32 = (0.0f - (fConst30 * ((fConst31 * fRec49[1]) - (fRec50[0] + fRec50[1]))));
			fRec49[0] = ((std::fabs(fTempFTZ32) > 1.17549435e-38f) ? fTempFTZ32 : 0.0f);
			float fTempFTZ33 = (0.0f - (fConst30 * ((fConst31 * fRec48[1]) - (fRec49[0] + fRec49[1]))));
			fRec48[0] = ((std::fabs(fTempFTZ33) > 1.17549435e-38f) ? fTempFTZ33 : 0.0f);
			float fTempFTZ34 = (0.0f - (fConst30 * ((fConst31 * fRec47[1]) - (fRec48[0] + fRec48[1]))));
			fRec47[0] = ((std::fabs(fTempFTZ34) > 1.17549435e-38f) ? fTempFTZ34 : 0.0f);
			float fTemp62 = (fTemp58 * std::min<float>(1.0f, (1.0f / FaustSarangiDSP_faustpower4_f((std::fabs((fTemp58 * (5.0f - (4.0f * (fRec40[0] * (fTemp60 + (0.0799999982f * ((fRec40[0] * fRec47[0]) * fTemp60)))))))) + 0.75f)))));
			float fTempFTZ35 = (fRec18[1] + fTemp62);
			float fRec19 = ((std::fabs(fTempFTZ35) > 1.17549435e-38f) ? fTempFTZ35 : 0.0f);
			float fTemp63 = (fVec2[1] + fTemp62);
			fVec3[(IOTA & 2047)] = fTemp63;
			float fTempFTZ36 = (((((fTemp12 * fTemp14) * fTemp16) * fTemp18) * fVec3[((IOTA - iTemp9) & 2047)]) + (fTemp19 * ((((((fTemp21 * fTemp22) * fTemp23) * fVec3[((IOTA - iTemp20) & 2047)]) + (0.5f * (((fTemp11 * fTemp25) * fTemp26) * fVec3[((IOTA - iTemp24) & 2047)]))) + (0.166666672f * ((fTemp27 * fTemp29) * fVec3[((IOTA - iTemp28) & 2047)]))) + (0.0416666679f * (fTemp30 * fVec3[((IOTA - iTemp31) & 2047)])))));
			float fRec20 = ((std::fabs(fTempFTZ36) > 1.17549435e-38f) ? fTempFTZ36 : 0.0f);
			float fTempFTZ37 = fRec19;
			fRec15[(IOTA & 2047)] = ((std::fabs(fTempFTZ37) > 1.17549435e-38f) ? fTempFTZ37 : 0.0f);
			float fTempFTZ38 = (((((fTemp38 * fTemp40) * fTemp42) * fTemp44) * fRec15[((IOTA - (iTemp35 + 1)) & 2047)]) + (fTemp45 * ((((((fTemp47 * fTemp48) * fTemp49) * fRec15[((IOTA - (iTemp46 + 1)) & 2047)]) + (0.5f * (((fTemp37 * fTemp51) * fTemp52) * fRec15[((IOTA - (iTemp50 + 1)) & 2047)]))) + (0.166666672f * ((fTemp53 * fTemp55) * fRec15[((IOTA - (iTemp54 + 1)) & 2047)]))) + (0.0416666679f * (fTemp56 * fRec15[((IOTA - (iTemp57 + 1)) & 2047)])))));
			float fRec16 = ((std::fabs(fTempFTZ38) > 1.17549435e-38f) ? fTempFTZ38 : 0.0f);
			float fTempFTZ39 = fRec20;
			fRec17[0] = ((std::fabs(fTempFTZ39) > 1.17549435e-38f) ? fTempFTZ39 : 0.0f);
			float fTempFTZ40 = fRec17[1];
			fRec14[0] = ((std::fabs(fTempFTZ40) > 1.17549435e-38f) ? fTempFTZ40 : 0.0f);
			float fTempFTZ41 = fRec13;
			float fRec10 = ((std::fabs(fTempFTZ41) > 1.17549435e-38f) ? fTempFTZ41 : 0.0f);
			float fTempFTZ42 = fRec14[0];
			float fTemp64 = ((std::fabs(fTempFTZ42) > 1.17549435e-38f) ? fTempFTZ42 : 0.0f);
			float fRec11 = fTemp64;
			float fRec12 = fTemp64;
			float fTempFTZ43 = fRec10;
			fRec5[(IOTA & 2047)] = ((std::fabs(fTempFTZ43) > 1.17549435e-38f) ? fTempFTZ43 : 0.0f);
			float fTempFTZ44 = fRec16;
			float fRec6 = ((std::fabs(fTempFTZ44) > 1.17549435e-38f) ? fTempFTZ44 : 0.0f);
			float fTempFTZ45 = fRec11;
			float fRec7 = ((std::fabs(fTempFTZ45) > 1.17549435e-38f) ? fTempFTZ45 : 0.0f);
			float fTempFTZ46 = fRec12;
			float fRec8 = ((std::fabs(fTempFTZ46) > 1.17549435e-38f) ? fTempFTZ46 : 0.0f);
			float fTempFTZ47 = fRec6;
			fRec3[0] = ((std::fabs(fTempFTZ47) > 1.17549435e-38f) ? fTempFTZ47 : 0.0f);
			float fTempFTZ48 = fRec8;
			fRec4[0] = ((std::fabs(fTempFTZ48) > 1.17549435e-38f) ? fTempFTZ48 : 0.0f);
			float fTempFTZ49 = (0.0f - (fConst36 * ((fConst37 * fRec55[1]) - (fRec4[0] + fRec4[1]))));
			fRec55[0] = ((std::fabs(fTempFTZ49) > 1.17549435e-38f) ? fTempFTZ49 : 0.0f);
			float fTempFTZ50 = (fSlow22 + (fConst2 * fRec57[1]));
			fRec57[0] = ((std::fabs(fTempFTZ50) > 1.17549435e-38f) ? fTempFTZ50 : 0.0f);
			float fTempFTZ51 = ((4.65661287e-10f * (((fRec40[0] * fTemp2) * fSlow21) * ((0.300000012f * fRec57[0]) + 0.699999988f))) - (fConst40 * ((fConst43 * fRec56[2]) + (fConst44 * fRec56[1]))));
			fRec56[0] = ((std::fabs(fTempFTZ51) > 1.17549435e-38f) ? fTempFTZ51 : 0.0f);
			float fTempFTZ52 = (((iSlow2 ? fRec55[0] : fRec4[0]) + (fConst40 * (((fConst42 * fRec56[0]) + (fConst45 * fRec56[1])) + (fConst42 * fRec56[2])))) - (fConst11 * ((fConst46 * fRec2[2]) + (fConst47 * fRec2[1]))));
			fRec2[0] = ((std::fabs(fTempFTZ52) > 1.17549435e-38f) ? fTempFTZ52 : 0.0f);
			float fTemp65 = (((fConst13 * fRec2[0]) + (fConst48 * fRec2[1])) + (fConst13 * fRec2[2]));
			float fTemp66 = (fTemp65 * (1.0f - (fConst49 * FaustSarangiDSP_faustpower2_f(fTemp65))));
			float fTemp67 = (fConst11 * fTemp66);
			float fTempFTZ53 = (fTemp67 - (fConst50 * ((fConst51 * fRec1[2]) + (fConst52 * fRec1[1]))));
			fRec1[0] = ((std::fabs(fTempFTZ53) > 1.17549435e-38f) ? fTempFTZ53 : 0.0f);
			float fTempFTZ54 = (fTemp67 - (fConst58 * ((fConst59 * fRec58[2]) + (fConst60 * fRec58[1]))));
			fRec58[0] = ((std::fabs(fTempFTZ54) > 1.17549435e-38f) ? fTempFTZ54 : 0.0f);
			float fTempFTZ55 = (fTemp67 - (fConst66 * ((fConst67 * fRec59[2]) + (fConst68 * fRec59[1]))));
			fRec59[0] = ((std::fabs(fTempFTZ55) > 1.17549435e-38f) ? fTempFTZ55 : 0.0f);
			float fTempFTZ56 = (fTemp67 - (fConst74 * ((fConst75 * fRec60[2]) + (fConst76 * fRec60[1]))));
			fRec60[0] = ((std::fabs(fTempFTZ56) > 1.17549435e-38f) ? fTempFTZ56 : 0.0f);
			float fTempFTZ57 = (fTemp67 - (fConst85 * ((fConst86 * fRec61[2]) + (fConst87 * fRec61[1]))));
			fRec61[0] = ((std::fabs(fTempFTZ57) > 1.17549435e-38f) ? fTempFTZ57 : 0.0f);
			float fTempFTZ58 = ((fConst2 * fRec62[1]) + fSlow23);
			fRec62[0] = ((std::fabs(fTempFTZ58) > 1.17549435e-38f) ? fTempFTZ58 : 0.0f);
			float fTempFTZ59 = (0.0f - (fConst102 * ((fConst103 * fRec66[1]) - (fRec65[1] + fRec65[2]))));
			fRec66[0] = ((std::fabs(fTempFTZ59) > 1.17549435e-38f) ? fTempFTZ59 : 0.0f);
			float fTemp68 = (iSlow25 ? fSlow26 : fTemp4);
			float fTemp69 = std::max<float>(2.0f, (fConst0 / fTemp68));
			float fTemp70 = (0.219999999f * fRec4[0]);
			float fTemp71 = ((fRec66[0] * std::pow(0.00100000005f, (fConst104 * fTemp69))) + fTemp70);
			fVec4[(IOTA & 2047)] = fTemp71;
			float fTemp72 = (fTemp69 + -0.999994993f);
			int iTemp73 = int(fTemp72);
			float fTemp74 = std::floor(fTemp72);
			float fTemp75 = (fTemp69 + (-1.0f - fTemp74));
			float fTemp76 = (fTemp69 + (-2.0f - fTemp74));
			float fTemp77 = (fTemp69 + (-3.0f - fTemp74));
			float fTempFTZ60 = ((((fVec4[((IOTA - std::min<int>(4096, int(std::max<int>(0, int(iTemp73))))) & 2047)] * (0.0f - fTemp75)) * (0.0f - (0.5f * fTemp76))) * (0.0f - (0.333333343f * fTemp77))) + ((fTemp69 - fTemp74) * ((((fVec4[((IOTA - std::min<int>(4096, int(std::max<int>(0, int((iTemp73 + 1)))))) & 2047)] * (0.0f - fTemp76)) * (0.0f - (0.5f * fTemp77))) + (0.5f * ((fTemp75 * fVec4[((IOTA - std::min<int>(4096, int(std::max<int>(0, int((iTemp73 + 2)))))) & 2047)]) * (0.0f - fTemp77)))) + (0.166666672f * ((fTemp75 * fTemp76) * fVec4[((IOTA - std::min<int>(4096, int(std::max<int>(0, int((iTemp73 + 3)))))) & 2047)])))));
			fRec65[0] = ((std::fabs(fTempFTZ60) > 1.17549435e-38f) ? fTempFTZ60 : 0.0f);
			float fTempFTZ61 = (0.0f - (fConst102 * ((fConst103 * fRec68[1]) - (fRec67[1] + fRec67[2]))));
			fRec68[0] = ((std::fabs(fTempFTZ61) > 1.17549435e-38f) ? fTempFTZ61 : 0.0f);
			float fTemp78 = std::max<float>(2.0f, (fConst106 / fTemp68));
			float fTemp79 = (fTemp70 + (fRec68[0] * std::pow(0.00100000005f, (fConst105 * fTemp78))));
			fVec5[(IOTA & 2047)] = fTemp79;
			float fTemp80 = (fTemp78 + -0.999994993f);
			int iTemp81 = int(fTemp80);
			float fTemp82 = std::floor(fTemp80);
			float fTemp83 = (fTemp78 + (-1.0f - fTemp82));
			float fTemp84 = (fTemp78 + (-2.0f - fTemp82));
			float fTemp85 = (fTemp78 + (-3.0f - fTemp82));
			float fTempFTZ62 = ((((fVec5[((IOTA - std::min<int>(4096, int(std::max<int>(0, int(iTemp81))))) & 2047)] * (0.0f - fTemp83)) * (0.0f - (0.5f * fTemp84))) * (0.0f - (0.333333343f * fTemp85))) + ((fTemp78 - fTemp82) * ((((fVec5[((IOTA - std::min<int>(4096, int(std::max<int>(0, int((iTemp81 + 1)))))) & 2047)] * (0.0f - fTemp84)) * (0.0f - (0.5f * fTemp85))) + (0.5f * ((fTemp83 * fVec5[((IOTA - std::min<int>(4096, int(std::max<int>(0, int((iTemp81 + 2)))))) & 2047)]) * (0.0f - fTemp85)))) + (0.166666672f * ((fTemp83 * fTemp84) * fVec5[((IOTA - std::min<int>(4096, int(std::max<int>(0, int((iTemp81 + 3)))))) & 2047)])))));
			fRec67[0] = ((std::fabs(fTempFTZ62) > 1.17549435e-38f) ? fTempFTZ62 : 0.0f);
			float fTempFTZ63 = (0.0f - (fConst102 * ((fConst103 * fRec70[1]) - (fRec69[1] + fRec69[2]))));
			fRec70[0] = ((std::fabs(fTempFTZ63) > 1.17549435e-38f) ? fTempFTZ63 : 0.0f);
			float fTemp86 = std::max<float>(2.0f, (fConst108 / fTemp68));
			float fTemp87 = (fTemp70 + (fRec70[0] * std::pow(0.00100000005f, (fConst107 * fTemp86))));
			fVec6[(IOTA & 1023)] = fTemp87;
			float fTemp88 = (fTemp86 + -0.999994993f);
			int iTemp89 = int(fTemp88);
			float fTemp90 = std::floor(fTemp88);
			float fTemp91 = (fTemp86 + (-1.0f - fTemp90));
			float fTemp92 = (fTemp86 + (-2.0f - fTemp90));
			float fTemp93 = (fTemp86 + (-3.0f - fTemp90));
			float fTempFTZ64 = ((((fVec6[((IOTA - std::min<int>(4096, int(std::max<int>(0, int(iTemp89))))) & 1023)] * (0.0f - fTemp91)) * (0.0f - (0.5f * fTemp92))) * (0.0f - (0.333333343f * fTemp93))) + ((fTemp86 - fTemp90) * ((((fVec6[((IOTA - std::min<int>(4096, int(std::max<int>(0, int((iTemp89 + 1)))))) & 1023)] * (0.0f - fTemp92)) * (0.0f - (0.5f * fTemp93))) + (0.5f * ((fTemp91 * fVec6[((IOTA - std::min<int>(4096, int(std::max<int>(0, int((iTemp89 + 2)))))) & 1023)]) * (0.0f - fTemp93)))) + (0.166666672f * ((fTemp91 * fTemp92) * fVec6[((IOTA - std::min<int>(4096, int(std::max<int>(0, int((iTemp89 + 3)))))) & 1023)])))));
			fRec69[0] = ((std::fabs(fTempFTZ64) > 1.17549435e-38f) ? fTempFTZ64 : 0.0f);
			float fTempFTZ65 = (0.0f - (fConst102 * ((fConst103 * fRec72[1]) - (fRec71[1] + fRec71[2]))));
			fRec72[0] = ((std::fabs(fTempFTZ65) > 1.17549435e-38f) ? fTempFTZ65 : 0.0f);
			float fTemp94 = std::max<float>(2.0f, (fConst110 / fTemp68));
			float fTemp95 = (fTemp70 + (fRec72[0] * std::pow(0.00100000005f, (fConst109 * fTemp94))));
			fVec7[(IOTA & 1023)] = fTemp95;
			float fTemp96 = (fTemp94 + -0.999994993f);
			int iTemp97 = int(fTemp96);
			float fTemp98 = std::floor(fTemp96);
			float fTemp99 = (fTemp94 + (-1.0f - fTemp98));
			float fTemp100 = (fTemp94 + (-2.0f - fTemp98));
			float fTemp101 = (fTemp94 + (-3.0f - fTemp98));
			float fTempFTZ66 = ((((fVec7[((IOTA - std::min<int>(4096, int(std::max<int>(0, int(iTemp97))))) & 1023)] * (0.0f - fTemp99)) * (0.0f - (0.5f * fTemp100))) * (0.0f - (0.333333343f * fTemp101))) + ((fTemp94 - fTemp98) * ((((fVec7[((IOTA - std::min<int>(4096, int(std::max<int>(0, int((iTemp97 + 1)))))) & 1023)] * (0.0f - fTemp100)) * (0.0f - (0.5f * fTemp101))) + (0.5f * ((fTemp99 * fVec7[((IOTA - std::min<int>(4096, int(std::max<int>(0, int((iTemp97 + 2)))))) & 1023)]) * (0.0f - fTemp101)))) + (0.166666672f * ((fTemp99 * fTemp100) * fVec7[((IOTA - std::min<int>(4096, int(std::max<int>(0, int((iTemp97 + 3)))))) & 1023)])))));
			fRec71[0] = ((std::fabs(fTempFTZ66) > 1.17549435e-38f) ? fTempFTZ66 : 0.0f);
			float fTempFTZ67 = ((0.479999989f * (((fRec65[0] + fRec67[0]) + fRec69[0]) + fRec71[0])) - (fConst98 * ((fConst111 * fRec64[2]) + (fConst112 * fRec64[1]))));
			fRec64[0] = ((std::fabs(fTempFTZ67) > 1.17549435e-38f) ? fTempFTZ67 : 0.0f);
			float fTemp102 = (fConst95 * fRec63[1]);
			float fTempFTZ68 = ((fConst98 * (((fConst100 * fRec64[0]) + (fConst113 * fRec64[1])) + (fConst100 * fRec64[2]))) - (fConst94 * ((fConst114 * fRec63[2]) + fTemp102)));
			fRec63[0] = ((std::fabs(fTempFTZ68) > 1.17549435e-38f) ? fTempFTZ68 : 0.0f);
			output0[i0] = FAUSTFLOAT(std::max<float>(-0.949999988f, std::min<float>(0.949999988f, (0.850000024f * (fRec0[0] * float(tanhf(float(((0.579999983f * ((fConst7 * fRec1[2]) + ((fConst6 * fRec1[0]) + ((0.5f * (((fConst57 * fRec58[0]) + (fConst65 * fRec59[0])) + (fConst73 * fRec60[0]))) + ((fConst77 * fRec60[2]) + ((fConst78 * fRec59[2]) + ((fConst79 * fRec58[2]) + ((fConst84 * fRec61[2]) + ((fConst83 * fRec61[0]) + (fConst88 * fTemp66)))))))))) + (fConst94 * (fRec62[0] * ((fTemp102 + (fConst116 * fRec63[0])) + (fConst117 * fRec63[2])))))))))))));
			iVec0[1] = iVec0[0];
			fRec0[1] = fRec0[0];
			iRec9[1] = iRec9[0];
			fRec22[1] = fRec22[0];
			fRec21[1] = fRec21[0];
			fRec23[1] = fRec23[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			iRec32[1] = iRec32[0];
			fRec29[1] = fRec29[0];
			fRec28[1] = fRec28[0];
			fRec27[1] = fRec27[0];
			fRec26[1] = fRec26[0];
			fRec25[1] = fRec25[0];
			fRec24[1] = fRec24[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec37[1] = fRec37[0];
			fRec36[1] = fRec36[0];
			fRec18[1] = fRec18[0];
			fRec39[1] = fRec39[0];
			fRec38[1] = fRec38[0];
			fRec40[1] = fRec40[0];
			for (int j0 = 3; (j0 > 0); j0 = (j0 - 1)) {
				fRec41[j0] = fRec41[(j0 - 1)];
			}
			IOTA = (IOTA + 1);
			fVec2[1] = fVec2[0];
			fRec44[1] = fRec44[0];
			fRec43[1] = fRec43[0];
			fRec45[1] = fRec45[0];
			fRec46[1] = fRec46[0];
			fRec53[1] = fRec53[0];
			fRec54[1] = fRec54[0];
			fRec52[1] = fRec52[0];
			fRec51[1] = fRec51[0];
			fRec50[1] = fRec50[0];
			fRec49[1] = fRec49[0];
			fRec48[1] = fRec48[0];
			fRec47[1] = fRec47[0];
			fRec17[1] = fRec17[0];
			for (int j1 = 3; (j1 > 0); j1 = (j1 - 1)) {
				fRec14[j1] = fRec14[(j1 - 1)];
			}
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec55[1] = fRec55[0];
			fRec57[1] = fRec57[0];
			fRec56[2] = fRec56[1];
			fRec56[1] = fRec56[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
			fRec58[2] = fRec58[1];
			fRec58[1] = fRec58[0];
			fRec59[2] = fRec59[1];
			fRec59[1] = fRec59[0];
			fRec60[2] = fRec60[1];
			fRec60[1] = fRec60[0];
			fRec61[2] = fRec61[1];
			fRec61[1] = fRec61[0];
			fRec62[1] = fRec62[0];
			fRec66[1] = fRec66[0];
			fRec65[2] = fRec65[1];
			fRec65[1] = fRec65[0];
			fRec68[1] = fRec68[0];
			fRec67[2] = fRec67[1];
			fRec67[1] = fRec67[0];
			fRec70[1] = fRec70[0];
			fRec69[2] = fRec69[1];
			fRec69[1] = fRec69[0];
			fRec72[1] = fRec72[0];
			fRec71[2] = fRec71[1];
			fRec71[1] = fRec71[0];
			fRec64[2] = fRec64[1];
			fRec64[1] = fRec64[0];
			fRec63[2] = fRec63[1];
			fRec63[1] = fRec63[0];
		}
	}

};

#endif
