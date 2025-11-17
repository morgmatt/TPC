#include "HEADERS/service_headers.hh"
#include "HEADERS/plotting_headers.hh"

int DriftVelocity(const string& filename, const string& treename = "analyzed"){
    SET_LOG_LEVEL(LogLevel::INFO);
    DataReader reader(filename, treename);
    
    TH1D* ht = new TH1D("ht_1_5kV", "Drift Time", SAMPLES, 0, SAMPLES*SAMPLING_TIME/1000);
    TH1D* ht_anode = new TH1D("h_anode_1_5kV", "Anode Time", SAMPLES, 0, SAMPLES*SAMPLING_TIME/1000);
    TH1D* ht_cathode = new TH1D("h_cathode_1_5kV", "Cathode Time", SAMPLES, 0, SAMPLES*SAMPLING_TIME/1000);

    int theEvent = 0;
    while(reader.nextEvent()){

        //Keep only events with a single good track
        if(reader.getEventType() != 2 && reader.getEventType() != 4) continue; 
        
        LOG_HEADER("Analyzing event " + to_string(theEvent) + " of type " + to_string(reader.getEventType()));

        // Cluster Mapping
        auto& maxT = reader.getTimeMax();
        map<int, vector<int>> clust_to_indices;
        vector<int> bad_clusters;

        LOG_INFO("Initializing map clusterID to Pad indices and selecting good clusters");
        auto& clustID = reader.getClusters(); 
        for(int k = 0; k < PADS; ++k){
            int id = clustID[k];
            if(id < 1) continue; //if the pad is not in a cluster, skip it
            clust_to_indices[id].push_back(k); 
        }

        // Bad Cluster Identification (those that hit the top of the chamber) [bad only regarding our interest in this driftVelocity function!]
        for(const auto& [cl_id, indices] : clust_to_indices){
            LOG_DEBUG("> Added clusterID " + to_string(cl_id) + " to the map");
            for(int idx : indices){
                if(YFrompad(idx)>=30) { // if the pad in the cluster is at the top of the chamber
                    bad_clusters.push_back(cl_id); // add the clusterID to the list of bad clusters
                    LOG_DEBUG("> clusterID " + to_string(cl_id) + " hits the top of the chamber: removed");
                    break;
                }
            }
        }

        // Finding Anode/Cathode Times
        LOG_INFO("Finding time of cathode or anode for good clusters");
        // For each good cluster (those that hit either the  anode or the cathode, but not the top of the chamber)
        for(const auto& [cl_id, indices] : clust_to_indices){ 
            if(count(bad_clusters.begin(), bad_clusters.end(), cl_id) > 0) continue;

            LOG_DEBUG("> Analyzing cluster " + to_string(cl_id));
            int min_ypad = 32;
            int max_ypad = 0; 
            for(int idx : indices){
                // Find the maximum and minimum y coordinates of the pads in the cluster
                // which (since good cluster selection) will be at the anode or at the cathode
                if(YFrompad(idx)> max_ypad) max_ypad = YFrompad(idx);
                if(YFrompad(idx)< min_ypad) min_ypad = YFrompad(idx);
            }

            LOG_DEBUG("> Maximum y reached " + to_string(max_ypad));
            LOG_DEBUG("> Minimum y reached " + to_string(min_ypad));
            if(min_ypad == 0) continue;

            double t_miny = 510., t_maxy = 510.;

            for(int idx : indices){
                // For those max and min y-positions (cathode or anode each), find the earliest time of each
                // since the earliest time will always be that of the anode [our signla is from electrons that by nature travel from cathode to anode, so anode drift time will be minimal since there is no much to drift (travel)]
                if(YFrompad(idx) == min_ypad && maxT[idx] < t_miny) t_miny = maxT[idx]; 
                if(YFrompad(idx) == max_ypad && maxT[idx] < t_maxy) t_maxy = maxT[idx]; 
            }
            LOG_DEBUG("> Time of y_max is " + to_string(t_maxy));
            LOG_DEBUG("> Time of y_min is " + to_string(t_miny));
            if(t_miny < t_maxy){
                ht_cathode->Fill(TimeFromSample(t_maxy) / 1000.0); // the larger times corresponds to the drifting from cathode time
                LOG_INFO("Adding to cathode times the value t = " + to_string(t_maxy));
            } 
            else{
                ht_anode->Fill(TimeFromSample(t_maxy) / 1000.0); // the smaller time corresponds to the drifting from anode time
                LOG_INFO("Adding to anode times the value t = " + to_string(t_maxy));
            } 
        }
        
        // Fill all drift times in the main drift time histogram
        for(int k = 0; k < PADS; k++){ 
            if(clustID[k] > 0){ //If active and in a track
                ht->Fill(TimeFromSample(maxT[k]) / 1000.0);
            }
        }

        LOG_INFO("END of event " + to_string(theEvent));
        theEvent++;
        //if(theEvent == 10) break;
    }

    ht_cathode->Rebin(2);
    ht_anode->Rebin(2);
    // Plot
    PlotMaker plotter;
    plotter.SetCanvasSize(800, 600);
    plotter.SetLegendPosition(0.6, 0.6, 0.9, 0.9);
    plotter.SetLogScale(false, false);
    plotter.AddCustomLegendHeader("#bf{Drift velocity scan}");
    plotter.AddCustomLegendHeader("#bf{Data:} cosmic muons");
    plotter.AddCustomLegendHeader("VHV = 5 kV");
  

    plotter.SetAxisLimits(3.5, 10, 0, 200);
    plotter.AddHistogram(ht_cathode, "t_{cathode}", kRed, 20, "HIST");
    plotter.AddHistogram(ht_anode, "t_{anode}", kGreen+3, 20, "HIST");
    plotter.AddVerticalLine(4.105, "Expected t_{drift}", kBlack, 2, 2);
    plotter.AddVerticalLine(7.135, "Expected t_{drift}", kBlack, 2, 2);
    plotter.CreatePlot("time t (#mus)", "Events / 0.04 #mus");
    plotter.Draw();
    plotter.SavePlot("PLOTS/drift_velocity/time_histograms.pdf");
    plotter.Clear();

    /* //This is to save the histograms in a file
    TFile *ff = TFile::Open("v_drift_histo.root", "UPDATE");
    if ( !ff ) {  LOG_ERROR("Cannot open file to save histograms");  return 1;  }
    ht->Write();
    ht_anode->Write();
    ht_cathode->Write();

    ff->Write();
    ff->Close();
    */
    SET_LOG_LEVEL(LogLevel::INFO);
    return 0;
}


int DLCgain(const string& filename, const string& treename = "analyzed") {
    SET_LOG_LEVEL(LogLevel::INFO);  
    DataReader reader(filename, treename);

    TH1D* hq = new TH1D("hq_340V", "Charge", 2000, 0, 2000); 
    TH1D* hq2 = new TH1D("hq_prim_340V", "Charge", 2000, 0, 2000);
    
    int theEvent = 0;
    while(reader.nextEvent()){  
        if(reader.getEventType() < 2) continue; //Skip events that do not contain tracks

        auto& maxQ = reader.getAmplitudeMax();
        auto& maxT = reader.getTimeMax();

        //Naive histogram filling
        for(int k = 0; k < PADS; k++){  
            if(reader.getClusters()[k] >= 10){ //If active pad and in a good track (/cluster)
                hq->Fill(maxQ[k]); // Fills the histogram with the maximum amplitude (charge) of the pad 
            }
        // it can include multiple in the same cluster and row (possibly also including noise)
        }

        // Filling other histogram with only primary pad charges
        map<int, vector<int>> clust_to_indices; 
        LOG_INFO("Initializing map clusterID to Pad indices and selecting good clusters");
        auto& clustID = reader.getClusters();
        for(int k = 0; k < PADS; ++k){
            int id = clustID[k];
            if(id < 10) continue;
            clust_to_indices[id].push_back(k);
        }

        for(const auto& [cl_id, indices] : clust_to_indices){ 
            LOG_DEBUG("> Added clusterID " + to_string(cl_id) + " to the map");
            for(int y = 0;  y < NPAD_Y; ++y){ 
                double min_time = 510.0;
                int good_idx = 0;
                bool found = false;
                // Find the pad with the minimum time (earliest signal, first arrival of electrons) since later signals could be due to (charge cloud) diffusion, noise or secondary effects such as electronics response.
                for(int idx : indices){
                    if((YFrompad(idx) == y) && (maxT[idx] < min_time)){ // if the pad is in the current y-row and has the minimum time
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

    // Plot
    PlotMaker plotter;
    plotter.SetCanvasSize(800, 600);
    plotter.SetLegendPosition(0.55, 0.7, 0.85, 0.9);
    plotter.SetLogScale(false, false);

    plotter.SetAxisLimits(0, 1600, -999, -999);
    plotter.AddHistogram(hq2, "primary charge", kRed, 20, "PE1");
    //plotter.AddHistogram(ht_anode, "t_{anode}", kGreen+3, 20, "HIST");
    plotter.CreatePlot("charge (a.u.)", "Events");
    plotter.Draw();
    plotter.SavePlot("PLOTS/dlc/charge_histogram.pdf");
    plotter.Clear();
     
    
    //This is to save the histograms in a file
    TFile *ff = TFile::Open("dlc_histo.root", "UPDATE");
    if ( !ff ) {  LOG_ERROR("Cannot open file to save histograms");  return 1;  }
    
    hq->Write();
    hq2->Write();
    ff->Write();
    ff->Close();
    SET_LOG_LEVEL(LogLevel::INFO);

    return 0;
}



int LampDLCgain(const string& filename, const string& treename = "analyzed") {
    SET_LOG_LEVEL(LogLevel::WARNING); 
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

    // Plot
    PlotMaker plotter;
    plotter.SetCanvasSize(800, 600);
    plotter.SetLegendPosition(0.55, 0.7, 0.85, 0.9);
    plotter.SetLogScale(false, false);

    plotter.SetAxisLimits(0, 1600, -999, -999);
    plotter.AddHistogram(hq2, "primary charge", kRed, 20, "PE1");
    //plotter.AddHistogram(ht_anode, "t_{anode}", kGreen+3, 20, "HIST");
    plotter.CreatePlot("charge (a.u.)", "Events");
    plotter.Draw();
    plotter.SavePlot("PLOTS/dlc/charge_histogram.pdf");
    plotter.Clear();
     
    
    //This is to save the histograms in a file
    TFile *ff = TFile::Open("dlcLAMP_histo.root", "RECREATE"); 
    if ( !ff ) {  LOG_ERROR("Cannot open file to save histograms");  return 1;  }
    
    hq->Write();
    hq2->Write();
    ff->Write();
    ff->Close();
    SET_LOG_LEVEL(LogLevel::INFO);

    return 0; 
}
