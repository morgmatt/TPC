#ifndef TPC_ANALYSIS
#define TPC_ANALYSIS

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

class TPCAnalysis
{
private:
    TFile* _file;
    TTree* _tree;
    int _evID;
    int _activePads[geom::nPadx][geom::nPady];
    float _maxAmplitudes[geom::nPadx][geom::nPady];
    float _maxTimes[geom::nPadx][geom::nPady];
    float _integrals[geom::nPadx][geom::nPady];
    
    void ResetOutput();

public:
    TPCAnalysis(const string& filename);
    ~TPCAnalysis();

    void AnalyzeEvent(const short waveforms[geom::nPadx][geom::nPady][n::samples]);
    void WriteOutput();
};







#endif