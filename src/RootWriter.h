#ifndef ROOT_WRITER_H
#define ROOT_WRITER_H

#include <T2KConstants.h>
#include <string>
#include <TFile.h>
#include <TTree.h>

class RootWriter
{
private:
    TFile* file;                                        //Output file
    TTree* tree;                                        //Output TTree
    bool isOpen;                                        //

    int eventID;                                        //Event number
    short data[geom::nPadx][geom::nPady][n::samples];   //waveforms
    short MaxAmpl[geom::nPadx][geom::nPady];            //amplitude max value for each pad

public:
    RootWriter(const std::string& filename);
    ~RootWriter();

    void AddEvent(int ev, const short val[geom::nPadx][geom::nPady][n::samples]);
    void Close();
};


#endif 