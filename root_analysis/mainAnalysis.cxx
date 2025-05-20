#include "ConstantsTPC.hh"
#include "Log.hh"
#include "DataReader.hh"
#include "WaveAnalyzer.hh"

#include "DBSCAN.hh"
#include "RANSAC.hh"

// AnalyzeFile(filename) and SingleEvent(filename, event) (already plotting) are the main entry points for processing data files.
    // they both call FindClusters() and ClassifyEvent() 
    // - FindClusters() groups pulses into clusters and if bool shows a plot using ShowEventWithClusters()
    // - ClassifyEvent() determines the event type based on clusters.

// DriftVelocity() is only run if explicitly called

Logger logger(LogLevel::INFO);

void ShowEventWithClusters(vector<Pulse>& pulsesXY)
{
    //Generate the histograms
    TH2D* hA = new TH2D("hA_XY", "Max_Amplitude_XY", NPAD_X, 0, NPAD_X, NPAD_Y, 0, NPAD_Y);
    TH2D* hCl = new TH2D("hCl_XY", "Clusters_XY", NPAD_X, 0, NPAD_X, NPAD_Y, 0, NPAD_Y);
    TH2D* hA3 = new TH2D("hA_XZ", "Max_Amplitude_XZ", NPAD_X, 0, NPAD_X, SAMPLES, 0, SAMPLES);
    TH2D* hA4 = new TH2D("hA_YZ", "Max_Amplitude_YZ", SAMPLES, 0, SAMPLES, NPAD_Y, 0, NPAD_Y); 
    hA->SetTitle("Max Amplitude - XY view");
    hCl->SetTitle("Clusters - XY view");
    hA3->SetTitle("Max Amplitude - XZ view");
    hA4->SetTitle("Max Amplitude - YZ view");
    
    hA->SetDirectory(gROOT);
    hCl->SetDirectory(gROOT);
    hA3->SetDirectory(gROOT);
    hA4->SetDirectory(gROOT);

    //Loop over all hits
    for(size_t i = 0; i < pulsesXY.size(); i++){
        auto pulse = pulsesXY[i];
        int x = pulse.xpad;
        int y = pulse.ypad;
        int t = (int)pulse.time;
        int cl = pulse.clusterID;
        double ampl = pulse.amplitude;
        hA->SetBinContent(x+1, y+1, ampl);
        hCl->SetBinContent(x+1, y+1, cl);
        hA3->SetBinContent(x+1, t+1, ampl);
        hA4->SetBinContent(t+1, y+1,  ampl);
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

    C2->cd(4);
    hA4->GetYaxis()->SetLabelFont(43);
    hA4->GetYaxis()->SetLabelSize(16);
    hA4->GetYaxis()->SetLabelOffset(0.02);
    hA4->GetXaxis()->SetLabelFont(43);
    hA4->GetXaxis()->SetLabelSize(16);
    hA4->GetXaxis()->SetLabelOffset(0.02);
    hA4->Draw("COLZ");

    C2->cd(2);
    hCl->GetYaxis()->SetLabelFont(43);
    hCl->GetYaxis()->SetLabelSize(16);
    hCl->GetYaxis()->SetLabelOffset(0.02);
    hCl->GetXaxis()->SetLabelFont(43);
    hCl->GetXaxis()->SetLabelSize(16);
    hCl->GetXaxis()->SetLabelOffset(0.02);
    hCl->Draw("COLZ");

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

void FindClusters(vector<Pulse>& pulses, int theEvent, bool plot)
{
        // 1. Convert the event into a set of Pulses for the analysis
        logger.info("Conversion of tree entry into pulses");
        vector<Pulse> pulsesCopy = pulses;
        logger.debug(" > Found " + to_string((int)pulses.size()) + " pulses" );
        
        // 2. DBSCAN on two planes to first divide into clusters 
        logger.info("Finding clusters with DBSCAN");
        // DBScan on XY plane
        DBSCAN dbscan(3, 4, 0); //NB parameters are, in order: epsilon, min_points, planeID
        int clusters = dbscan.Scan(pulses);
        logger.debug(" > Found " + to_string(clusters) + " clusters with XY scan" );

        // DBScan on YZ plane --> Scan on pulsesCopy
        dbscan.changeParameters(5, 4, 1);
        int clusters2 = dbscan.Scan(pulsesCopy);
        logger.debug(" > Found " + to_string(clusters2) + " clusters with YZ scan" );
        // 3. Separate the alpha particles exploiting their uncorrelation in time
        logger.info("Separating pulses relative to alpha particle using DBSCAN on yz" );

        set<int> alphaClusters;      // set of indices of pulses which refer to alpha particle
        map<int, set<int>> xy_to_yz; // map xy cluster --> set of yz cluster indices

        for (size_t i = 0; i < pulses.size(); ++i) {
            int id_xy = pulses[i].clusterID;
            int id_yz = pulsesCopy[i].clusterID;
            if (id_xy < 0) continue;   // ignore noise (a.k.a pad with clID equal to -2)
            xy_to_yz[id_xy].insert(id_yz);          // cluster in xy --> set of yz cluster indices
        }

        /* // Simple mechanism to distinguish alphas: not used
        for (const auto& [id_xy, yz_clusters] : xy_to_yz) {
            if (yz_clusters.size() > 1) {
                // if a XY cluster gets dismembered in YZ, it is non correlated in time --> alpha particle
                alphaClusters.insert(id_xy);
            }
        }
        */

        // If a xy_clust is composed of more than 50% by noise in yz_clust, then it is alpha
        for (const auto& [id_xy, yz_clusters] : xy_to_yz) {
            std::vector<int> indices;
            for (size_t i = 0; i < pulses.size(); ++i) {
                if (pulses[i].clusterID == id_xy) indices.push_back(i);
            }

            int noiseCount = 0;
            for (int idx : indices) {
                if (pulsesCopy[idx].clusterID == -2) ++noiseCount;
            }

            if (noiseCount >= 0.5 * indices.size()) {
                alphaClusters.insert(id_xy);
                continue;
            }
        }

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

                // Check if a yz_clust has valid subgroup more than 15 pts and not entirely located in the alpha zone
                //Alpha zone evaluated between pad_x 25 to 36 and pad_y 5 to 20
                bool hasValidGroup = false;
                vector<int> valid_id_yz;
                for (const auto& [id_yz, indices] : yz_to_indices) {
                    if (id_yz < 0) continue; // ignore noise
                    if (indices.size() >= 15) {
                        int noAlphaZonePads = 0;
                        for (int idx : indices) {
                            if(pulses[idx].xpad < 25 || pulses[idx].ypad < 5 || pulses[idx].ypad > 20) noAlphaZonePads++;  
                        }  
                        if(noAlphaZonePads >= 0.2 * indices.size()){
                            hasValidGroup = true;
                            valid_id_yz.push_back(id_yz);
                        }
                    }
                }

                if (!hasValidGroup) {
                    alphaClusters.insert(id_xy); // the entire xy_cluster is an alpha (possibly)
                } else {
                    // Valid subclust present: mark other points as alpha particle
                    for (const auto& [id_yz, indices] : yz_to_indices) {
                        if (count(valid_id_yz.begin(), valid_id_yz.end(), id_yz) < 1) {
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

        logger.debug(" > Found " + to_string(alphaPads) + " pads possibly related to alpha event");

        // 5. Extract Muon related Pulses to apply RANSAC and find multiple tracks
        logger.info("Dividing multiple muon tracks with RANSAC");
        RANSAC ransac(5, 600, 10); //NB parameters are, in order: distance_thr, iterations, min_points
        vector<Pulse> muonPulses;
        vector<int> indexMap; // map for the muon Pulses: muonPulses[i] → pulses[indexMap[i]]

        for(int cl = 1; cl <= clusters; ++cl){
            muonPulses.clear();
            indexMap.clear();
            for (size_t i = 0; i < pulses.size(); ++i){
                if (pulses[i].clusterID == cl) {
                    indexMap.push_back(i);
                    muonPulses.push_back(pulses[i]);
                }
            }

            int subtracks = ransac.MultipleTrackSearch(muonPulses);

            logger.debug(" > Found " + to_string(subtracks) + " subTracks for cluster #" + to_string(cl));

            // 6. Assign new clusterID for every track
            int currentID = 1; 
            for (int k = 1; k <= subtracks; ++k){
                for (size_t i = 0; i < muonPulses.size(); ++i){
                    if(muonPulses[i].clusterID == k){
                        int originalIndex = indexMap[i];
                        pulses[originalIndex].clusterID = cl + 10 * currentID;
                    }
                    if(muonPulses[i].clusterID == -3){
                        int originalIndex = indexMap[i];
                        pulses[originalIndex].clusterID = -3;
                    }
                }
                ++currentID;
            }
        }
        
        logger.header("END OF CLUSTER SEARCH");
        logger.info(string("Now pulses[].clusterID should have: \n")
                     + "> -3 = unknown \n"
                     + "> -2 = noise \n"
                     + "> -1 = alphas \n"
                     + "> 10*A + B  = track, where B is main cluster from dbscan, A subtrack from ransac");
        
        if(plot) ShowEventWithClusters(pulses);   
}

EventType ClassifyEvent(const std::vector<Pulse>& pulses) {
    bool hasAlpha = false;
    bool hasTrack = false;
    set<int> mainTrackIDs; // Set of main clusters

    for (const auto& p : pulses) {
        if (p.clusterID == -2) continue; // ignore noise

        if (p.clusterID == -1) {
            hasAlpha = true;
        } else if (p.clusterID >= 0) {
            int subID = p.clusterID / 10; // searches for subtracks
            mainTrackIDs.insert(subID);
            hasTrack = true;
        }
    }

    if (hasAlpha && hasTrack) {
        if (mainTrackIDs.size() >= 2) return EventType::AlphaPlusMultipleTrack;
        else return EventType::AlphaPlusTrack;
    }
    if (hasAlpha) return EventType::AlphaOnly;
    if (hasTrack) {
        if (mainTrackIDs.size() >= 2) return EventType::TrackMultiple;
        else return EventType::TrackSimple;
    }

    return EventType::NoiseOnly;
}


void SingleEvent(const string& filename, int theEvent)
{
    logger.setLevel(LogLevel::DEBUG);
    DataReader reader(filename, "events");
    reader.getEvent(theEvent);

    logger.header("Finding clusters for event " + to_string(theEvent));

    vector<Pulse> pulses = reader.EventPulseConversion();
    FindClusters(pulses, theEvent, true);
    EventType evType = ClassifyEvent(pulses);
    logger.info("This event is of type: " + EvTypeToString(evType));
}

int AnalyzeFile(const string& filename)
// Creates the "analyzed" TTree of my ROOT file outputting it in a different path 
{
    logger.setLevel(LogLevel::WARNING);
    //Initialize the reader and the analyzer
    DataReader reader(filename, "events");

    
    string root_folder = "../root_data/";
    string ana_folder = "analyzed/";
    size_t dot_pos = filename.rfind('R');
    string base_filename;
    if (dot_pos != string::npos) {
      base_filename = filename.substr(dot_pos, 100);  // Finde true file name
    }
    string root_output_name = root_folder + ana_folder + base_filename; //Output file name

    WaveAnalyzer analyzer(root_output_name); // (start of) the construction of analyzer object of WaveAnalyzer. It is constructed with the output file name where the analyzed TTree will be written:

    //Cycle over the events
    int theEvent = 0;
    int types[6] = {};
    while (reader.nextEvent()) { // for each event in the input file

        // Reset the anlyzer
        analyzer.ResetOutput();

        // Convert to pulses to find the clusters
        vector<Pulse> pulses = reader.EventPulseConversion();
        FindClusters(pulses, theEvent, false);
        EventType evType = ClassifyEvent(pulses);
        int eventTypeInt = static_cast<int>(evType);
        types[eventTypeInt]++;
        
        // prepares the necessary arrays in the Waveanalyzer analyzer object that will become the branches of the "analyzer" TTree
        int clusters[PADS] = {};
        int padStatus[PADS] = {};
        for(auto p : pulses){
            int k = padNum(p.xpad, p.ypad);
            clusters[k] = p.clusterID;
            padStatus[k] = p.flag;
        }
        
        logger.info("This event is of type: " + EvTypeToString(evType) );
        pulses.clear();

        //Get the waveforms
        auto& wf = reader.getWaveforms(); // returns a re fe rence to the 2D array containing the raw waveform data for all pads and all time samples for the current event: double _waveform[PADS][SAMPLES];
        
        //Proceed with the analysis filling the internal arrays in the WaveAnalyzer object
        analyzer.SetClusters(clusters);
        analyzer.SetPadStatus(padStatus);
        analyzer.AnalyzeEvent(theEvent, eventTypeInt, wf);
        ++theEvent;
        if(theEvent % 500 == 0){ 
            logger.warning("Analyzed event " + to_string(theEvent));
            logger.warning(string("Collected a total of: \n")
                            + OKCYAN + "====================================================================\n"
                            + "Noise Only : \t\t\t" + to_string(types[0]) + "\n"
                            + "Alpha Only : \t\t\t" + to_string(types[1]) + "\n"
                            + "Single Track Only : \t\t" + to_string(types[2]) + "\n"
                            + "Multiple Track Only : \t\t" + to_string(types[3]) + "\n"
                            + "Alpha & Track : \t\t" + to_string(types[4]) + "\n"
                            + "Alpha & Multiple Track : \t" + to_string(types[5]) + "\n"   
                            + "===================================================================="       
            );
        }
        //if(theEvent == 2000) break;
    }

    logger.warning("End of file reached: analyzed " + to_string(theEvent) + " events");
    logger.warning(string("Collected a total of: \n")
                            + OKCYAN + "====================================================================\n"
                            + "Noise Only : \t\t\t" + to_string(types[0]) + "\n"
                            + "Alpha Only : \t\t\t" + to_string(types[1]) + "\n"
                            + "Single Track Only : \t\t" + to_string(types[2]) + "\n"
                            + "Multiple Track Only : \t\t" + to_string(types[3]) + "\n"
                            + "Alpha & Track : \t\t" + to_string(types[4]) + "\n"
                            + "Alpha & Multiple Track : \t" + to_string(types[5]) + "\n"   
                            + "===================================================================="       
            );
    analyzer.WriteOutput(); // writes all the accumulated data into the output ROOT file in a TTree named "analyzed".
    
    return 0;
}

int DriftVelocity(const string& filename, const string& treename = "analyzed") //default argument for DataReader used afterwards
{
    logger.setLevel(LogLevel::WARNING);  // Sets the logger to only print warnings or more severe messages(not info/debug)
    DataReader reader(filename, treename); // Opens the specified ROOT file and "analyzed" tree [creates an object (reader()) of the DataReader class, calling its constructor with filename and treename as arguments. reader() is an instance of DataReader, not a function]
    
    TH1D* ht = new TH1D("ht", "Drift Time", SAMPLES, 0, SAMPLES*SAMPLING_TIME); // Creates a 1D histogram of the (distribution of) drift times (read from the TTree) with #bins=#samples, covering the range from 0 to the number of samples per waveform. ht = in ter nal name IN ROOT
    TH1D* ht_anode = new TH1D("h_anode", "Anode Time", SAMPLES, 0, SAMPLES*SAMPLING_TIME);
    TH1D* ht_cathode = new TH1D("h_cathode", "Cathode Time", SAMPLES, 0, SAMPLES*SAMPLING_TIME);

    int theEvent = 0;
    while(reader.nextEvent()){  // Loops over all the events
        if(reader.getEventType() < 2) continue; //Keep only evs with a single good track
        
        logger.header("Analyzing event " + to_string(theEvent) + " of type " + to_string(reader.getEventType()));

        auto& maxT = reader.getTimeMax();
        map<int, vector<int>> clust_to_indices;
        vector<int> bad_clusters;

        logger.info("Initializing map clusterID to Pad indices and selecting good clusters");
        auto& clustID = reader.getClusters();
        for(int k = 0; k < PADS; ++k){
            int id = clustID[k];
            if(id < 1) continue;
            clust_to_indices[id].push_back(k);
        }

        
        for(const auto& [cl_id, indices] : clust_to_indices){
            logger.debug("> Added clusterID " + to_string(cl_id) + " to the map");
            for(int idx : indices){
                if(YFrompad(idx)>=30) {
                    bad_clusters.push_back(cl_id);
                    logger.debug("> clusterID " + to_string(cl_id) + " hits the top of the chamber: removed");
                    break;
                }
            }
        }

        logger.info("Finding time of cathode or anode for good clusters");
        for(const auto& [cl_id, indices] : clust_to_indices){
            if(count(bad_clusters.begin(), bad_clusters.end(), cl_id) > 0) continue;

            logger.debug("> Analyzing cluster " + to_string(cl_id));
            int min_ypad = 32;
            int max_ypad = 0; 
            for(int idx : indices){
                if(YFrompad(idx)> max_ypad)max_ypad = YFrompad(idx);
                if(YFrompad(idx)< min_ypad) min_ypad = YFrompad(idx);
            }

            logger.debug("> Maximum y reached " + to_string(max_ypad));
            logger.debug("> Minimum y reached " + to_string(min_ypad));
            if(min_ypad == 0) continue; 
            
            double t_miny = 510., t_maxy = 510.;

            for(int idx : indices){
                if(YFrompad(idx) == min_ypad && maxT[idx] < t_miny) t_miny = maxT[idx]; 
                if(YFrompad(idx) == max_ypad && maxT[idx] < t_maxy) t_maxy = maxT[idx]; 
            }
            logger.debug("> Time of y_max is " + to_string(t_maxy));
            logger.debug("> Time of y_min is " + to_string(t_miny));
            if(t_miny < t_maxy){
                ht_cathode->Fill(TimeFromSample(t_maxy));
                logger.info("Adding to cathode times the value t = " + to_string(t_maxy));
            } 
            else{
                ht_anode->Fill(TimeFromSample(t_maxy));
                logger.info("Adding to anode times the value t = " + to_string(t_maxy));
            } 
        }
        
        for(int k = 0; k < PADS; k++){  // (for each event) loops over all the pads
            if(clustID[k] > 0){ //If active and in a track
                ht->Fill(TimeFromSample(maxT[k])); // Fills the histogram with the drift time of the pad 
            }
        }
        
        logger.header("END of event " + to_string(theEvent));
        theEvent++;
        //if(theEvent == 10) break;
    }

    ht->SetDirectory(gROOT); // Makes sure the histogram is managed by ROOT
    ht_cathode->SetDirectory(gROOT);
    ht_anode->SetDirectory(gROOT);
    ht->SetTitle("Drift Time - cosmic rays;Time [ns];Counts"); // Sets axis labels (cosmic rays since tracks-only)
    ht_anode->SetLineColor(kRed);
    ht_cathode->SetLineColor(kGreen+3);

    
    TCanvas* C = new TCanvas("C", "Drift_time", 800, 600); // Creates a canvas window for drawing
    C->SetFillStyle(4000); // fill style of the canvas background: no fill 

    ht->Draw("HIST"); 
    ht_anode->Draw("same");
    ht_cathode->Draw("same");

    return 0; // To indicate successful execution (reader object destructed automatically)
}





int DLCgain(const string& filename, const string& treename = "analyzed") //default argument for DataReader used afterwards
{
    logger.setLevel(LogLevel::WARNING);  // Sets the logger to only print warnings or more severe messages(not info/debug)
    DataReader reader(filename, treename); // Opens the specified ROOT file and "analyzed" tree [creates an object (reader()) of the DataReader class, calling its constructor with filename and treename as arguments. reader() is an instance of DataReader, not a function]
    
    TH1D* hq = new TH1D("hq", "Charge", 2000, 0, 2000); 
    int theEvent = 0;
    while(reader.nextEvent()){  // Loops over all the events
        if(reader.getEventType() < 2) continue; //Skip events that do not contain tracks
        auto& maxQ = reader.getAmplitudeMax();
        for(int k = 0; k < PADS; k++){  // (for each event) loops over all the pads
            if(reader.getClusters()[k] > 0){ //If active and in a track
                hq->Fill(maxQ[k]); // Fills the histogram with the drift time of the pad 

            }
        }
        
        theEvent++;
        
    }
    hq->SetDirectory(gROOT); // Makes sure the histogram is managed by ROOT
    hq->SetTitle("Charge distribution;Max Amplitude [ADC cts];Counts"); // Sets axis labels (cosmic rays since tracks-only)

    
    TCanvas* C = new TCanvas("C", "Drift_time", 800, 600); // Creates a canvas window for drawing
    C->SetFillStyle(4000); // fill style of the canvas background: no fill 

    hq->Draw("HIST"); // with no specification of the event in the histogram


    return 0; // To indicate successful execution (reader object destructed automatically)
}





void AnalyzeAllFiles() {
    const string& folder = "../root_data";
    void *dir = gSystem->OpenDirectory(folder.c_str());
    const char *entry;

    while ((entry = gSystem->GetDirEntry(dir))) {
        string fname(entry);
        if (fname.size() > 5 && fname.substr(fname.size() - 5) == ".root") {
            string fullpath = folder + "/" + fname;
            cout << "=== Processing file: " << fullpath << " ===" << endl;
            AnalyzeFile(fullpath);
        }
    }

    gSystem->FreeDirectory(dir);
}