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
    tree->Branch("eventID", &eventID, "eventID/I");
    tree->Branch("waveform", data, Form("data[%d][%d][%d]/S",geom::nPadx,geom::nPady,n::samples));
    
    isOpen = true;
}

RootWriter::~RootWriter()
{
    Close();
}

void RootWriter::AddEvent(int ev, const short val[geom::nPadx][geom::nPady][n::samples])
{
    if(!isOpen) return;
    eventID = ev;
    std::memcpy(data, val, sizeof(data));
    tree->Fill();
}

void RootWriter::Close()
{
    if (isOpen && file)
    {
        file->cd();
        tree->Write();
        file->Close();
        delete file;
        isOpen = false;
    }

}