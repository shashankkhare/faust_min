/* ------------------------------------------------------------
copyright: "Copyright (c) 2026 Shashank Khare, MIT License"
name: "clap"
Code generated with Faust 2.37.3 (https://faust.grame.fr)
Compilation options: -lang cpp -es 1 -single -ftz 1
------------------------------------------------------------ */

#ifndef  __FaustClapDSP_H__
#define  __FaustClapDSP_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <float.h>
#include <math.h>

static float FaustClapDSP_faustpower2_f(float value) {
	return (value * value);
}

#ifndef FAUSTCLASS 
#define FAUSTCLASS FaustClapDSP
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

class FaustClapDSP : public dsp {
	
 private:
	
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst5;
	float fConst9;
	float fConst10;
	float fConst11;
	FAUSTFLOAT fHslider1;
	float fConst12;
	FAUSTFLOAT fHslider2;
	int iRec3[2];
	float fConst13;
	float fConst14;
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fVec1[2];
	int iRec4[2];
	float fConst15;
	float fVec2[2];
	float fConst16;
	float fRec2[3];
	float fConst18;
	float fConst19;
	float fConst23;
	float fConst24;
	float fConst25;
	float fConst26;
	float fRec6[2];
	float fRec5[2];
	float fConst27;
	float fRec1[3];
	float fConst29;
	float fConst30;
	float fVec3[2];
	float fConst31;
	float fConst32;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	float fConst34;
	float fConst35;
	float fRec8[2];
	int IOTA;
	float fVec4[65536];
	float fRec7[3];
	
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
		m->declare("filename", "clap.dsp");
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
		m->declare("filters.lib/version", "0.3");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LGPL with exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.5");
		m->declare("name", "clap");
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
		float fConst1 = std::tan((7853.98145f / fConst0));
		float fConst2 = (1.0f / fConst1);
		float fConst3 = (fConst0 * std::sin((15707.9629f / fConst0)));
		float fConst4 = (7102.19141f / fConst3);
		fConst5 = (1.0f / (((fConst2 + fConst4) / fConst1) + 1.0f));
		float fConst6 = std::tan((565.486694f / fConst0));
		float fConst7 = (1.0f / fConst6);
		float fConst8 = (fConst7 + 1.0f);
		fConst9 = (1.0f / (fConst6 * fConst8));
		fConst10 = (2.0f * (1.0f - (1.0f / FaustClapDSP_faustpower2_f(fConst1))));
		fConst11 = (1.0f / fConst0);
		fConst12 = (12.566371f / fConst0);
		fConst13 = std::max<float>(1.0f, (9.99999975e-05f * fConst0));
		fConst14 = (1.0f / fConst13);
		fConst15 = (1.0f / std::max<float>(1.0f, (0.00949999969f * fConst0)));
		fConst16 = (6.28318548f / fConst0);
		float fConst17 = (1.0f / std::tan((17278.7598f / fConst0)));
		fConst18 = (1.0f / (fConst17 + 1.0f));
		fConst19 = (1.0f - fConst17);
		float fConst20 = std::tan((1256.63708f / fConst0));
		float fConst21 = (1.0f / fConst20);
		float fConst22 = (fConst21 + 1.0f);
		fConst23 = (0.0f - (1.0f / (fConst20 * fConst22)));
		fConst24 = (1.0f / fConst22);
		fConst25 = (4.65661287e-10f / fConst20);
		fConst26 = (1.0f - fConst21);
		fConst27 = (((fConst2 - fConst4) / fConst1) + 1.0f);
		float fConst28 = (2827.43335f / fConst3);
		fConst29 = (((fConst2 + fConst28) / fConst1) + 1.0f);
		fConst30 = (((fConst2 - fConst28) / fConst1) + 1.0f);
		fConst31 = (0.0f - fConst9);
		fConst32 = ((1.0f - fConst7) / fConst8);
		float fConst33 = (1.0f / std::tan((16336.2822f / fConst0)));
		fConst34 = (1.0f / (fConst33 + 1.0f));
		fConst35 = (1.0f - fConst33);
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.80000000000000004f);
		fHslider1 = FAUSTFLOAT(780.0f);
		fHslider2 = FAUSTFLOAT(1.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(0.22f);
		fHslider4 = FAUSTFLOAT(0.22f);
		fHslider5 = FAUSTFLOAT(0.22f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; (l0 < 2); l0 = (l0 + 1)) {
			iRec3[l0] = 0;
		}
		for (int l1 = 0; (l1 < 2); l1 = (l1 + 1)) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; (l2 < 2); l2 = (l2 + 1)) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; (l3 < 2); l3 = (l3 + 1)) {
			iRec4[l3] = 0;
		}
		for (int l4 = 0; (l4 < 2); l4 = (l4 + 1)) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; (l5 < 3); l5 = (l5 + 1)) {
			fRec2[l5] = 0.0f;
		}
		for (int l6 = 0; (l6 < 2); l6 = (l6 + 1)) {
			fRec6[l6] = 0.0f;
		}
		for (int l7 = 0; (l7 < 2); l7 = (l7 + 1)) {
			fRec5[l7] = 0.0f;
		}
		for (int l8 = 0; (l8 < 3); l8 = (l8 + 1)) {
			fRec1[l8] = 0.0f;
		}
		for (int l9 = 0; (l9 < 2); l9 = (l9 + 1)) {
			fVec3[l9] = 0.0f;
		}
		for (int l10 = 0; (l10 < 2); l10 = (l10 + 1)) {
			fRec0[l10] = 0.0f;
		}
		for (int l11 = 0; (l11 < 2); l11 = (l11 + 1)) {
			fRec8[l11] = 0.0f;
		}
		IOTA = 0;
		for (int l12 = 0; (l12 < 65536); l12 = (l12 + 1)) {
			fVec4[l12] = 0.0f;
		}
		for (int l13 = 0; (l13 < 3); l13 = (l13 + 1)) {
			fRec7[l13] = 0.0f;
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
	
	virtual FaustClapDSP* clone() {
		return new FaustClapDSP();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("clap");
		ui_interface->addHorizontalSlider("echo_feedback", &fHslider5, FAUSTFLOAT(0.219999999f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.850000024f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("echo_mix", &fHslider3, FAUSTFLOAT(0.219999999f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("echo_time", &fHslider4, FAUSTFLOAT(0.219999999f), FAUSTFLOAT(0.0500000007f), FAUSTFLOAT(0.800000012f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(780.0f), FAUSTFLOAT(450.0f), FAUSTFLOAT(1600.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(0.800000012f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->addHorizontalSlider("velocity", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00999999978f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = (95.0f * float(fHslider0));
		float fSlow1 = std::max<float>(450.0f, std::min<float>(1600.0f, float(fHslider1)));
		float fSlow2 = std::exp((fConst11 * (0.0f - (3.14159274f * ((0.280000001f * (fSlow1 + -450.0f)) + 190.0f)))));
		float fSlow3 = (0.949999988f * ((1.0f - fSlow2) * std::sqrt(std::max<float>(9.99999997e-07f, ((fSlow2 * (fSlow2 - (2.0f * std::cos((fConst12 * fSlow1))))) + 1.0f)))));
		float fSlow4 = float(fHslider2);
		float fSlow5 = (4.65661287e-10f * fSlow4);
		float fSlow6 = float(fButton0);
		float fSlow7 = ((0.0f - (2.0f * fSlow2)) * std::cos((fConst16 * fSlow1)));
		float fSlow8 = FaustClapDSP_faustpower2_f(fSlow2);
		float fSlow9 = (fConst25 * fSlow4);
		float fSlow10 = float(fHslider3);
		float fSlow11 = std::max<float>(1.0f, std::min<float>(40000.0f, (fConst0 * float(fHslider4))));
		float fSlow12 = std::floor(fSlow11);
		float fSlow13 = (fSlow12 + (1.0f - fSlow11));
		float fSlow14 = float(fHslider5);
		int iSlow15 = int(fSlow11);
		int iSlow16 = std::min<int>(48001, std::max<int>(0, iSlow15));
		float fSlow17 = (fSlow11 - fSlow12);
		int iSlow18 = std::min<int>(48001, std::max<int>(0, (iSlow15 + 1)));
		for (int i0 = 0; (i0 < count); i0 = (i0 + 1)) {
			iRec3[0] = ((1103515245 * iRec3[1]) + 12345);
			fVec0[0] = fSlow6;
			float fTemp0 = (fSlow6 - fVec0[1]);
			float fTemp1 = (fTemp0 * float((fTemp0 > 0.0f)));
			fVec1[0] = fTemp1;
			iRec4[0] = (((iRec4[1] + (iRec4[1] > 0)) * (fTemp1 <= fVec1[1])) + (fTemp1 > fVec1[1]));
			float fTemp2 = float(iRec4[0]);
			float fTemp3 = (float(iRec3[0]) * std::max<float>(0.0f, std::min<float>((fConst14 * fTemp2), ((fConst15 * (fConst13 - fTemp2)) + 1.0f))));
			float fTemp4 = (fSlow5 * fTemp3);
			fVec2[0] = fTemp4;
			float fTempFTZ0 = (fTemp4 - ((fSlow7 * fRec2[1]) + (fSlow8 * fRec2[2])));
			fRec2[0] = ((std::fabs(fTempFTZ0) > 1.17549435e-38f) ? fTempFTZ0 : 0.0f);
			float fTempFTZ1 = ((fConst23 * fVec2[1]) + (fConst24 * ((fSlow9 * fTemp3) - (fConst26 * fRec6[1]))));
			fRec6[0] = ((std::fabs(fTempFTZ1) > 1.17549435e-38f) ? fTempFTZ1 : 0.0f);
			float fTempFTZ2 = (0.0f - (fConst18 * ((fConst19 * fRec5[1]) - (fRec6[0] + fRec6[1]))));
			fRec5[0] = ((std::fabs(fTempFTZ2) > 1.17549435e-38f) ? fTempFTZ2 : 0.0f);
			float fTemp5 = (fConst10 * fRec1[1]);
			float fTempFTZ3 = (((fSlow3 * fRec2[0]) + (0.180000007f * fRec5[0])) - (fConst5 * ((fConst27 * fRec1[2]) + fTemp5)));
			fRec1[0] = ((std::fabs(fTempFTZ3) > 1.17549435e-38f) ? fTempFTZ3 : 0.0f);
			float fTemp6 = ((fTemp5 + (fConst29 * fRec1[0])) + (fConst30 * fRec1[2]));
			fVec3[0] = fTemp6;
			float fTempFTZ4 = ((fConst5 * ((fConst9 * fTemp6) + (fConst31 * fVec3[1]))) - (fConst32 * fRec0[1]));
			fRec0[0] = ((std::fabs(fTempFTZ4) > 1.17549435e-38f) ? fTempFTZ4 : 0.0f);
			float fTempFTZ5 = (0.0f - (fConst34 * ((fConst35 * fRec8[1]) - (fRec7[1] + fRec7[2]))));
			fRec8[0] = ((std::fabs(fTempFTZ5) > 1.17549435e-38f) ? fTempFTZ5 : 0.0f);
			float fTemp7 = (fRec0[0] + (fSlow14 * fRec8[0]));
			fVec4[(IOTA & 65535)] = fTemp7;
			float fTempFTZ6 = ((fSlow13 * fVec4[((IOTA - iSlow16) & 65535)]) + (fSlow17 * fVec4[((IOTA - iSlow18) & 65535)]));
			fRec7[0] = ((std::fabs(fTempFTZ6) > 1.17549435e-38f) ? fTempFTZ6 : 0.0f);
			output0[i0] = FAUSTFLOAT(std::max<float>(-0.949999988f, std::min<float>(0.949999988f, (fSlow0 * (fRec0[0] + (fSlow10 * fRec7[0]))))));
			iRec3[1] = iRec3[0];
			fVec0[1] = fVec0[0];
			fVec1[1] = fVec1[0];
			iRec4[1] = iRec4[0];
			fVec2[1] = fVec2[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec6[1] = fRec6[0];
			fRec5[1] = fRec5[0];
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
			fVec3[1] = fVec3[0];
			fRec0[1] = fRec0[0];
			fRec8[1] = fRec8[0];
			IOTA = (IOTA + 1);
			fRec7[2] = fRec7[1];
			fRec7[1] = fRec7[0];
		}
	}

};

#endif
