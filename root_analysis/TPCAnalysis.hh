#ifndef TPC_ANALYSIS
#define TPC_ANALYSIS

#include <algorithm>
#include <math.h>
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

using namespace std;

class TPCAnalysis
{
private:
    TFile* _file;
    TTree* _tree;
    int _evID;
    int _activePads[NPAD_X][NPAD_Y];
    float _baseline[NPAD_X][NPAD_Y];
    float _maxAmplitudes[NPAD_X][NPAD_Y];
    float _maxTimes[NPAD_X][NPAD_Y];
    float _integrals[NPAD_X][NPAD_Y];
    
    void ResetOutput();

public:
    TPCAnalysis(const string& filename);
    ~TPCAnalysis();

    void AnalyzeEvent(const int waveforms[NPAD_X][NPAD_Y][SAMPLES]);
    void WriteOutput();
};

TPCAnalysis::TPCAnalysis(const string& filename)
{
    _file = new TFile(filename.c_str(), "WRITE");
    if(!_file){
        cerr << FAIL << "File not found [" << filename << "] (press a key...)" << ENDC << endl;
        cin.get();
        return;
    }
    _tree = new TTree("analyzed", "Analyzed_Events");
    if(!_tree){
        cerr << FAIL2 << "Problem in creation of TTree (press a key...)" << ENDC << endl;
        cin.get();
        return;
    }

    _tree->Branch("evID", &_evID);
    _tree->Branch("actPad", &_activePads);
    _tree->Branch("baseline", &_baseline);
    _tree->Branch("maxA", &_maxAmplitudes);
    _tree->Branch("maxT", &_maxTimes);
    _tree->Branch("maxT", &_integrals);
}

TPCAnalysis::~TPCAnalysis()
{
    _file->Close();
    delete _file;
}

void TPCAnalysis::ResetOutput()
{
    for (int x = 0; x < NPAD_X; x++){
        for (int y = 0; y < NPAD_Y; y++){
            _activePads[x][y]=0;
            _integrals[x][y]=0;
            _maxAmplitudes[x][y]=0;
            _maxTimes[x][y]=0;
        }  
    }

}

void TPCAnalysis::WriteOutput()
{
    _file->cd();
    _tree->Write();
}

void TPCAnalysis::AnalyzeEvent(const int waveforms[NPAD_X][NPAD_Y][SAMPLES])
{
    ResetOutput();

    for (int x = 0; x < NPAD_X; x++){
        for (int y = 0; y < NPAD_Y; y++){
            const auto& wf = waveforms[x][y];
            _activePads[x][y]=0;
            _integrals[x][y]=0;
            _maxAmplitudes[x][y]=0;
            _maxTimes[x][y]=0;
        }  
    }
    _tree->Fill();

}





#endif