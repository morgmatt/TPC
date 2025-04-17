#include "RootWriter.h"
#include <TFile.h>
#include <TTree.h>
#include <iostream>

RootWriter::RootWriter(const std::string& filename)
{
    file = new TFile(filename.c_srt(), "RECREATE");
    if(!file){
        std:cerr << "Error in opening of ROOT file " << filename << std::endl;
        isOpen = false;
        return;
    }

    tree = new TTree("events", "Event data");
    tree->Branch("waveform", data, Form("data[%d][%d][%d]/D",NX,NY,NSAMPLES));
    tree->Branch("eventID", &eventID, "eventID/I");
    isOpen = true;
}

RootWriter::~RootWriter()
{
    Close();
}

void RootWriter::AddEvent()
{



}

void RootWriter::Close()
{


}