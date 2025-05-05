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
    tree->Branch("wf", data, Form("data[%d][%d]/D", n::pads, n::samples));
    tree->Branch("maxA", NaiveMaxAmpl, Form("NaiveMaxAmpl[%d]/D", n::pads));
    tree->Branch("maxT", NaiveMaxTime, Form("NaiveMaxTime[%d]/D", n::pads));
    isOpen = true;
}

RootWriter::~RootWriter()
{
    Close();
}

void RootWriter::AddEvent(int ev, const double val[n::pads][n::samples])
{
    if(!isOpen) return;
    eventID = ev;
    //std::memcpy(data, val, sizeof(data));
    
    //Loop over all pads
    for (int k = 0; k < n::pads; k++){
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