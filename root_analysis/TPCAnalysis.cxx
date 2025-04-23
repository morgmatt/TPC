#include <TPCAnalysis.hh>
#include <algorithm>
#include <math.h>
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
    for (int x = 0; x < geom::nPadx; x++){
        for (int y = 0; y < geom::nPady; y++){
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

void TPCAnalysis::AnalyzeEvent(const short waveforms[geom::nPadx][geom::nPady][n::samples])
{
    ResetOutput();

    for (int x = 0; x < geom::nPadx; x++){
        for (int y = 0; y < geom::nPady; y++){
            const auto& wf = waveforms[x][y];
            _activePads[x][y]=0;
            _integrals[x][y]=0;
            _maxAmplitudes[x][y]=0;
            _maxTimes[x][y]=0;
        }  
    }
    _tree->Fill();

}