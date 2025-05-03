#ifndef TPC_ANALYSIS
#define TPC_ANALYSIS

#include "GlobalFunctions.hh"

#include <algorithm>
#include <math.h>
#include <TFile.h>
#include <TTree.h>

using namespace std;

class TPCAnalysis
{
private:
    TFile* _file;
    TTree* _tree;
    int _evID;
    int _activePads[PADS];
    int _flags[PADS];
    float _baseline[PADS];
    float _maxAmplitudes[PADS];
    float _maxTimes[PADS];
    float _integrals[PADS];
    
    void ResetOutput();

public:
    TPCAnalysis(const string& filename);
    ~TPCAnalysis();

    void IdentifyActivePads(const double waveforms[PADS][SAMPLES]);
    void AnalyzeEvent(const double waveforms[PADS][SAMPLES]);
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
    _tree = (TTree*)_file->Get("analyzed");
    if(_tree) delete _tree;
    _tree = new TTree("analyzed", "Analyzed_Events");
    if(!_tree){
        cerr << FAIL2 << "Problem in creation of TTree (press a key...)" << ENDC << endl;
        cin.get();
        return;
    }

    _tree->Branch("evID", &_evID);
    _tree->Branch("actPad", &_activePads);
    _tree->Branch("flags", &_flags);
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
    _evID = 0;
    for (int k = 0; k < PADS; k++){
        
        _activePads[k]=0;
        _flags[k]=0;
        _baseline[k]=0;
        _integrals[k]=0;
        _maxAmplitudes[k]=0;
        _maxTimes[k]=0; 
    }
}

void TPCAnalysis::WriteOutput()
{
    _file->cd();
    _tree->Write();
}

void TPCAnalysis::IdentifyActivePads(const double waveforms[PADS][SAMPLES])
{
    for (int k = 0; k < PADS; k++){
        double max = 0;
        int max_count = 0;
        for(int s = 0; s < SAMPLES; s++){
            if(waveforms[k][s]>max){
                max=waveforms[k][s];
                max_count=0;
            } 
            else if(waveforms[k][s]==max) max_count++;
        }
        if(max>0) _activePads[k]=1;                          //pad is active
        else if(max_count>2 && max > 4000) _activePads[k]=2; //pad is saturated
        else _activePads[k]=0;                               //pad is inactive
    }
}



void TPCAnalysis::AnalyzeEvent(int ev, const double waveforms[PADS][SAMPLES])
{
    ResetOutput();
    IdentifyActivePads(waveforms);

    _evID = ev;
    vector<double> amp, time, fit_amp, fit_time;

    //function for waveform peak fitting and reconstruction
    TF1* f_bigaus = new TF1("f_bigaus", BiGaus, 0, SAMPLES, 4);
    f_bigaus->SetParameters(100,140,10,10);
    f_bigaus->SetParNames("A", "mu", "sigma_rise", "sigma_fall");

    //pad analysis
    for (int k = 0; k < PADS; k++){
        amp.clear();
        time.clear();
        fit_amp.clear();
        fit_time.clear();

        double max = 0;
        double time_max = 0;

        //Check if the pad is active or saturated
        bool sat;
        if (_activePads[k] == 0) continue; //pad is inactive
        else if (_activePads[k] == 1) sat = false;
        else if (_activePads[k] == 2) sat = true;

        
        //fill amp and time with true samples
        for (int s = 0; s < SAMPLES; s++){
            if(waveforms[k][s]>0){
                amp.push_back(waveforms[k][s]);
                time.push_back(s);
            }
        }        
                
        //find baseline (from first 5 samples?)
        for (int s = 0; s < 5; s++){
            _baseline[k]+=amp[s];
        }
        _baseline[k]/=5;

        //find max amplitude and time
        for (int s = 0; s < amp.size(); s++){
            if(amp[s]>max){
                max=amp[s];
                time_max=time[s];
            }
        }

        FillFitVector(sat, amp, time, fit_amp, fit_time);
        TGraph* g = new TGraph(fit_amp.size(), &fit_time[0], &fit_amp[0]);
        f_bigaus->SetParameters(max, time_max, 10, 10);
        TFitResultPtr res = g->Fit(f_bigaus, "RS");
                
        if(res->IsValid()){
            _maxTimes[k] = f_bigaus->GetParameter(1);
            _maxAmplitudes[k] = f_bigaus->Eval(_maxTimes[k]) - _baseline[k];
        } else {    //naive values if fit was not successful
            _flags[k] = 1; //flag for fit failure
            _maxAmplitudes[k] = max - _baseline[k]; 
            _maxTimes[k] = time_max;
        }

        //find integral

        





        
    }
    _tree->Fill();

}





#endif