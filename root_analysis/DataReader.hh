#ifndef WF_READER
#define WF_READER

#include <TFile.h>
#include <TTree.h>

#define	   HEADER 	"\033[95m"
#define    OKBLUE 	"\033[94m"
#define    OKBLUE2 	"\033[1;34m"
#define    OKCYAN 	"\033[96m"
#define    OKGREEN 	"\033[92m"
#define    OKGREEN2 	"\033[1;32m"
#define    WARNING 	"\033[93m"
#define    FAIL 		"\033[91m"
#define    FAIL2 		"\033[1;31m"
#define    ENDC 		"\033[0m"
#define    BOLD 		"\033[1m"
#define    DARK 		"\033[1;30m"
#define    UNDERLINE "\033[4m"

constexpr int NPAD_X = 36;
constexpr int NPAD_Y = 32;
constexpr int SAMPLES = 510;
constexpr int PADS = NPAD_X * NPAD_Y;

using namespace std;

//USEFUL FUNCTIONS FOR PAD NUMBERS AND ARRAY CONVERSION
int padNum(int i, int j)
{
    return(j * NPAD_X + i);
}

int iFrompad(int padnum)
{
    return(padnum % NPAD_X);
}

int jFrompad(int padnum)
{
    return(padnum / NPAD_X);
}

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