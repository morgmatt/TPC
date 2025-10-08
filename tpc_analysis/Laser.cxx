#include "ConstantsTPC.hh"
#include "DataReader.hh"
#include "Log.hh"

using namespace std;
Logger laser_log(LogLevel::INFO);

void AnalyzeLaserResolution()
{
    vector<double> y_laser_pos = {0.0, 0.5, 1.0, 1.5, 2.0, 2.5, 3.0, 3.5, 4.0, 5.0, 6.0, 7.0};
    vector<int> y_laser_pos_1 = {0, 0, 1, 1, 2, 2, 3, 3, 4, 5, 6, 7};
    vector<int> y_laser_pos_2 = {0, 5, 0, 5, 0, 5, 0, 5, 0, 0, 0, 0};
    vector<double> mean_n_active_pads;
    vector<double> n_good_events;
    vector<double> mean_amplitudes;

    int laser_row = 11; // row of the laser in the TPC
    int x_pad_thr = 25; // analysis is capped at x_pad 25, to avoid the alpha zone
    int good_event_threshold = 12; // minimum number of active pads to consider the event good
    
    laser_log.header("Analyzing laser files for resolution study");

    for(size_t i = 0; i< y_laser_pos.size(); ++i){
        string filename ="analyzed_laser/laser-y" + to_string(y_laser_pos_1[i]) + "-" + to_string(y_laser_pos_2[i]) + ".root"; 
        DataReader reader(filename, "analyzed");
        int good_events = 0;
        int total_active_pads = 0;
        double sum_amplitude = 0.0;
        int n_events = 0; // total number of events processed

        while(reader.nextEvent()){
            ++n_events;
            //if(reader.getEventType() != 1) continue; // skip non laser events
            //auto& padStatus = reader.getPadStatus();
            auto& amplitudes = reader.getAmplitudeMax();
            int n_active_pads = 0;
            
            for(int x = 0; x < x_pad_thr; ++x){
                int k = padNum(x, laser_row);
                if(amplitudes[k] != 0){ // pad is active
                    ++n_active_pads;
                    sum_amplitude += amplitudes[k];
                }
            }

            if(n_active_pads >= good_event_threshold) ++good_events;
            total_active_pads += n_active_pads;
        }

        if(total_active_pads > 0){
            mean_n_active_pads.push_back(total_active_pads / (double)n_events);
            n_good_events.push_back(good_events / (double)n_events);
            mean_amplitudes.push_back(sum_amplitude / total_active_pads);
        } else {
            mean_n_active_pads.push_back(0.0);
            n_good_events.push_back(0.0);
            mean_amplitudes.push_back(0.0);
        }
        
    }
    // Plotting the results
    TCanvas* c0 = new TCanvas("c0", "Mean n of active pads vs laser position", 800, 600);
    c0->cd();
    TGraph* g1 = new TGraph(y_laser_pos.size(), &y_laser_pos[0], &mean_n_active_pads[0]);
    g1->SetTitle("Mean n of active pads vs y_{laser}; y_{laser} [mm]; n_{active}");
    g1->SetMarkerStyle(20);
    g1->Draw("APL");
    
    TCanvas* c1 = new TCanvas("c1", "good/total events vs laser position", 800, 600);
    c1->cd();
    TGraph* g2 = new TGraph(y_laser_pos.size(), &y_laser_pos[0], &n_good_events[0]);
    g2->SetTitle("ratio good/total events vs y_{laser}; y_{laser} [mm]; r_{events}");
    g2->SetMarkerStyle(20);
    g2->Draw("APL");

    TCanvas* c2 = new TCanvas("c2", "Mean amplitude vs laser position", 800, 600);
    c2->cd();
    TGraph* g3 = new TGraph(y_laser_pos.size(), &y_laser_pos[0], &mean_amplitudes[0]);
    g3->SetTitle("Mean amplitude vs y_{laser}; y_{laser} [mm]; amplitude [ua]");
    g3->SetMarkerStyle(20);
    g3->Draw("APL");
    
    //This is to save the histograms in a file
    TFile *ff = TFile::Open("laser_canvas.root", "RECREATE"); 
    if ( !ff ) {  laser_log.error("Cannot open file to save histograms");  return ;  }
    
    c0->Write();
    c1->Write();
    c2->Write();
    ff->Write();
    ff->Close();

}