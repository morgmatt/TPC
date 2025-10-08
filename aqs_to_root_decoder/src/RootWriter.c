#include "RootWriter.h"
#include <T2KConstants.h>
#include <TFile.h>
#include <TTree.h>
#include <iostream>

RootWriter::RootWriter(const std::string& filename)
{
    file = new TFile(filename.c_str(), "RECREATE", "", 4);
    if(!file){
        std::cerr << "Error in opening of ROOT file " << filename << std::endl;
        isOpen = false;
        return;
    }
    
    tree = new TTree("events", "Event data");
    tree->Branch("evID", &eventID, "eventID/I");
    tree->Branch("wf", &data, Form("data[%d][%d]/D", n::pads, n::samples));
    tree->Branch("maxA", &NaiveMaxAmpl, Form("NaiveMaxAmpl[%d]/D", n::pads));
    tree->Branch("maxT", &NaiveMaxTime, Form("NaiveMaxTime[%d]/D", n::pads));
    tree->Branch("padStatus", &PadStatus, Form("activePads[%d]/I", n::pads));
    isOpen = true;
}

RootWriter::~RootWriter()
{
    Close();
}

void RootWriter::ResetOutput()
{
    eventID = 0;
    for (int k = 0; k < n::pads; k++){
        PadStatus[k]=0;
        NaiveMaxAmpl[k]=0;
        NaiveMaxTime[k]=0; 
    }
}


void RootWriter::AddEvent(int ev, const double val[n::pads][n::samples])
{
    if(!isOpen) return;
    ResetOutput();

    eventID = ev;
    IdentifyPadStatus(val);
    
    //Loop over all pads
    for (int k = 0; k < n::pads; k++){

        if(PadStatus[k] == 0 || PadStatus[k] == 4) continue;
        
        double max = 0;
        double time_max = 0;
        for (int i = 0; i < n::samples; i++){
            data[k][i]=val[k][i];

            if(val[k][i] > max){
                max=val[k][i];
                time_max = i;
            }
        }

        NaiveMaxAmpl[k]=max;
        NaiveMaxTime[k]=time_max;
        
    }
    tree->Fill();
}

void RootWriter::IdentifyPadStatus(const double waveforms[n::pads][n::samples])
{
    int margin_max_position = 3;
    double threshold_amplitude = 10;
    double threshold_saturation = 4000;
    
    vector<double> valid_amp;

    //loop over the pads
    for (int k = 0; k < n::pads; k++){
        
        valid_amp.clear();
        for(int s = 0; s < n::samples; s++){
            //Fill the valid_amp with all non-zero samples
            if(waveforms[k][s]>0){
                valid_amp.push_back(waveforms[k][s]);
            }
        }
        //check directly the activity of the pad
        if(valid_amp.size() < 5){
            PadStatus[k] = 0;                               
            continue;
        } 
        
        //Now we check the goodness of the waveform shape 
        bool is_saturated = false;
        bool is_noisy = false;

        auto max_it = max_element(valid_amp.begin(), valid_amp.end());
        double max_value = *max_it;
        auto max_index = distance(valid_amp.begin(), max_it);
        auto min_it = min_element(valid_amp.begin(), valid_amp.end());
        double min_value = *min_it;

        int saturation_count = 0;
        for (size_t s = 1; s < valid_amp.size(); s++){
            if(abs(valid_amp[s] - max_value) < 1) saturation_count++;
        }

        if(saturation_count > 3 && saturation_count < 400 && max_value > threshold_saturation) is_saturated = true;
        if(saturation_count >= 400) is_noisy = true;
        if(max_value - min_value < threshold_amplitude) is_noisy = true;
        if(max_index < margin_max_position || max_index > valid_amp.size() - margin_max_position) is_noisy = true;

        if(is_noisy){
            PadStatus[k] = 4;      //pad is noisy
            continue;
        } else if(is_saturated){
            PadStatus[k] = 2;      //pad has good signal, but it is saturated
            continue;
        } else {
            PadStatus[k] = 1;      //pad has a good signal
        }
    }
}

void RootWriter::Close()
{
    if (isOpen && file)
    {
        file->cd();
        tree->Write("",TObject::kOverwrite);
        file->Close();
        delete file;
        isOpen = false;
    }

}