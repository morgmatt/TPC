#include "DataReader.hh"
#include "TPCAnalysis.hh"

int AnalyzeFile(const string& filename, const string& treename = "events")
{
    DataReader reader(filename, treename);
    TPCAnalysis analyzer("analyzed.root");
    int theEvent = 0;
    while (reader.nextEvent()) {
        reader.getEvent(theEvent);
        auto& wf = reader.getWaveforms();
        analyzer.AnalyzeEvent(theEvent, wf);
        //if(theEvent == 9) break;
        ++theEvent;
    }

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
