/// A set of functions to help the visualization of an event
#include "ConstantsTPC.hh"
#include "DataReader.hh"
#include "GlobalFunctions.hh"

#include <TCanvas.h>
#include <TGraph.h>
#include <TH2D.h>
#include <TROOT.h>
#include <TPad.h>
#include <TString.h>

using namespace std;

// Function to show the waveforms of a given event

void ShowWaveform(const string& inputFile, int theEvent = 10, int padx_left = 0, int pady_bottom = 0, const int nx = 1, const int ny = 1)
{
    //Check the number of pads
    if ( nx+padx_left > NPAD_X || ny+pady_bottom > NPAD_Y ) {
        cerr << FAIL << "Too many pads! (press a key...)" << ENDC << endl;
        cin.get();
        return;
    }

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
    C = new TCanvas("C", "canvas", 1400, 800);
    C->SetFillStyle(4000);
 
    // External Margins
    Float_t lMargin = 0.05;
    Float_t rMargin = 0.01;
    Float_t bMargin = 0.05;
    Float_t tMargin = 0.01;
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
            gr->SetTitle("");
            gr->SetMarkerStyle(20);
            gr->SetMarkerSize(0.5);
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
            gr->Draw("APL");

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

// FUnction to show the outline of an event in the chamber (xy, xz and yz views of max amplitude)
void ShowPlots(const string& inputFile, int theEvent = 0)
{

    //Get the amplitudes and time max for the desired event
    DataReader reader(inputFile, "analyzed");
    if(!reader.getEvent(theEvent)) {
        cerr << FAIL << "Event not found! (press a key...)" << ENDC << endl;
        cin.get();
        return;
    } 
    auto& maxA = reader.getAmplitudeMax();
    auto& maxT = reader.getTimeMax();

    //Generate the histograms
    TH2D* hA = new TH2D("hA_XY", "Max_Amplitude_XY", NPAD_X, 0, NPAD_X, NPAD_Y, 0, NPAD_Y);
    TH2D* hT = new TH2D("hT_XY", "Max_Time_XY", NPAD_X, 0, NPAD_X, NPAD_Y, 0, NPAD_Y);
    TH2D* hA2 = new TH2D("hA_XZ", "Max_Amplitude_XZ", NPAD_X, 0, NPAD_X, SAMPLES, 0, SAMPLES);
    TH2D* hA3 = new TH2D("hA_YZ", "Max_Amplitude_YZ", SAMPLES, 0, SAMPLES, NPAD_Y, 0, NPAD_Y); 
    hA->SetTitle("Max Amplitude - XY view");
    hT->SetTitle("Max Time - XY view");
    hA2->SetTitle("Max Amplitude - XZ view");
    hA3->SetTitle("Max Amplitude - YZ view");
    hA->SetDirectory(gROOT);
    hT->SetDirectory(gROOT);
    hA2->SetDirectory(gROOT);
    hA3->SetDirectory(gROOT);

    for (int x = 0; x < NPAD_X; x++){
        for (int y = 0; y < NPAD_Y; y++){
            int k = padNum(x, y);
            hA->SetBinContent(x+1, y+1, maxA[k]);
            hT->SetBinContent(x+1, y+1, maxT[k]);
            hA2->SetBinContent(x+1, maxT[k]+1, maxA[k]);
            hA3->SetBinContent(maxT[k]+1, y+1, maxA[k]);
        }  
    }

    //Setting up the canvas
    gStyle->SetOptStat(0);
    auto C2 = (TCanvas*) gROOT->FindObject("C2");
    if (C2) delete C2;
    C2 = new TCanvas("C2", "canvas", 1200, 700);
    C2->SetFillStyle(4000);
    C2->Divide(2, 2);

    //Draw the histograms
    C2->cd(1);
    hA->GetYaxis()->SetLabelFont(43);
    hA->GetYaxis()->SetLabelSize(16);
    hA->GetYaxis()->SetLabelOffset(0.02);
    hA->GetXaxis()->SetLabelFont(43);
    hA->GetXaxis()->SetLabelSize(16);
    hA->GetXaxis()->SetLabelOffset(0.02);
    hA->Draw("COLZ");

    C2->cd(2);
    hT->GetYaxis()->SetLabelFont(43);
    hT->GetYaxis()->SetLabelSize(16);
    hT->GetYaxis()->SetLabelOffset(0.02);
    hT->GetXaxis()->SetLabelFont(43);
    hT->GetXaxis()->SetLabelSize(16);
    hT->GetXaxis()->SetLabelOffset(0.02);
    hT->Draw("COLZ");

    C2->cd(3);
    hA2->GetYaxis()->SetLabelFont(43);
    hA2->GetYaxis()->SetLabelSize(16);
    hA2->GetYaxis()->SetLabelOffset(0.02);
    hA2->GetXaxis()->SetLabelFont(43);
    hA2->GetXaxis()->SetLabelSize(16);
    hA2->GetXaxis()->SetLabelOffset(0.02);
    hA2->Draw("COLZ");

    C2->cd(4);
    hA3->GetYaxis()->SetLabelFont(43);
    hA3->GetYaxis()->SetLabelSize(16);
    hA3->GetYaxis()->SetLabelOffset(0.02);
    hA3->GetXaxis()->SetLabelFont(43);
    hA3->GetXaxis()->SetLabelSize(16);
    hA3->GetXaxis()->SetLabelOffset(0.02);
    hA3->Draw("COLZ");

    
    C2->Update();
    C2->Draw();

}

void ShowHits2(vector<Hit>& hits)
{

    //Generate the histograms
    TH2D* hA = new TH2D("hA_XY", "Max_Amplitude_XY", NPAD_X, 0, NPAD_X, NPAD_Y, 0, NPAD_Y);
    TH2D* hT = new TH2D("hT_XY", "Max_Time_XY", NPAD_X, 0, NPAD_X, NPAD_Y, 0, NPAD_Y);
    TH2D* hA2 = new TH2D("hA_XZ", "Max_Amplitude_XZ", NPAD_X, 0, NPAD_X, SAMPLES, 0, SAMPLES);
    TH2D* hA3 = new TH2D("hA_YZ", "Max_Amplitude_YZ", SAMPLES, 0, SAMPLES, NPAD_Y, 0, NPAD_Y); 
    hA->SetTitle("Max Amplitude - XY view");
    hT->SetTitle("Max Time - XY view");
    hA2->SetTitle("Max Amplitude - XZ view");
    hA3->SetTitle("Max Amplitude - YZ view");
    hA->SetDirectory(gROOT);
    hT->SetDirectory(gROOT);
    hA2->SetDirectory(gROOT);
    hA3->SetDirectory(gROOT);

    //Loop over all hits
    for(auto hit : hits){
        int x = (int)hit.x;
        int y = (int)hit.y;
        hA->SetBinContent(x, y, hit.charge);
        hT->SetBinContent(x, y, hit.time);
        hA2->SetBinContent(x, (int)hit.time, hit.charge);
        hA3->SetBinContent((int)hit.time, y, hit.charge);

    }
    

    //Setting up the canvas
    gStyle->SetOptStat(0);
    auto C2 = (TCanvas*) gROOT->FindObject("C2");
    if (C2) delete C2;
    C2 = new TCanvas("C2", "canvas", 1200, 700);
    C2->SetFillStyle(4000);
    C2->Divide(2, 2);

    //Draw the histograms
    C2->cd(1);
    hA->GetYaxis()->SetLabelFont(43);
    hA->GetYaxis()->SetLabelSize(16);
    hA->GetYaxis()->SetLabelOffset(0.02);
    hA->GetXaxis()->SetLabelFont(43);
    hA->GetXaxis()->SetLabelSize(16);
    hA->GetXaxis()->SetLabelOffset(0.02);
    hA->Draw("COLZ");

    C2->cd(2);
    hT->GetYaxis()->SetLabelFont(43);
    hT->GetYaxis()->SetLabelSize(16);
    hT->GetYaxis()->SetLabelOffset(0.02);
    hT->GetXaxis()->SetLabelFont(43);
    hT->GetXaxis()->SetLabelSize(16);
    hT->GetXaxis()->SetLabelOffset(0.02);
    hT->Draw("COLZ");

    C2->cd(3);
    hA2->GetYaxis()->SetLabelFont(43);
    hA2->GetYaxis()->SetLabelSize(16);
    hA2->GetYaxis()->SetLabelOffset(0.02);
    hA2->GetXaxis()->SetLabelFont(43);
    hA2->GetXaxis()->SetLabelSize(16);
    hA2->GetXaxis()->SetLabelOffset(0.02);
    hA2->Draw("COLZ");

    C2->cd(4);
    hA3->GetYaxis()->SetLabelFont(43);
    hA3->GetYaxis()->SetLabelSize(16);
    hA3->GetYaxis()->SetLabelOffset(0.02);
    hA3->GetXaxis()->SetLabelFont(43);
    hA3->GetXaxis()->SetLabelSize(16);
    hA3->GetXaxis()->SetLabelOffset(0.02);
    hA3->Draw("COLZ");

    
    C2->Update();
    C2->Draw();

}