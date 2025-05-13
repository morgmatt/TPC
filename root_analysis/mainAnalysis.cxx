#include "ConstantsTPC.hh"
#include "GlobalFunctions.hh"
#include "DataReader.hh"
#include "WaveAnalyzer.hh"
#include "HitFinder.hh"
#include "TrackFinder.hh"
void ShowHits(vector<Hit>& hits)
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

int AnalyzeFile(const string& filename, const string& treename = "events")
{
    DataReader reader(filename, treename);
    WaveAnalyzer analyzer("analyzed.root");
    int theEvent = 0;
    while (reader.nextEvent()) {
        reader.getEvent(theEvent);
        auto& wf = reader.getWaveforms();
        analyzer.AnalyzeEvent(theEvent, wf, false);
        //if(theEvent == 9) break;
        ++theEvent;
        if(theEvent % 1000 == 0) cout << "Analyzed event " << theEvent << endl;
    }
    cout << "End of file reached: analyzed " << theEvent << " events" << endl;
    analyzer.WriteOutput();
    return 0;
}

int DriftVelocity(const string& filename, const string& treename = "analyzed")
{
    DataReader reader(filename, treename);
    
    TH1D* ht = new TH1D("ht", "Drift Time", 100, 0, SAMPLES);
    int theEvent = 0;
    while(reader.nextEvent()){
        auto& maxT = reader.getTimeMax();
        for(int k = 0; k < PADS; k++){
            if(reader.getPadStatus()[k] != 0){
                ht->Fill(maxT[k]);
            }
        }
        
        theEvent++;
        
    }
    ht->SetDirectory(gROOT);
    ht->SetTitle("Drift Time;Time [sample];Counts");

    
    TCanvas* C = new TCanvas("C", "Drift_time", 800, 600);
    C->SetFillStyle(4000);

    ht->Draw("HIST");


    return 0;
}


int FindTracks(const string& filename, int theEvent, const string& treename = "analyzed")
{
    DataReader reader(filename, treename);
    //int theEvent = 0;
    //while(reader.nextEvent()){
        reader.getEvent(theEvent);
        //theEvent++;
        cout << "Event " << theEvent << endl;

        cout << "====================" << endl;
        cout << "Conversion of tree entry into pulses" << endl;
        vector<Pulse> pulses = reader.EventPulseConversion();
        cout << "Found " << pulses.size() << " pulses" << endl;
        //if(pulses.size() == 0) continue;

        cout << "====================" << endl;
        cout << "Finding hits along x axis" << endl;
        HitFinder hitFinder(1, 1, 15);
        vector<Hit> hits = hitFinder.FindHitsAlongX(pulses);
        ShowHits(hits);
        cout << "Found " << hits.size() << " hits" << endl;
        //if(hits.size() == 0) continue;

        cout << "====================" << endl;
        cout << "Finding tracks" << endl;
        TrackFinder trackFinder(4, 2.5, 2.5, 5, 1);
        vector<Track> tracks = trackFinder.SimpleLinearTrack(hits);

        for(auto& track : tracks){
            cout << "Track: " << endl;
            cout << "Intercept: " << track.intercept << endl;
            cout << "Slope: " << track.slope << endl;
            cout << "Chi2: " << track.chi2 << endl;
            cout << "Hits: " << track.hits.size() << endl;
            for(auto& hit : track.hits){
                cout << "\tHit: (" << hit.x << ", " << hit.y << ", " << hit.z << ")" << endl;
            }
        }
        cout << "END of event " << theEvent << endl;
        cout << "====================" << endl;
        //if(theEvent == 1) break;
    //}
    
    

    return 0;
}