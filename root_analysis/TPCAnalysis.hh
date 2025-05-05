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
    int _padStatus[PADS];
    int _flags[PADS];
    double _baseline[PADS][2];
    double _maxAmplitudes[PADS];
    double _maxTimes[PADS];
    double _integrals[PADS];
    
    void ResetOutput();

public:
    TPCAnalysis(const string& filename);
    ~TPCAnalysis();

    void IdentifyPadStatus(const double waveforms[PADS][SAMPLES]);
    void AnalyzeEvent(int ev, const double waveforms[PADS][SAMPLES]);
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

    _tree->Branch("evID", &_evID, "evID/I");
    _tree->Branch("padStatus", &_padStatus, Form("activePads[%d]/I", PADS));
    _tree->Branch("flags", &_flags, Form("flags[%d]/I", PADS));
    _tree->Branch("baseline", &_baseline, Form("baseline[%d][2]/D", PADS));
    _tree->Branch("maxA", &_maxAmplitudes, Form("maxA[%d]/D", PADS));
    _tree->Branch("maxT", &_maxTimes, Form("maxT[%d]/D", PADS));
    _tree->Branch("integral", &_integrals, Form("integrals[%d]/D", PADS));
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
        
        _padStatus[k]=0;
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

void TPCAnalysis::IdentifyPadStatus(const double waveforms[PADS][SAMPLES])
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
        if(max>0) _padStatus[k]=1;                          //pad is active
        else if(max_count>2 && max > 4000) _padStatus[k]=2; //pad is saturated
        else _padStatus[k]=0;                               //pad is inactive
    }
}



void TPCAnalysis::AnalyzeEvent(int ev, const double waveforms[PADS][SAMPLES])
{
    ResetOutput();
    IdentifyPadStatus(waveforms);

    _evID = ev;
    vector<double> amp, time, fit_amp, fit_time;

    //function for waveform peak fitting and reconstruction
    TF1* f_bigaus = new TF1("f_bigaus", BiGaus, 0, SAMPLES, 6);
    TF1* f_bckg = new TF1("f_bckg", "pol1", 0, SAMPLES);
    f_bigaus->SetParameters(100,140,10,10, 200, 0);
    f_bigaus->SetParNames("A", "mu", "sigma_rise", "sigma_fall", "offset", "slope");
    f_bckg->SetParameters(200, 0);
    f_bckg->SetParNames("offset", "slope");

    //pad analysis
    for (int k = 0; k < PADS; k++){
        amp.clear();
        time.clear();
        fit_amp.clear();
        fit_time.clear();

        double max = 0;
        double time_max = 0;
        double integral = 0;

        //Check if the pad is active or saturated
        bool sat;
        if (_padStatus[k] == 0) continue; //pad is inactive
        else if (_padStatus[k] == 1) sat = false;
        else if (_padStatus[k] == 2) sat = true;

        
        //fill amp and time with true samples
        for (int s = 0; s < SAMPLES; s++){
            if(waveforms[k][s]>0){
                amp.push_back(waveforms[k][s]);
                time.push_back(s);
            }
        }        
                
        //find baseline naive (from first and last sample, not very good)
        _baseline[k][1] = (amp[0] - amp[-1]) / (time[0] - time[-1]); //slope
        _baseline[k][0] = amp[0] - _baseline[k][1] * time[0]; //offset

        //find max amplitude and time
        for (size_t s = 0; s < amp.size(); s++){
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
            _baseline[k][0] = f_bigaus->GetParameter(4);
            _baseline[k][1] = f_bigaus->GetParameter(5);
            _maxTimes[k] = f_bigaus->GetParameter(1);
            _maxAmplitudes[k] = f_bigaus->Eval(_maxTimes[k]) - _baseline[k][0] - _baseline[k][1] * _maxTimes[k];

        } else {    //naive values if fit was not successful
            _flags[k] += 1; //flag for fit failure
            _maxAmplitudes[k] = max - _baseline[k][0] - _baseline[k][1] * time_max;; 
            _maxTimes[k] = time_max;
        }

        //find integral: use fit function if present, otherwise trapezoidal rule
        if(res->IsValid()){
            f_bckg->SetParameters(_baseline[k][0], _baseline[k][1]);
            _integrals[k] = f_bigaus->Integral(time[0], time[-1]) - f_bckg->Integral(time[0], time[-1]);
        } else {
            for (size_t s = 1; s < time.size(); s++){
                double dt = time[s] - time[s-1];
                integral += 1/2 * dt * (amp[s] + amp[s-1]);
            }
            _integrals[k] = integral;
        }  
    }
    _tree->Fill();

}





#endif