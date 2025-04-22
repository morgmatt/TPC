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
    tree->Branch("wf", data, Form("data[%d][%d][%d]/S", geom::nPadx, geom::nPady, n::samples));
    tree->Branch("maxA", NaiveMaxAmpl, Form("NaiveMaxAmpl[%d][%d]/S", geom::nPadx, geom::nPady));
    tree->Branch("maxT", NaiveMaxTime, Form("NaiveMaxTime[%d][%d]/S", geom::nPadx, geom::nPady));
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
    
    //Loop over all pads
    for (int x = 0; x < geom::nPadx; x++){
        for (int y = 0; y < geom::nPady; y++){
            short max = 0;
            short time_max = 0;
            for (int i = 0; i < n::samples; i++){
                if(val[x][y][i] > max){
                    max=val[x][y][i];
                    time_max = i;
                }
            }
            NaiveMaxAmpl[x][y]=max;
            NaiveMaxTime[x][y]=time_max;
        }  
    }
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