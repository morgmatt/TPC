#ifndef WF_READER
#define WF_READER

#include "GlobalFunctions.hh"

#include <TFile.h>
#include <TTree.h>

using namespace std;

// DATA READER CLASS
class DataReader
{
private:
    TFile* _file;
    TTree* _tree;
    int _evID;
    double _waveform[PADS][SAMPLES];
    double _maxA[PADS];
    int _maxT[PADS];
    Long64_t _currentEntry;
    Long64_t _nEntries;

public:
    DataReader(const string& filename, const string& treename);
    ~DataReader();

    bool getEvent(int ev);
    bool nextEvent();
    double getSample(int pad, int t) const;
    const double (&getWaveforms() const)[PADS][SAMPLES];
    const double (&getAmplitudeMax() const)[PADS];
    const int (&getTimeMax() const)[PADS];
    
};

DataReader::DataReader(const string& filename, const string& treename)
{
    _currentEntry = 0;
    _file = new TFile(filename.c_str(), "READ");
    if(!_file){
        cerr << FAIL << "File not found [" << filename << "] (press a key...)" << ENDC << endl;
        cin.get();
        return;
    }
    _tree = (TTree*)_file->Get(treename.c_str());
    if(!_tree){
        cerr << FAIL2 << "Tree not found [" << treename << "] (press a key...)" << ENDC << endl;
        cin.get();
        return;
    }
    _tree->SetBranchAddress("evID",&_evID);
    _tree->SetBranchAddress("wf",&_waveform);
    _tree->SetBranchAddress("maxA",&_maxA);
    _tree->SetBranchAddress("maxT",&_maxT);

    _nEntries = _tree->GetEntries();

}

DataReader::~DataReader()
{
    _file->Close();
    delete _file;
}

bool DataReader::getEvent(int ev)
{
    if(ev < 0 || ev > _nEntries) return false;
    _currentEntry = ev;
    _tree->GetEntry(_currentEntry);
    return true;
}


bool DataReader::nextEvent()
{
    if (_currentEntry >= _nEntries) return false;
    _tree->GetEntry(_currentEntry++);
    return true;
}

double DataReader::getSample(int pad, int t) const {
    return _waveform[pad][t];
}

const double (&DataReader::getWaveforms() const)[PADS][SAMPLES]
{
    return _waveform;
}

const double (&DataReader::getAmplitudeMax() const)[PADS]
{
    return _maxA;
}

const int (&DataReader::getTimeMax() const)[PADS]
{
    return _maxT;
}


#endif