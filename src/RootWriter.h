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
    double data[n::pads][n::samples];  //complete waveforms
    double NaiveMaxAmpl[n::pads];      //amplitude max value for each pad
    double NaiveMaxTime[n::pads];         //sample time of amplitude max value for each pad

public:
    RootWriter(const std::string& filename);
    ~RootWriter();

    void AddEvent(int ev, const double val[n::pads][n::samples]);
    void Close();
};


#endif 