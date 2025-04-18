#ifndef ROOT_WRITER_H
#define ROOT_WRITER_H

#include <T2KConstants.h>
#include <string>
#include <TFile.h>
#include <TTree.h>

class RootWriter
{
private:
    TFile* file;
    TTree* tree;
    bool isOpen;
    short data[geom::nPadx][geom::nPady][n::samples];
    int eventID;

public:
    RootWriter(const std::string& filename);
    ~RootWriter();

    void AddEvent(int ev, const short val[geom::nPadx][geom::nPady][n::samples]);
    void Close();
};


#endif 