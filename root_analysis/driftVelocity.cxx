#include "DataReader.hh"
#include "Log.hh"
#include "ConstantsTPC.hh"
#include "GlobalFunctions.hh"

Logger logger2(LogLevel::INFO);

int DriftVelocity(const string& filename, const string& treename = "analyzed") //default argument for DataReader used afterwards
// analyzes the drift times from a ROOT file and fills histograms with them
{
    logger2.setLevel(LogLevel::WARNING);  // Sets the logger2 to only print warnings or more severe messages(not info/debug)
    DataReader reader(filename, treename); // Opens the specified ROOT file and "analyzed" tree [creates an object (reader()) of the DataReader class, calling its constructor with filename and treename as arguments. reader() is an instance of DataReader, not a function]
    
    // Creation of three histograms
        // ht : all drift times
        // ht_anode : drift times at the anode
        // ht_cathode : drift times at the cathode
        // all with #bins=#samples, covering the range from 0 to the number of samples per waveform.
    TH1D* ht = new TH1D("ht_1_5kV", "Drift Time", SAMPLES, 0, SAMPLES*SAMPLING_TIME); // Creates a 1D histogram of the (distribution of) drift times (read from the TTree); ht = in ter nal name IN ROOT
    TH1D* ht_anode = new TH1D("h_anode_1_5kV", "Anode Time", SAMPLES, 0, SAMPLES*SAMPLING_TIME);
    TH1D* ht_cathode = new TH1D("h_cathode_1_5kV", "Cathode Time", SAMPLES, 0, SAMPLES*SAMPLING_TIME);

    // Event Loop
    int theEvent = 0;
    while(reader.nextEvent()){  // Loops over all the events in the file
        if(reader.getEventType() != 2 && reader.getEventType() != 4) continue; //Keep only events with a single good track
        
        logger2.header("Analyzing event " + to_string(theEvent) + " of type " + to_string(reader.getEventType()));

        // Cluster Mapping
        auto& maxT = reader.getTimeMax();
        map<int, vector<int>> clust_to_indices; //maps clusterID to the indices of the pads that belong to that cluster
        vector<int> bad_clusters;

        logger2.info("Initializing map clusterID to Pad indices and selecting good clusters");
        auto& clustID = reader.getClusters();
        for(int k = 0; k < PADS; ++k){
            int id = clustID[k];
            if(id < 1) continue;
            clust_to_indices[id].push_back(k);
        }

        // Bad Cluster Identification (those that hit the top of the chamber)
        for(const auto& [cl_id, indices] : clust_to_indices){
            logger2.debug("> Added clusterID " + to_string(cl_id) + " to the map");
            for(int idx : indices){
                if(YFrompad(idx)>=30) { // if the pad in the cluster is at the top of the chamber
                    bad_clusters.push_back(cl_id); // add the clusterID to the list of bad clusters
                    logger2.debug("> clusterID " + to_string(cl_id) + " hits the top of the chamber: removed");
                    break;
                }
            }
        }

        // Finding Anode/Cathode Times
        logger2.info("Finding time of cathode or anode for good clusters");
        // For each good cluster
        for(const auto& [cl_id, indices] : clust_to_indices){ 
            if(count(bad_clusters.begin(), bad_clusters.end(), cl_id) > 0) continue;

            logger2.debug("> Analyzing cluster " + to_string(cl_id));
            int min_ypad = 32;
            int max_ypad = 0; 
            for(int idx : indices){
                // Find the maximum and minimum y coordinates of the pads in the cluster
                if(YFrompad(idx)> max_ypad) max_ypad = YFrompad(idx);
                if(YFrompad(idx)< min_ypad) min_ypad = YFrompad(idx);
            }

            logger2.debug("> Maximum y reached " + to_string(max_ypad));
            logger2.debug("> Minimum y reached " + to_string(min_ypad));
            if(min_ypad == 0) continue; 
            
            double t_miny = 510., t_maxy = 510.;

            for(int idx : indices){
                // For those max and min y-positions, find the earliest time of each
                if(YFrompad(idx) == min_ypad && maxT[idx] < t_miny) t_miny = maxT[idx]; 
                if(YFrompad(idx) == max_ypad && maxT[idx] < t_maxy) t_maxy = maxT[idx]; 
            }
            logger2.debug("> Time of y_max is " + to_string(t_maxy));
            logger2.debug("> Time of y_min is " + to_string(t_miny));
            if(t_miny < t_maxy){
                ht_cathode->Fill(TimeFromSample(t_maxy));
                logger2.info("Adding to cathode times the value t = " + to_string(t_maxy));
            } 
            else{
                ht_anode->Fill(TimeFromSample(t_maxy));
                logger2.info("Adding to anode times the value t = " + to_string(t_maxy));
            } 
        }
        
        for(int k = 0; k < PADS; k++){  // (for each event) loops over all the pads
            if(clustID[k] > 0){ //If active and in a track
                ht->Fill(TimeFromSample(maxT[k])); // Fills the histogram with the drift time of the pad 
            }
        }
        
        logger2.header("END of event " + to_string(theEvent));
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

    /* //This is to save the histograms in a file
    TFile *ff = TFile::Open("v_drift_histo.root", "UPDATE");
    if ( !ff ) {  logger2.error("Cannot open file to save histograms");  return 1;  }
    ht->Write();
    ht_anode->Write();
    ht_cathode->Write();

    ff->Write();
    ff->Close();
    */
    return 0;
}





int DLCgain(const string& filename, const string& treename = "analyzed") //default argument for DataReader used afterwards
{
    logger2.setLevel(LogLevel::WARNING);  // Sets the logger2 to only print warnings or more severe messages(not info/debug)
    DataReader reader(filename, treename); // Opens the specified ROOT file and "analyzed" tree [creates an object (reader()) of the DataReader class, calling its constructor with filename and treename as arguments. reader() is an instance of DataReader, not a function]
    
    TH1D* hq = new TH1D("hq_340V", "Charge", 2000, 0, 2000); 
    TH1D* hq2 = new TH1D("hq_prim_340V", "Charge", 2000, 0, 2000); 
    int theEvent = 0;
    while(reader.nextEvent()){  // Loops over all the events
        if(reader.getEventType() < 2) continue; //Skip events that do not contain tracks

        auto& maxQ = reader.getAmplitudeMax();
        auto& maxT = reader.getTimeMax();

        //Naive histogram filling
        for(int k = 0; k < PADS; k++){  // (for each event) loops over all the pads
            if(reader.getClusters()[k] >= 10){ //If active and in a good track
                hq->Fill(maxQ[k]); // Fills the histogram with the drift time of the pad 
            }
        }

        // Filling other histogram with only primary pad charges
        map<int, vector<int>> clust_to_indices;

        logger2.info("Initializing map clusterID to Pad indices and selecting good clusters");
        auto& clustID = reader.getClusters();
        for(int k = 0; k < PADS; ++k){
            int id = clustID[k];
            if(id < 10) continue;
            clust_to_indices[id].push_back(k);
        }

        for(const auto& [cl_id, indices] : clust_to_indices){
            logger2.debug("> Added clusterID " + to_string(cl_id) + " to the map");
            for(int y = 0;  y < NPAD_Y; ++y){
                double min_time = 510.0;
                int good_idx = 0;
                bool found = false;
                for(int idx : indices){
                    if((YFrompad(idx) == y) && (maxT[idx] < min_time)){
                        min_time = maxT[idx];
                        good_idx = idx;
                        found = true;
                    }
                }
                if(found)  hq2->Fill(maxQ[good_idx]);
            }
            
        }

        
        theEvent++;
        
    }

    hq->SetDirectory(gROOT); // Makes sure the histogram is managed by ROOT
    hq2->SetDirectory(gROOT);
    hq->SetTitle("Charge distribution;Max Amplitude [ADC cts];Counts"); // Sets axis labels (cosmic rays since tracks-only)
    hq2->SetLineColor(kRed);
    
    TCanvas* C = new TCanvas("C", "Drift_time", 800, 600); // Creates a canvas window for drawing
    C->SetFillStyle(4000); // fill style of the canvas background: no fill 

    hq->Draw("HIST"); // with no specification of the event in the histogram
    hq2->Draw("same");
     
    
    //This is to save the histograms in a file
    TFile *ff = TFile::Open("dlc_histo.root", "UPDATE");
    if ( !ff ) {  logger2.error("Cannot open file to save histograms");  return 1;  }
    hq->Write();
    hq2->Write();
    ff->Write();
    ff->Close();
    

    return 0; // To indicate successful execution (reader object destructed automatically)
}