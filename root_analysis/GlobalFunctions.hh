#ifndef GLOBALFUNCTIONS_HH
#define GLOBALFUNCTIONS_HH
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <TCanvas.h>
#include <TPad.h>

#define	   HEADER 	"\033[95m"
#define    OKBLUE 	"\033[94m"
#define    OKBLUE2 	"\033[1;34m"
#define    OKCYAN 	"\033[96m"
#define    OKGREEN 	"\033[92m"
#define    OKGREEN2 	"\033[1;32m"
#define    WARNING 	"\033[93m"
#define    FAIL 		"\033[91m"
#define    FAIL2 		"\033[1;31m"
#define    ENDC 		"\033[0m"
#define    BOLD 		"\033[1m"
#define    DARK 		"\033[1;30m"
#define    UNDERLINE "\033[4m"

// ------------------------------------------------------------------------------------ //
//CONSTANTS OF THE CHAMBER
constexpr int NPAD_X = 36;
constexpr int NPAD_Y = 32;
constexpr int SAMPLES = 510;
constexpr int PADS = NPAD_X * NPAD_Y;
constexpr double PAD_WIDTH = 1.0; //cm
constexpr double PAD_HEIGHT = 1.0; //cm

//STRUCTURES FOR THE DATA ANALYSIS
struct Pulse
{
    int xpad;
    int ypad;
    double time;
    double amplitude;
    double integral;
    int flag;
};
struct Hit
{
    double x;
    double y;
    double z;
    double time;
    double charge;
    //vector<Pulse> pulses;
};

struct Track
{
    vector<Hit> hits;
    double intercept;
    double slope;
    double chi2;

}


// ------------------------------------------------------------------------------------ //
//USEFUL FUNCTIONS FOR PAD NUMBERS AND ARRAY CONVERSION
int padNum(int i, int j)
{
    return(j * NPAD_X + i);
}

int XFrompad(int padnum)
{
    return(padnum % NPAD_X);
}

int YFrompad(int padnum)
{
    return(padnum / NPAD_X);
}

// ------------------------------------------------------------------------------------ //
//FUNCTIONS FOR ROOT VISUALIZATION
void CanvasPartition(TCanvas *C, const Int_t Nx, const Int_t Ny, Float_t lMargin, Float_t rMargin, Float_t bMargin,
    Float_t tMargin, Float_t vSpacing, Float_t hSpacing)
{
    if (!C) return;

    // Setup Pad layout:
    Float_t vStep = (1. - bMargin - tMargin - (Ny - 1) * vSpacing) / Ny;
    Float_t hStep = (1. - lMargin - rMargin - (Nx - 1) * hSpacing) / Nx;

    Float_t vposd, vposu, vmard, vmaru, vfactor;
    Float_t hposl, hposr, hmarl, hmarr, hfactor;

    for (Int_t i = 0; i < Nx; i++) {

        if (i == 0) {
            hposl = 0.0;
            hposr = lMargin + hStep;
            hfactor = hposr - hposl;
            hmarl = lMargin / hfactor;
            hmarr = 0.0;
        } else if (i == Nx - 1) {
            hposl = hposr + hSpacing;
            hposr = hposl + hStep + rMargin;
            hfactor = hposr - hposl;
            hmarl = 0.0;
            hmarr = rMargin / (hposr - hposl);
        } else {
            hposl = hposr + hSpacing;
            hposr = hposl + hStep;
            hfactor = hposr - hposl;
            hmarl = 0.0;
            hmarr = 0.0;
        }

        for (Int_t j = 0; j < Ny; j++) {

            if (j == 0) {
                vposd = 0.0;
                vposu = bMargin + vStep;
                vfactor = vposu - vposd;
                vmard = bMargin / vfactor;
                vmaru = 0.0;
            } else if (j == Ny - 1) {
                vposd = vposu + vSpacing;
                vposu = vposd + vStep + tMargin;
                vfactor = vposu - vposd;
                vmard = 0.0;
                vmaru = tMargin / (vposu - vposd);
            } else {
                vposd = vposu + vSpacing;
                vposu = vposd + vStep;
                vfactor = vposu - vposd;
                vmard = 0.0;
                vmaru = 0.0;
            }

            C->cd(0);

            auto name = TString::Format("pad_%d_%d", i, j);
            auto pad = (TPad *)C->FindObject(name.Data());
            if (pad) delete pad;
                    
            pad = new TPad(name.Data(), "", hposl, vposd, hposr, vposu);
            pad->SetLeftMargin(hmarl);
            pad->SetRightMargin(hmarr);
            pad->SetBottomMargin(vmard);
            pad->SetTopMargin(vmaru);

            pad->SetFrameBorderMode(0);
            pad->SetBorderMode(0);
            pad->SetBorderSize(0);

            pad->Draw();
        }
    }
}

double XtoPad(double x)
{
   double xl, yl, xu, yu;
   gPad->GetPadPar(xl, yl, xu, yu);
   double pw = xu - xl;
   double lm = gPad->GetLeftMargin();
   double rm = gPad->GetRightMargin();
   double fw = pw - pw * lm - pw * rm;
   return (x * fw + pw * lm) / pw;
}
 
double YtoPad(double y)
{
   double xl, yl, xu, yu;
   gPad->GetPadPar(xl, yl, xu, yu);
   double ph = yu - yl;
   double tm = gPad->GetTopMargin();
   double bm = gPad->GetBottomMargin();
   double fh = ph - ph * bm - ph * tm;
   return (y * fh + bm * ph) / ph;
}

// ------------------------------------------------------------------------------------ //
//FUNCTIONS FOR ROOT FITTING
//Bigaussian plus linear background
Double_t BiGaus(Double_t* x, Double_t* par)
{
    Double_t xx = x[0];
    Double_t A = par[0];
    Double_t mu = par[1];
    Double_t sigma_rise = par[2];
    Double_t sigma_fall = par[3];
    Double_t sigma = xx < mu ? sigma_rise : sigma_fall;

    Double_t signal = A * exp(-(xx - mu)*(xx - mu)/(2 * sigma * sigma));;
    Double_t offset = par[4];
    Double_t slope = par[5];
    Double_t background = offset + slope * xx;
    return signal + background;
}

// ------------------------------------------------------------------------------------ //
//Fill vector for peak fitting of a waveform
void FillFitVector(bool sat, vector<double>& amp, vector<double>& time, vector<double>& fit_amp, vector<double>& fit_time)
{
    //find the maximum amplitude and time
    auto max = max_element(amp.begin(), amp.end());
    double max_value = *max;
    auto max_index = distance(amp.begin(), max);
    double max_time = time[max_index];

    if(sat){
        //find the saturated region
        int start = max_index;
        int end = max_index;
        while(start - 1 >= 0 && abs(amp[start] - max_value) <= 1){
            start--;
        }
        while(end + 1 < amp.size() && abs(amp[end] - max_value) <= 1){
            end++;
        }
        //fill the fit vectors
        for(int i = start - 10; i < start; ++i){
            if(i<0 || i>= amp.size()) continue;
            fit_amp.push_back(amp[i]);
            fit_time.push_back(time[i]);
        }
        for(int i = end + 1; i <= end + 10; ++i){
            if(i<0 || i>= amp.size()) continue;
            fit_amp.push_back(amp[i]);
            fit_time.push_back(time[i]);
        }

    } 
    else{
        //fill the fit vectors
        for(int i = max_index - 10; i < max_index + 10; i++){
            if(i<0 || i>=amp.size()) continue;
            fit_amp.push_back(amp[i]);
            fit_time.push_back(time[i]);
        }
    }


}

#endif