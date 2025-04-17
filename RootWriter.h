#ifndef ROOT_WRITER_H
#define ROOT_WRITER_H

#include <string>

constexpr int NX = 30;
constexpr int NY = 16;
constexpr int NSAMPLES = 100;

class RootWriter
{
private:
    TFile* file;
    TTree* tree;
    bool isOpen;
    double data[NX][NY][NSAMPLES];
    int eventID;

public:
    RootWriter(const std::string& filename);
    ~RootWriter();

    void AddEvent(int eventID, const double data[NX][NY][NSAMPLES]);
    void Close();
};


#endif 