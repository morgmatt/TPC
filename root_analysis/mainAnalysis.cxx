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
    TH2D* hA2 = new TH2D("hA_XY2", "Max_Amplitude_XY", NPAD_X, 0, NPAD_X, NPAD_Y, 0, NPAD_Y);
    TH2D* hA3 = new TH2D("hA_YZ", "Max_Amplitude_YZ", SAMPLES, 0, SAMPLES, NPAD_Y, 0, NPAD_Y);
    TH2D* hA4 = new TH2D("hA_YZ2", "Max_Amplitude_YZ", SAMPLES, 0, SAMPLES, NPAD_Y, 0, NPAD_Y); 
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
        if(theEvent % 1000 == 0) cout << OKBLUE << "Analyzed event " << theEvent << ENDC << endl;
        //if(theEvent == 2000) break;
    }
    cout << OKGREEN << "End of file reached: analyzed " << theEvent << " events" << ENDC << endl;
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
        cout << HEADER << "====================================================================" << ENDC << endl;
        cout << HEADER << "Analyzing Event " << theEvent << ENDC << endl;
        cout << HEADER << "====================================================================" << ENDC << endl;
        // 1. Convert the event into a set of Pulses for the analysis
        
        cout << OKBLUE <<  "Conversion of tree entry into pulses" << ENDC << endl;
        vector<Pulse> pulses = reader.EventPulseConversion();
        vector<Pulse> pulsesCopy = pulses;
        cout << OKBLUE << " > Found " << pulses.size() << " pulses" << ENDC << endl;
        cout << HEADER << "====================================================================" << ENDC << endl;


        //if(pulses.size() == 0) continue;

        // 2. DBSCAN on two planes to first divide into clusters 
        cout << OKCYAN << "Finding clusters with DBSCAN" << ENDC << endl;
        // DBScan on XY plane
        DBSCAN dbscan(3, 4, 0);
        int clusters = dbscan.Scan(pulses);
        cout << OKCYAN << " > Found " << clusters << " clusters with XY scan" << ENDC << endl;

        // DBScan on YZ plane --> Scan on pulsesCopy
        dbscan.changeParameters(6, 4, 1);
        int clusters2 = dbscan.Scan(pulsesCopy);
        
        cout << OKCYAN << " > Found " << clusters2 << " clusters with YZ scan" << ENDC << endl;
        cout << HEADER << "====================================================================" << ENDC << endl;

        // 3. Separate the alpha particles exploiting their uncorrelation in time
        cout << OKBLUE "Separating pulses relative to alpha particle using DBSCAN on yz" << ENDC << endl;
        set<int> alphaClusters;      // set of indices of pulses which refer to alpha particle
        map<int, set<int>> xy_to_yz; // map xy cluster --> set of yz cluster indices

        for (size_t i = 0; i < pulses.size(); ++i) {
            int id_xy = pulses[i].clusterID;
            int id_yz = pulsesCopy[i].clusterID;
            if (id_xy < 0) continue;   // ignore noise (a.k.a pad with clID equal to -2)
            xy_to_yz[id_xy].insert(id_yz);          // cluster in xy --> set of yz cluster indices
        }

        /* // Simple mechanism to distinguish alphas
        for (const auto& [id_xy, yz_clusters] : xy_to_yz) {
            if (yz_clusters.size() > 1) {
                // if a XY cluster gets dismembered in YZ, it is non correlated in time --> alpha particle
                alphaClusters.insert(id_xy);
            }
        }
        */

        // Mechanism to separate possible tracks that pass through alpha signals
        int alphaPads = 0;
        for (const auto& [id_xy, yz_clusters] : xy_to_yz) { //go analyze each xy cluster
            // if a xy_clust gets dismembered into multiple yz_clust, it is non correlated in time --> alpha particle present
            if (yz_clusters.size() > 1) {   
                
                // For each xy_clust, map the indices of pulses which belong to each yz_clust
                map<int, vector<int>> yz_to_indices;
                for (size_t i = 0; i < pulses.size(); ++i) {
                    if (pulses[i].clusterID == id_xy) {
                        int id_yz = pulsesCopy[i].clusterID;
                        yz_to_indices[id_yz].push_back(i);
                    }
                }

                // Check if a yz_clust has more than 25 pts
                bool hasValidGroup = false;
                int subMaxSize = 0;
                for (const auto& [id_yz, indices] : yz_to_indices) {
                    if (id_yz < 0) continue; // ignore noise
                    if (indices.size() >= 25 && indices.size() > subMaxSize) {
                        hasValidGroup = true;
                        subMaxSize = indices.size() - 1;
                    }
                }

                if (!hasValidGroup) {
                    alphaClusters.insert(id_xy); // the entire xy_cluster is an alpha (possibly)
                } else {
                    // Valid subgroup present: take the one with most points and mark other points as alpha particle
                    for (const auto& [id_yz, indices] : yz_to_indices) {
                        if (id_yz < 0 || indices.size() < subMaxSize) {
                            for (int idx : indices) {
                                pulses[idx].clusterID = -1; // alpha particle mark
                                alphaPads++;
                            }
                        }
                    }
                }
            }   
        }
        
        // 4. Mark alphas as clusterID = -1
        for (auto& p : pulses) {
            if (alphaClusters.count(p.clusterID)) {
                p.clusterID = -1;
                alphaPads++;
            }
        }

        cout << OKBLUE << " > Found " << alphaPads << " pads possibly related to alpha event" << ENDC << endl;
        cout << HEADER << "====================================================================" << ENDC << endl;

        // 5. Extract Muon related Pulses to apply RANSAC and find multiple tracks
        cout << OKCYAN << "Dividing multiple muon tracks with RANSAC" << ENDC << endl;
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

            cout << OKCYAN << " > Found " << subtracks << " subTracks for cluster #" << cl << ENDC << endl;

            // 6. Assign new clusterID for every track
            int currentID = 1; // start from 10 to avoid conflicts
            for (int k = 0; k < subtracks; ++k){
                for (size_t i = 0; i < muonPulses.size(); ++i){
                    if(muonPulses[i].clusterID == k){
                        int originalIndex = indexMap[i];
                        pulses[originalIndex].clusterID = 10 * cl + currentID;
                    }   
                }
                ++currentID;
            }
        }
        
        cout << OKGREEN << "====================================================================" << ENDC << endl;
        cout << OKGREEN << "END OF CLUSTER SEARCH FOR EVENT " << theEvent << endl;
        cout << OKGREEN << "====================================================================" << ENDC << endl;
        
        // now pulses[].clusterID should have:
        // -2 = noise
        // -1 = alphas
        // cl = 10*A + B where A is main cluster from dbscan, B subtrack from ransac
        
        ShowClusters(pulses, pulsesCopy);

    //}
        
    

    return 0;
}