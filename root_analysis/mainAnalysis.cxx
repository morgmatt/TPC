#include "ConstantsTPC.hh"
#include "GlobalFunctions.hh"
#include "DataReader.hh"
#include "WaveAnalyzer.hh"

#include "DBSCAN.hh"
#include "RANSAC.hh"

void ShowClusters(vector<Pulse>& pulsesXY, vector<Pulse>& pulsesYZ)
{

    //Generate the histograms
    TH2D* hA = new TH2D("hA_XY", "Max_Amplitude_XY", NPAD_X, 0, NPAD_X, NPAD_Y, 0, NPAD_Y);
    TH2D* hA2 = new TH2D("hA_XY", "Max_Amplitude_XY", NPAD_X, 0, NPAD_X, NPAD_Y, 0, NPAD_Y);
    TH2D* hA3 = new TH2D("hA_YZ", "Max_Amplitude_YZ", SAMPLES, 0, SAMPLES, NPAD_Y, 0, NPAD_Y);
    TH2D* hA4 = new TH2D("hA_YZ", "Max_Amplitude_YZ", SAMPLES, 0, SAMPLES, NPAD_Y, 0, NPAD_Y); 
    hA->SetTitle("ClusterID - XY scan - XY view");
    hA2->SetTitle("ClusterID - YZ scan - XY view");
    hA3->SetTitle("ClusterID - XY scan - YZ view");
    hA4->SetTitle("ClusterID - YZ scan - YZ view");
    hA->SetDirectory(gROOT);
    hA4->SetDirectory(gROOT);
    hA2->SetDirectory(gROOT);
    hA3->SetDirectory(gROOT);

    //Loop over all hits
    
    for(size_t i = 0; i < pulsesXY.size(); i++){
        auto pulse = pulsesXY[i];
        auto pulse2 = pulsesYZ[i];
        int x = pulse.xpad;
        int y = pulse.ypad;
        hA2->SetBinContent(x, y, pulse2.clusterID);
        hA4->SetBinContent((int)pulse.time, y,  pulse2.clusterID);
        
        hA->SetBinContent(x, y, pulse.clusterID);
        hA3->SetBinContent((int)pulse.time, y, pulse.clusterID);
    }
    /*
    for(auto pulse : pulsesXY){
        int x = pulse.xpad;
        int y = pulse.ypad;
        hA->SetBinContent(x, y, pulse.clusterID);
        hA3->SetBinContent((int)pulse.time, y, pulse.clusterID);
        
    }
    for(auto pulse : pulsesYZ){
        int x = pulse.xpad;
        int y = pulse.ypad;
        hA->AddBinContent(x, y, pulse.clusterID);
        hA3->AddBinContent((int)pulse.time, y, pulse.clusterID);
        
        hA2->SetBinContent(x, y, pulse.clusterID*10);
        hA4->SetBinContent((int)pulse.time, y, pulse.clusterID*10);
    }
    */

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

    C2->cd(4);
    hA4->GetYaxis()->SetLabelFont(43);
    hA4->GetYaxis()->SetLabelSize(16);
    hA4->GetYaxis()->SetLabelOffset(0.02);
    hA4->GetXaxis()->SetLabelFont(43);
    hA4->GetXaxis()->SetLabelSize(16);
    hA4->GetXaxis()->SetLabelOffset(0.02);
    hA4->Draw("COLZ");

    C2->cd(2);
    hA2->GetYaxis()->SetLabelFont(43);
    hA2->GetYaxis()->SetLabelSize(16);
    hA2->GetYaxis()->SetLabelOffset(0.02);
    hA2->GetXaxis()->SetLabelFont(43);
    hA2->GetXaxis()->SetLabelSize(16);
    hA2->GetXaxis()->SetLabelOffset(0.02);
    hA2->Draw("COLZ");

    C2->cd(3);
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
        ++theEvent;
        if(theEvent % 1000 == 0) cout << "Analyzed event " << theEvent << endl;
        //if(theEvent == 2000) break;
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


int FindClusters(const string& filename, int theEvent, const string& treename = "analyzed")
{
    DataReader reader(filename, treename);
    //int theEvent = 0;
    //while(reader.nextEvent()){
        reader.getEvent(theEvent);
        //theEvent++;
        cout << "Analyzing Event " << theEvent << endl;

        // 1. Convert the event into a set of Pulses for the analysis
        cout << "====================================================================" << endl;
        cout << "Conversion of tree entry into pulses" << endl;
        vector<Pulse> pulses = reader.EventPulseConversion();
        vector<Pulse> pulsesCopy = pulses;
        cout << "Found " << pulses.size() << " pulses" << endl;
        //if(pulses.size() == 0) continue;


        // 2. DBSCAN on two planes to first divide into clusters 
        cout << "====================================================================" << endl;
        cout << "Finding clusters with DBSCAN" << endl;
        // DBScan on XY plane
        DBSCAN dbscan(3, 4, 0);
        int clusters = dbscan.Scan(pulses);
        cout << "Found " << clusters << " clusters with XY scan" << endl;

        // DBScan on YZ plane --> Scan on pulsesCopy
        dbscan.changeParameters(8, 4, 1);
        int clusters2 = dbscan.Scan(pulsesCopy);
        
        cout << "Found " << clusters2 << " clusters with YZ scan" << endl;
        cout << "====================" << endl;

        // 3. Separate the alpha particles exploiting their uncorrelation in time
        cout << "Separating pulses relative to alpha particle" << endl;
        set<int> alphaClusters;
        map<int, set<int>> xy_to_yz;

        for (size_t i = 0; i < pulses.size(); ++i) {
            int id_xy = pulses[i].clusterID;
            int id_yz = pulsesCopy[i].clusterID;
            if (id_xy < 0 || id_yz < 0) continue;   // ignore noise (a.k.a pad with clID equal to -2)
            xy_to_yz[id_xy].insert(id_yz);          // cluster in xy --> set of yz cluster indices
        }

        for (const auto& [id_xy, yz_clusters] : xy_to_yz) {
            if (yz_clusters.size() > 1 || yz_clusters.count(-1)) {
                // if a XY cluster gets dismembered in YZ, it is non correlated in time --> alpha particle
                alphaClusters.insert(id_xy);
            }
        }

        // 4. Mark alphas as clusterID = -1
        for (auto& p : pulses) {
            if (alphaClusters.count(p.clusterID)) {
                p.clusterID = -1;
            }
        }

        // 5. Extract Muon related Pulses to apply RANSAC and find multiple tracks
        RANSAC ransac(5, 500, 5);
        vector<Pulse> muonPulses;
        vector<int> indexMap; // map for the muon Pulses: muonPulses[i] → pulses[indexMap[i]]

        for(int cl = 1; cl < clusters; ++cl){
            muonPulses.clear();
            indexMap.clear();
            for (size_t i = 0; i < pulses.size(); ++i){
                if (pulses[i].clusterID == cl) {
                    indexMap.push_back(i);
                    muonPulses.push_back(pulses[i]);
                }
            }
            int subtracks = ransac.MultipleTrackSearch(muonPulses);

            // 6. Assign new clusterID for every track
            int currentID = 1; // start from 10 to avoid conflicts
            for (int k = 0; k < subtracks; ++k){
                for (size_t i = 0; i < muonPulses.size(); ++i){
                    if(muonPulses[i].clusterID == k){
                        int originalIndex = indexMap[i];
                        pulses[originalIndex].clusterID = currentID*10 + cl;
                    }   
                }
                ++currentID;
            }
        }
        
        // now pulses[].clusterID should have:
        // -2 = noise
        // -1 = alphas
        // cl = 10*A + B where B is main cluster from dbscan, A subtrack from ransac
        
        ShowClusters(pulses, pulsesCopy);

        
        //if(clusters == 0) continue;

        cout << "====================" << endl;
        cout << "Analyzing clusters" << endl;
        
        cout << "END of event " << theEvent << endl;
        cout << "====================" << endl;
        //if(theEvent == 1) break;
    //}
        
    

    return 0;
}