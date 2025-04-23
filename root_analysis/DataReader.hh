#ifndef WF_READER
#define WF_READER

#include <TFile.h>
#include <TTree.h>
#include <T2KConstants.h>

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

using namespace std;

class DataReader
{
private:
    TFile* _file;
    TTree* _tree;
    int _evID;
    short _waveform[geom::nPadx][geom::nPady][n::samples];
    short _maxA[geom::nPadx][geom::nPady];
    short _maxT[geom::nPadx][geom::nPady];
    Long64_t _currentEntry;
    Long64_t _nEntries;

public:
    DataReader(const string& filename, const string& treename);
    ~DataReader();

    bool nextEvent();
    const short getWaveforms();
};


#endif