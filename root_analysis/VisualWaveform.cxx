/// A set of functions to help the visualization of an event
#include "DataReader.hh"

#include <TCanvas.h>
#include <TGraph.h>
#include <TROOT.h>
#include <TPad.h>
#include <TString.h>

using namespace std;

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

void ShowWaveform(const string& inputFile, int theEvent = 10, int padx_left = 0, int pady_bottom = 0, const int nx = 1, const int ny = 1)
{
    //Get the waveforms for the desired event
    DataReader reader(inputFile, "events");
    if(!reader.getEvent(theEvent)) {
        cerr << FAIL << "Event not found! (press a key...)" << ENDC << endl;
        cin.get();
        return;
    } 
    auto& wf = reader.getWaveforms();
    

    
    //Setting up the canvas
    gStyle->SetOptStat(0);
    auto C = (TCanvas*) gROOT->FindObject("C");
    if (C) delete C;
    C = new TCanvas("C", "canvas", 1524, 800);
    C->SetFillStyle(4000);
 
    // External Margins
    Float_t lMargin = 0.10;
    Float_t rMargin = 0.05;
    Float_t bMargin = 0.10;
    Float_t tMargin = 0.05;
    Float_t vSpacing = 0.0;
    Float_t hSpacing = 0.0;

    CanvasPartition(C, nx, ny, lMargin, rMargin, bMargin, tMargin, vSpacing, hSpacing);
    TPad* pad[nx][ny];
    
    //Loop over all pads
    for (int i = 0; i < nx; i++) {
        for (int j = 0; j < ny; j++) {
            C->cd(0);
 
            // Get the pads created by CanvasPartition
            pad[i][j] = (TPad*) C->FindObject(TString::Format("pad_%d_%d", i, j).Data());
            pad[i][j]->Draw();
            pad[i][j]->SetFillStyle(4000);
            pad[i][j]->SetFrameFillStyle(4000);
            pad[i][j]->cd();

            //Generate the TGraph with the waveform for each pad
            int k = padNum(padx_left + i, pady_bottom + j);
            double x_vals[SAMPLES];
            double y_vals[SAMPLES];
            for (int s = 0; s < SAMPLES; s++){
                x_vals[s]=s;
                y_vals[s]=wf[k][s];
            }

            TGraph* gr = new TGraph(SAMPLES, x_vals, y_vals);
            
            //Some graphical settings
            Float_t xFactor = pad[0][0]->GetAbsWNDC() / pad[i][j]->GetAbsWNDC();
            Float_t yFactor = pad[0][0]->GetAbsHNDC() / pad[i][j]->GetAbsHNDC();

            // Format for y axis
            gr->GetYaxis()->SetLabelFont(43);
            gr->GetYaxis()->SetLabelSize(16);
            gr->GetYaxis()->SetLabelOffset(0.02);
            gr->GetYaxis()->SetTitleFont(43);
            gr->GetYaxis()->SetTitleSize(16);
            gr->GetYaxis()->SetTitleOffset(2);
            gr->GetYaxis()->CenterTitle();
            gr->GetYaxis()->SetNdivisions(505);
            gr->GetYaxis()->SetTickLength(xFactor * 0.04 / yFactor);
 
            // Format for x axis
            gr->GetXaxis()->SetLabelFont(43);
            gr->GetXaxis()->SetLabelSize(16);
            gr->GetXaxis()->SetLabelOffset(0.02);
            gr->GetXaxis()->SetTitleFont(43);
            gr->GetXaxis()->SetTitleSize(16);
            gr->GetXaxis()->SetTitleOffset(1);
            gr->GetXaxis()->CenterTitle();
            gr->GetXaxis()->SetNdivisions(505);
            gr->GetXaxis()->SetTickLength(yFactor * 0.06 / xFactor);

            //Draw the waveform
            gr->Draw();

            TText text;
            text.SetTextAlign(31);
            text.SetTextFont(43);
            text.SetTextSize(10);
            auto text_str = TString::Format("pad_%d_%d", i+padx_left, j+pady_bottom);
            text.DrawTextNDC(XtoPad(0.9), YtoPad(0.8), text_str.Data());
        }    
    }
    C->cd();
    C->Update();
    C->Draw();
}

void ShowPlots(const string& inputFile, int theEvent = 0)
{
    //Get the waveforms for the desired event
    DataReader reader(inputFile, "events");
    if(!reader.getEvent(theEvent)) {
        cerr << FAIL << "Event not found! (press a key...)" << ENDC << endl;
        cin.get();
        return;
    } 
    auto& wf = reader.getAmplitudeMax();
}

