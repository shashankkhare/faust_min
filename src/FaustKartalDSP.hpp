/* ------------------------------------------------------------
copyright: "Copyright (c) 2026 Shashank Khare, MIT License"
name: "kartal"
Code generated with Faust 2.37.3 (https://faust.grame.fr)
Compilation options: -lang cpp -es 1 -single -ftz 1
------------------------------------------------------------ */

#ifndef  __FaustKartalDSP_H__
#define  __FaustKartalDSP_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <float.h>
#include <math.h>

static float FaustKartalDSP_faustpower2_f(float value) {
	return (value * value);
}

#ifndef FAUSTCLASS 
#define FAUSTCLASS FaustKartalDSP
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

class FaustKartalDSP : public dsp {
	
 private:
	
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst2;
	float fConst3;
	float fConst6;
	float fConst8;
	float fConst11;
	float fConst13;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fVec1[2];
	int iRec4[2];
	float fConst14;
	float fConst15;
	int iRec5[2];
	float fConst16;
	float fConst17;
	float fConst18;
	float fRec3[3];
	float fConst19;
	float fConst20;
	float fConst21;
	FAUSTFLOAT fHslider2;
	float fConst22;
	FAUSTFLOAT fHslider3;
	float fRec2[3];
	float fRec6[3];
	float fRec7[3];
	float fRec8[3];
	float fConst23;
	float fConst24;
	float fRec1[3];
	float fConst25;
	float fVec2[2];
	float fRec0[2];
	FAUSTFLOAT fHslider4;
	float fConst29;
	int iRec11[2];
	float fConst30;
	float fConst31;
	float fVec3[2];
	float fConst32;
	float fConst33;
	float fConst34;
	float fRec10[2];
	float fConst37;
	float fConst38;
	float fRec9[3];
	float fVec4[2];
	float fRec16[2];
	float fConst39;
	float fRec15[3];
	float fVec5[2];
	float fRec18[2];
	float fConst40;
	float fRec17[3];
	float fVec6[2];
	float fRec20[2];
	float fConst41;
	float fRec19[3];
	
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
		m->declare("filename", "kartal.dsp");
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
		m->declare("name", "kartal");
		m->declare("noises.lib/name", "Faust Noise Generator Library");
		m->declare("noises.lib/version", "0.1");
		m->declare("physmodels.lib/name", "Faust Physical Models Library");
		m->declare("physmodels.lib/version", "0.1");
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
		float fConst1 = (1.0f / std::tan((26703.5371f / fConst0)));
		fConst2 = (1.0f / (fConst1 + 1.0f));
		fConst3 = (1.0f - fConst1);
		float fConst4 = std::tan((1256.63708f / fConst0));
		float fConst5 = (1.0f / fConst4);
		fConst6 = (1.0f / (((fConst5 + 1.41421354f) / fConst4) + 1.0f));
		float fConst7 = FaustKartalDSP_faustpower2_f(fConst4);
		fConst8 = (1.0f / fConst7);
		float fConst9 = std::tan((1413.71667f / fConst0));
		float fConst10 = (1.0f / fConst9);
		fConst11 = (1.0f / (((fConst10 + 1.41421354f) / fConst9) + 1.0f));
		float fConst12 = FaustKartalDSP_faustpower2_f(fConst9);
		fConst13 = (1.0f / fConst12);
		fConst14 = std::max<float>(1.0f, (0.000119999997f * fConst0));
		fConst15 = (1.0f / fConst14);
		fConst16 = (1.0f / std::max<float>(1.0f, (0.00219999999f * fConst0)));
		fConst17 = (((fConst10 + -1.41421354f) / fConst9) + 1.0f);
		fConst18 = (2.0f * (1.0f - fConst13));
		fConst19 = (0.0f - (2.0f / fConst12));
		fConst20 = (6.28318548f / fConst0);
		fConst21 = (0.439999998f * fConst0);
		fConst22 = (1.0f / fConst0);
		fConst23 = (((fConst5 + -1.41421354f) / fConst4) + 1.0f);
		fConst24 = (2.0f * (1.0f - fConst8));
		fConst25 = (0.0f - (2.0f / fConst7));
		float fConst26 = std::tan((6911.50391f / fConst0));
		float fConst27 = (1.0f / fConst26);
		float fConst28 = (fConst27 + 1.0f);
		fConst29 = (0.0f - (1.0f / (fConst26 * fConst28)));
		fConst30 = std::max<float>(1.0f, (0.00100000005f * fConst0));
		fConst31 = (1.0f / fConst30);
		fConst32 = (1.0f / fConst28);
		fConst33 = (4.65661287e-10f / fConst26);
		fConst34 = (1.0f - fConst27);
		float fConst35 = std::pow(0.00100000005f, (18.181818f / fConst0));
		float fConst36 = (0.0f - (2.0f * fConst35));
		fConst37 = (std::cos((24190.2637f / fConst0)) * fConst36);
		fConst38 = FaustKartalDSP_faustpower2_f(fConst35);
		fConst39 = (std::cos((30913.2715f / fConst0)) * fConst36);
		fConst40 = (std::cos((38830.0859f / fConst0)) * fConst36);
		fConst41 = (std::cos((47375.2188f / fConst0)) * fConst36);
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.80000000000000004f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(1050.0f);
		fHslider3 = FAUSTFLOAT(0.0f);
		fHslider4 = FAUSTFLOAT(0.34999999999999998f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; (l0 < 2); l0 = (l0 + 1)) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; (l1 < 2); l1 = (l1 + 1)) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; (l2 < 2); l2 = (l2 + 1)) {
			iRec4[l2] = 0;
		}
		for (int l3 = 0; (l3 < 2); l3 = (l3 + 1)) {
			iRec5[l3] = 0;
		}
		for (int l4 = 0; (l4 < 3); l4 = (l4 + 1)) {
			fRec3[l4] = 0.0f;
		}
		for (int l5 = 0; (l5 < 3); l5 = (l5 + 1)) {
			fRec2[l5] = 0.0f;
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
			fRec1[l9] = 0.0f;
		}
		for (int l10 = 0; (l10 < 2); l10 = (l10 + 1)) {
			fVec2[l10] = 0.0f;
		}
		for (int l11 = 0; (l11 < 2); l11 = (l11 + 1)) {
			fRec0[l11] = 0.0f;
		}
		for (int l12 = 0; (l12 < 2); l12 = (l12 + 1)) {
			iRec11[l12] = 0;
		}
		for (int l13 = 0; (l13 < 2); l13 = (l13 + 1)) {
			fVec3[l13] = 0.0f;
		}
		for (int l14 = 0; (l14 < 2); l14 = (l14 + 1)) {
			fRec10[l14] = 0.0f;
		}
		for (int l15 = 0; (l15 < 3); l15 = (l15 + 1)) {
			fRec9[l15] = 0.0f;
		}
		for (int l16 = 0; (l16 < 2); l16 = (l16 + 1)) {
			fVec4[l16] = 0.0f;
		}
		for (int l17 = 0; (l17 < 2); l17 = (l17 + 1)) {
			fRec16[l17] = 0.0f;
		}
		for (int l18 = 0; (l18 < 3); l18 = (l18 + 1)) {
			fRec15[l18] = 0.0f;
		}
		for (int l19 = 0; (l19 < 2); l19 = (l19 + 1)) {
			fVec5[l19] = 0.0f;
		}
		for (int l20 = 0; (l20 < 2); l20 = (l20 + 1)) {
			fRec18[l20] = 0.0f;
		}
		for (int l21 = 0; (l21 < 3); l21 = (l21 + 1)) {
			fRec17[l21] = 0.0f;
		}
		for (int l22 = 0; (l22 < 2); l22 = (l22 + 1)) {
			fVec6[l22] = 0.0f;
		}
		for (int l23 = 0; (l23 < 2); l23 = (l23 + 1)) {
			fRec20[l23] = 0.0f;
		}
		for (int l24 = 0; (l24 < 3); l24 = (l24 + 1)) {
			fRec19[l24] = 0.0f;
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
	
	virtual FaustKartalDSP* clone() {
		return new FaustKartalDSP();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("kartal");
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(1050.0f), FAUSTFLOAT(700.0f), FAUSTFLOAT(1800.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(0.800000012f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->addHorizontalSlider("jingle_mix", &fHslider4, FAUSTFLOAT(0.349999994f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("strike", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("velocity", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = (0.449999988f * float(fHslider0));
		float fSlow1 = float(fHslider1);
		float fSlow2 = float(fButton0);
		float fSlow3 = std::max<float>(650.0f, std::min<float>(1900.0f, float(fHslider2)));
		float fSlow4 = std::cos((fConst20 * std::min<float>(fConst21, fSlow3)));
		int iSlow5 = (float(fHslider3) >= 0.5f);
		float fSlow6 = (iSlow5 ? 0.379999995f : 1.0f);
		float fSlow7 = std::pow(0.00100000005f, (fConst22 / std::max<float>(0.00600000005f, (0.0320000015f * fSlow6))));
		float fSlow8 = (0.0f - (2.0f * fSlow7));
		float fSlow9 = FaustKartalDSP_faustpower2_f(fSlow7);
		float fSlow10 = std::cos((fConst20 * std::min<float>(fConst21, (1.87f * fSlow3))));
		float fSlow11 = std::pow(0.00100000005f, (fConst22 / std::max<float>(0.00600000005f, (0.0219999999f * fSlow6))));
		float fSlow12 = (0.0f - (2.0f * fSlow11));
		float fSlow13 = FaustKartalDSP_faustpower2_f(fSlow11);
		float fSlow14 = std::cos((fConst20 * std::min<float>(fConst21, (2.74000001f * fSlow3))));
		float fSlow15 = std::pow(0.00100000005f, (fConst22 / std::max<float>(0.00600000005f, (0.0149999997f * fSlow6))));
		float fSlow16 = (0.0f - (2.0f * fSlow15));
		float fSlow17 = FaustKartalDSP_faustpower2_f(fSlow15);
		float fSlow18 = std::cos((fConst20 * std::min<float>(fConst21, (3.92000008f * fSlow3))));
		float fSlow19 = std::pow(0.00100000005f, (fConst22 / std::max<float>(0.00600000005f, (0.00999999978f * fSlow6))));
		float fSlow20 = (0.0f - (2.0f * fSlow19));
		float fSlow21 = FaustKartalDSP_faustpower2_f(fSlow19);
		float fSlow22 = (0.769999981f * float(fHslider4));
		float fSlow23 = (4.65661287e-10f * fSlow1);
		float fSlow24 = std::max<float>(1.0f, (fConst0 * (iSlow5 ? 0.0350000001f : 0.109999999f)));
		float fSlow25 = (fConst33 * fSlow1);
		for (int i0 = 0; (i0 < count); i0 = (i0 + 1)) {
			fVec0[0] = fSlow2;
			float fTemp0 = (fSlow2 - fVec0[1]);
			float fTemp1 = (fTemp0 * float((fTemp0 > 0.0f)));
			fVec1[0] = fTemp1;
			iRec4[0] = ((1103515245 * iRec4[1]) + 12345);
			iRec5[0] = (((iRec5[1] + (iRec5[1] > 0)) * (fTemp1 <= fVec1[1])) + (fTemp1 > fVec1[1]));
			float fTemp2 = float(iRec5[0]);
			float fTempFTZ0 = ((fSlow1 * ((0.75f * fTemp1) + (3.95812105e-10f * (float(iRec4[0]) * std::max<float>(0.0f, std::min<float>((fConst15 * fTemp2), ((fConst16 * (fConst14 - fTemp2)) + 1.0f))))))) - (fConst11 * ((fConst17 * fRec3[2]) + (fConst18 * fRec3[1]))));
			fRec3[0] = ((std::fabs(fTempFTZ0) > 1.17549435e-38f) ? fTempFTZ0 : 0.0f);
			float fTemp3 = (fConst11 * (((fConst13 * fRec3[0]) + (fConst19 * fRec3[1])) + (fConst13 * fRec3[2])));
			float fTempFTZ1 = (fTemp3 - ((fSlow4 * (fRec2[1] * fSlow8)) + (fSlow9 * fRec2[2])));
			fRec2[0] = ((std::fabs(fTempFTZ1) > 1.17549435e-38f) ? fTempFTZ1 : 0.0f);
			float fTempFTZ2 = (fTemp3 - ((fSlow10 * (fRec6[1] * fSlow12)) + (fSlow13 * fRec6[2])));
			fRec6[0] = ((std::fabs(fTempFTZ2) > 1.17549435e-38f) ? fTempFTZ2 : 0.0f);
			float fTempFTZ3 = (fTemp3 - ((fSlow14 * (fRec7[1] * fSlow16)) + (fSlow17 * fRec7[2])));
			fRec7[0] = ((std::fabs(fTempFTZ3) > 1.17549435e-38f) ? fTempFTZ3 : 0.0f);
			float fTempFTZ4 = (fTemp3 - ((fSlow18 * (fRec8[1] * fSlow20)) + (fSlow21 * fRec8[2])));
			fRec8[0] = ((std::fabs(fTempFTZ4) > 1.17549435e-38f) ? fTempFTZ4 : 0.0f);
			float fTempFTZ5 = ((((fRec2[0] + (0.779999971f * (fRec6[0] - fRec6[2]))) + (0.550000012f * (fRec7[0] - fRec7[2]))) + (0.349999994f * (fRec8[0] - fRec8[2]))) - (fRec2[2] + (fConst6 * ((fConst23 * fRec1[2]) + (fConst24 * fRec1[1])))));
			fRec1[0] = ((std::fabs(fTempFTZ5) > 1.17549435e-38f) ? fTempFTZ5 : 0.0f);
			float fTemp4 = (((fConst8 * fRec1[0]) + (fConst25 * fRec1[1])) + (fConst8 * fRec1[2]));
			fVec2[0] = fTemp4;
			float fTempFTZ6 = (0.0f - (fConst2 * ((fConst3 * fRec0[1]) - (fConst6 * (fTemp4 + fVec2[1])))));
			fRec0[0] = ((std::fabs(fTempFTZ6) > 1.17549435e-38f) ? fTempFTZ6 : 0.0f);
			int iTemp5 = (1103515245 * (iRec11[1] + 12345));
			int iTemp6 = (1103515245 * (iTemp5 + 12345));
			int iTemp7 = (1103515245 * (iTemp6 + 12345));
			iRec11[0] = (1103515245 * (iTemp7 + 12345));
			int iRec12 = iTemp7;
			int iRec13 = iTemp6;
			int iRec14 = iTemp5;
			float fTemp8 = float(iRec11[0]);
			float fTemp9 = std::max<float>(0.0f, std::min<float>((fConst31 * fTemp2), (((fConst30 - fTemp2) / fSlow24) + 1.0f)));
			float fTemp10 = ((fTemp8 * float((std::fabs((4.65661287e-10f * fTemp8)) > 0.899999976f))) * fTemp9);
			fVec3[0] = (fSlow23 * fTemp10);
			float fTempFTZ7 = ((fConst29 * fVec3[1]) + (fConst32 * ((fSlow25 * fTemp10) - (fConst34 * fRec10[1]))));
			fRec10[0] = ((std::fabs(fTempFTZ7) > 1.17549435e-38f) ? fTempFTZ7 : 0.0f);
			float fTempFTZ8 = (fRec10[0] - ((fConst37 * fRec9[1]) + (fConst38 * fRec9[2])));
			fRec9[0] = ((std::fabs(fTempFTZ8) > 1.17549435e-38f) ? fTempFTZ8 : 0.0f);
			float fTemp11 = float(iRec12);
			float fTemp12 = ((fTemp11 * fTemp9) * float((std::fabs((4.65661287e-10f * fTemp11)) > 0.910000026f)));
			fVec4[0] = (fSlow23 * fTemp12);
			float fTempFTZ9 = ((fConst29 * fVec4[1]) + (fConst32 * ((fSlow25 * fTemp12) - (fConst34 * fRec16[1]))));
			fRec16[0] = ((std::fabs(fTempFTZ9) > 1.17549435e-38f) ? fTempFTZ9 : 0.0f);
			float fTempFTZ10 = (fRec16[0] - ((fConst39 * fRec15[1]) + (fConst38 * fRec15[2])));
			fRec15[0] = ((std::fabs(fTempFTZ10) > 1.17549435e-38f) ? fTempFTZ10 : 0.0f);
			float fTemp13 = float(iRec13);
			float fTemp14 = ((fTemp13 * fTemp9) * float((std::fabs((4.65661287e-10f * fTemp13)) > 0.920000017f)));
			fVec5[0] = (fSlow23 * fTemp14);
			float fTempFTZ11 = ((fConst29 * fVec5[1]) + (fConst32 * ((fSlow25 * fTemp14) - (fConst34 * fRec18[1]))));
			fRec18[0] = ((std::fabs(fTempFTZ11) > 1.17549435e-38f) ? fTempFTZ11 : 0.0f);
			float fTempFTZ12 = (fRec18[0] - ((fConst40 * fRec17[1]) + (fConst38 * fRec17[2])));
			fRec17[0] = ((std::fabs(fTempFTZ12) > 1.17549435e-38f) ? fTempFTZ12 : 0.0f);
			float fTemp15 = float(iRec14);
			float fTemp16 = ((fTemp15 * fTemp9) * float((std::fabs((4.65661287e-10f * fTemp15)) > 0.920000017f)));
			fVec6[0] = (fSlow23 * fTemp16);
			float fTempFTZ13 = ((fConst29 * fVec6[1]) + (fConst32 * ((fSlow25 * fTemp16) - (fConst34 * fRec20[1]))));
			fRec20[0] = ((std::fabs(fTempFTZ13) > 1.17549435e-38f) ? fTempFTZ13 : 0.0f);
			float fTempFTZ14 = (fRec20[0] - ((fConst41 * fRec19[1]) + (fConst38 * fRec19[2])));
			fRec19[0] = ((std::fabs(fTempFTZ14) > 1.17549435e-38f) ? fTempFTZ14 : 0.0f);
			output0[i0] = FAUSTFLOAT(std::max<float>(-0.949999988f, std::min<float>(0.949999988f, (fSlow0 * (fRec0[0] + (fSlow22 * ((((fRec9[0] - fRec9[2]) + (fRec15[0] - fRec15[2])) + (fRec17[0] - fRec17[2])) + (fRec19[0] - fRec19[2]))))))));
			fVec0[1] = fVec0[0];
			fVec1[1] = fVec1[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			fRec3[2] = fRec3[1];
			fRec3[1] = fRec3[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec6[2] = fRec6[1];
			fRec6[1] = fRec6[0];
			fRec7[2] = fRec7[1];
			fRec7[1] = fRec7[0];
			fRec8[2] = fRec8[1];
			fRec8[1] = fRec8[0];
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
			fVec2[1] = fVec2[0];
			fRec0[1] = fRec0[0];
			iRec11[1] = iRec11[0];
			fVec3[1] = fVec3[0];
			fRec10[1] = fRec10[0];
			fRec9[2] = fRec9[1];
			fRec9[1] = fRec9[0];
			fVec4[1] = fVec4[0];
			fRec16[1] = fRec16[0];
			fRec15[2] = fRec15[1];
			fRec15[1] = fRec15[0];
			fVec5[1] = fVec5[0];
			fRec18[1] = fRec18[0];
			fRec17[2] = fRec17[1];
			fRec17[1] = fRec17[0];
			fVec6[1] = fVec6[0];
			fRec20[1] = fRec20[0];
			fRec19[2] = fRec19[1];
			fRec19[1] = fRec19[0];
		}
	}

};

#endif
