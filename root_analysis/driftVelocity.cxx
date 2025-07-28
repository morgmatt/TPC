#include "DataReader.hh"
#include "Log.hh"
#include "ConstantsTPC.hh"
#include "GlobalFunctions.hh"

Logger logger2(LogLevel::INFO); 
// logger2 not specifically tied to drift velocity or DLC gain (functions of this file), it is just a logger used in this file

int DriftVelocity(const string& filename, const string& treename = "analyzed") //default argument for DataReader used afterwards
// analyzes the drift times from a ROOT file and fills histograms with them
{
    logger2.setLevel(LogLevel::WARNING);  // Sets the logger2 to only print warnings or more severe messages (info/debug messages are hided)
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
            // auto lets the compiler deduce the variable type automatically (based in the initialization expression/ value)
            // auto& creates a reference to "the variable", so that it is not copied, but used directly. [so any change in maxT changes also the array which it comes from]
            // maxT is the reference to ("the variable") the array of maximum times of the pads in the event (which is a memeber of the DataReader class)
        map<int, vector<int>> clust_to_indices; //maps clusterID to the indices of the pads that belong to that cluster
        vector<int> bad_clusters;

        logger2.info("Initializing map clusterID to Pad indices and selecting good clusters");
        auto& clustID = reader.getClusters(); // clusterID (is a reference to another vector inside reader that) stores the cluster ID of each pad in the event
        // Loop over all the pads in the event
        for(int k = 0; k < PADS; ++k){
            int id = clustID[k];
            if(id < 1) continue; //if the pad is not in a cluster, skip it
            clust_to_indices[id].push_back(k); // add the pad index (k) to the list of indices for that cluster ID (id) in the map
                                                // the actual clustering analysis is probably done in the code that fills the "analyzed" ROOT file. Here we are just organizing.
        }

        // Bad Cluster Identification (those that hit the top of the chamber) [bad only regarding our interest in this driftVelocity function!]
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
        // For each good cluster (those that hit either the  anode or the cathode, but not the top of the chamber)
        for(const auto& [cl_id, indices] : clust_to_indices){ 
            if(count(bad_clusters.begin(), bad_clusters.end(), cl_id) > 0) continue; //  if in the list of bad clusters, continue = skip the rest of the loop for this cluster

            logger2.debug("> Analyzing cluster " + to_string(cl_id));
            int min_ypad = 32;
            int max_ypad = 0; 
            for(int idx : indices){
                // Find the maximum and minimum y coordinates of the pads in the cluster
                // which (since good cluster selection) will be at the anode or at the cathode
                if(YFrompad(idx)> max_ypad) max_ypad = YFrompad(idx);
                if(YFrompad(idx)< min_ypad) min_ypad = YFrompad(idx);
            }

            logger2.debug("> Maximum y reached " + to_string(max_ypad));
            logger2.debug("> Minimum y reached " + to_string(min_ypad));
            if(min_ypad == 0) continue; 
            
            double t_miny = 510., t_maxy = 510.;

            for(int idx : indices){
                // For those max and min y-positions (cathode or anode each), find the earliest time of each
                // since the earliest time will always be that of the anode [our signla is from electrons that by nature travel from cathode to anode, so anode drift time will be minimal since there is no much to drift (travel)]
                if(YFrompad(idx) == min_ypad && maxT[idx] < t_miny) t_miny = maxT[idx]; // For pads at the minimum y position, if their time is less than the current minimum, update t_miny.
                if(YFrompad(idx) == max_ypad && maxT[idx] < t_maxy) t_maxy = maxT[idx]; // For pads at the maximum y position, if their time is less than the current maximum, update t_maxy.
            }
            logger2.debug("> Time of y_max is " + to_string(t_maxy));
            logger2.debug("> Time of y_min is " + to_string(t_miny));
            if(t_miny < t_maxy){
                ht_cathode->Fill(TimeFromSample(t_maxy)); // the larger times corresponds to the drifting from cathode time
                logger2.info("Adding to cathode times the value t = " + to_string(t_maxy));
            } 
            else{
                ht_anode->Fill(TimeFromSample(t_maxy)); // the smaller time corresponds to the drifting from anode time
                logger2.info("Adding to anode times the value t = " + to_string(t_maxy));
            } 
        }
        
        // Fill all drift times in the main drift time histogram
        for(int k = 0; k < PADS; k++){  // (for each event) loops over all the pads in a cluster 
            if(clustID[k] > 0){ //If active and in a track
                ht->Fill(TimeFromSample(maxT[k])); // Fills the histogram with the drift time of the pad 
            }
        }
        
        // Event end
        logger2.header("END of event " + to_string(theEvent));
        theEvent++;
        //if(theEvent == 10) break;
    }

    // Histogram styling and drawing

    ht->SetDirectory(gROOT); // Makes sure the histogram is managed by ROOT
    ht_cathode->SetDirectory(gROOT); // ''
    ht_anode->SetDirectory(gROOT); // ''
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
// analyzes charge distributions from a ROOT file and fills histograms with them
{
    logger2.setLevel(LogLevel::WARNING);  // Sets the logger2 to only print warnings or more severe messages(not info/debug)
    DataReader reader(filename, treename); // Opens the specified ROOT file and "analyzed" tree [creates an object (reader()) of the DataReader class, calling its constructor with filename and treename as arguments. reader() is an instance of DataReader, not a function]
    
    TH1D* hq = new TH1D("hq_340V", "Charge", 2000, 0, 2000); //  histogram for all pad charges: 2000 bins, from 0 to 2000 ADC counts
    TH1D* hq2 = new TH1D("hq_prim_340V", "Charge", 2000, 0, 2000); // histogram for primary pad charges (one per y-row (vertical position) per cluster)
    
    int theEvent = 0;
    while(reader.nextEvent()){  // Loops over all the events
        if(reader.getEventType() < 2) continue; //Skip events that do not contain tracks

        auto& maxQ = reader.getAmplitudeMax();
        auto& maxT = reader.getTimeMax();

        //Naive histogram filling
        for(int k = 0; k < PADS; k++){  // (for each event) loops over all the pads
            if(reader.getClusters()[k] >= 10){ //If active pad and in a good track (/cluster)
                hq->Fill(maxQ[k]); // Fills the histogram with the maximum amplitude (charge) of the pad 
            }
        // it can include multiple in the same cluster and row (possibly also including noise)
        }

        // Filling other histogram with only primary pad charges
        map<int, vector<int>> clust_to_indices; // maps clusterID to the indices of the pads that belong to that cluster

        logger2.info("Initializing map clusterID to Pad indices and selecting good clusters");
        auto& clustID = reader.getClusters();
        for(int k = 0; k < PADS; ++k){
            int id = clustID[k];
            if(id < 10) continue;
            clust_to_indices[id].push_back(k);
        }

        for(const auto& [cl_id, indices] : clust_to_indices){ // for each cluster
            logger2.debug("> Added clusterID " + to_string(cl_id) + " to the map");
            for(int y = 0;  y < NPAD_Y; ++y){ // for each y-row
                double min_time = 510.0;
                int good_idx = 0;
                bool found = false;
                // Find the pad with the minimum time (earliest signal, first arrival of electrons) since later signals could be due to (charge cloud) diffusion, noise or secondary effects such as electronics response.
                for(int idx : indices){ // for each pad in the (good) cluster
                    if((YFrompad(idx) == y) && (maxT[idx] < min_time)){ // if the pad is in the current y-row and has the minimum time
                        min_time = maxT[idx];
                        good_idx = idx;
                        found = true;
                    }
        // this helps avoid double counting signals from the same cluster in the same y-row   
                }
                if(found)  hq2->Fill(maxQ[good_idx]); // fill the histogram hqs with its charge
            }
            
        }

        
        theEvent++;
        
    }

    // Histogram styling and drawing

    hq->SetDirectory(gROOT); // Makes sure the histogram is managed by ROOT
    hq2->SetDirectory(gROOT);
    hq->SetTitle("Charge distribution;Max Amplitude [ADC cts];Counts"); // Sets axis labels 
    hq2->SetLineColor(kRed);
    
    TCanvas* C = new TCanvas("C", "Drift_time", 800, 600); // Creates a canvas window for drawing
    C->SetFillStyle(4000); // fill style of the canvas background: no fill 

    hq->Draw("HIST"); // with no specification of the event in the histogram
    hq2->Draw("same");
     
    
    //This is to save the histograms in a file
    TFile *ff = TFile::Open("dlc_histo.root", "UPDATE"); // opens a ROOT file for output
    if ( !ff ) {  logger2.error("Cannot open file to save histograms");  return 1;  }
    // writes bother histograms to the file
    hq->Write();
    hq2->Write();
    ff->Write();
    ff->Close();
    

    return 0; // To indicate successful execution (reader object destructed automatically)
}



int LampDLCgain(const string& filename, const string& treename = "analyzed") 
{
    logger2.setLevel(LogLevel::WARNING); 
    DataReader reader(filename, treename); 

    TH1D* hq = new TH1D("hqlamp", "Charge", 2000, 0, 2000); 
    TH1D* hq2 = new TH1D("hqlamp_sum", "Charge", 500, 0, 2000); 
    
    int theEvent = 0;
    while(reader.nextEvent()){  
        

        auto& maxQ = reader.getAmplitudeMax();
        auto& maxT = reader.getTimeMax();
        auto& padStatus = reader.getPadStatus();
        
        double Q_sum = 0.0;
        for(int k = 0; k < PADS; k++){  
            if(maxQ[k] < 1.0) continue;
            if(padStatus[k] != 1) continue;
            if(padNum(15,24) == k ) continue;
            if(XFrompad(k) > 25 && XFrompad(k) < 36 && YFrompad(k) < 20  && YFrompad(k) > 5) continue;
            if(maxT[k] < 100.0 || maxT[k] > 240.0) continue;
            
            
            hq->Fill(maxQ[k]); 
            
            Q_sum += maxQ[k];
        }
        if(Q_sum > 0.0) hq2->Fill(Q_sum);
        
        theEvent++;
        
    }

    // Histogram styling and drawing

    hq->SetDirectory(gROOT); 
    hq2->SetDirectory(gROOT);
    hq->SetTitle("Charge distribution;Max Amplitude [ADC cts];Counts"); 
    hq2->SetLineColor(kRed);
    
    TCanvas* C = new TCanvas("C", "Drift_time", 800, 600); 
    C->SetFillStyle(4000); 

    hq2->Draw("HIST"); 
    //hq2->Draw("same");
     
    
    //This is to save the histograms in a file
    TFile *ff = TFile::Open("dlcLAMP_histo.root", "RECREATE"); 
    if ( !ff ) {  logger2.error("Cannot open file to save histograms");  return 1;  }
    
    hq->Write();
    hq2->Write();
    ff->Write();
    ff->Close();
    

    return 0; 
}



void subtractBackground(const string& filename)
{
    TFile* file = TFile::Open(filename.c_str(), "READ");
    TFile* file2 = TFile::Open("dlcLAMP_histo_bkg.root", "READ");
    TH1D* bg = (TH1D*)file2->Get("hqlamp_bkg");
    TH1D* h = (TH1D*)file->Get("hqlamp");

    TH1D* bg2 = (TH1D*)file2->Get("hqlamp_sum_bkg");
    TH1D* h2 = (TH1D*)file->Get("hqlamp_sum");
    double timefactor = 7.0;
    bg->Scale(1.0/timefactor);
    bg2->Scale(1.0/timefactor);
    h->Add(bg, -1.0);
    h2->Add(bg2, -1.0);
    TCanvas* C = new TCanvas("C", "Drift_time", 800, 600); 
    C->SetFillStyle(4000); 

    h->Draw("HIST"); 
     
    
    //This is to save the histograms in a file
    TFile *ff = TFile::Open("dlc_sub_histo.root", "RECREATE"); 
    if ( !ff ) {  logger2.error("Cannot open file to save histograms");  return ; }
    
    h->Write();
    h2->Write();
    ff->Write();
    ff->Close();
}