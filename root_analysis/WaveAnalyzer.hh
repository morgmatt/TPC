#ifndef TPC_ANALYSIS
#define TPC_ANALYSIS

#include "ConstantsTPC.hh"
#include "GlobalFunctions.hh"

#include <algorithm>
#include <math.h>
#include <TFile.h>
#include <TTree.h>

using namespace std;

// ------------------------------------------------------------------------------------ //
//Fill vector for peak fitting of a waveform
void FillFitVector(bool sat, vector<double>& amp, vector<double>& time, vector<double>& fit_amp, vector<double>& fit_time)
{
    //find the maximum amplitude and time
    auto max = max_element(amp.begin(), amp.end());
    double max_value = *max;
    auto max_index = distance(amp.begin(), max);
    double max_time = time[max_index];

    if(sat){
        //find the saturated region
        int start = max_index;
        int end = max_index;
        while(start - 1 >= 0 && abs(amp[start] - max_value) <= 1){
            start--;
        }
        while(end + 1 < amp.size() && abs(amp[end] - max_value) <= 1){
            end++;
        }
        //fill the fit vectors
        for(int i = start - 10; i < start; ++i){
            if(i<0 || i>= amp.size()) continue;
            fit_amp.push_back(amp[i]);
            fit_time.push_back(time[i]);
        }
        for(int i = end + 1; i <= end + 10; ++i){
            if(i<0 || i>= amp.size()) continue;
            fit_amp.push_back(amp[i]);
            fit_time.push_back(time[i]);
        }

    } 
    else{
        //fill the fit vectors
        for(int i = max_index - 10; i < max_index + 10; i++){
            if(i<0 || i>=amp.size()) continue;
            fit_amp.push_back(amp[i]);
            fit_time.push_back(time[i]);
        }
    }


}

// ------------------------------------------------------------------------------------ //
// CLASS FOR WAVEFORM ANALYSIS
class WaveAnalyzer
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
    WaveAnalyzer(const string& filename);
    ~WaveAnalyzer();

    void IdentifyPadStatus(const double waveforms[PADS][SAMPLES]);
    void AnalyzeEvent(int ev, const double waveforms[PADS][SAMPLES], bool fit = false);
    void WriteOutput();
};

WaveAnalyzer::WaveAnalyzer(const string& filename)
{
    _file = new TFile(filename.c_str(), "RECREATE");
    if(!_file){
        cerr << FAIL << "File not found [" << filename << "] (press a key...)" << ENDC << endl;
        cin.get();
        return;
    }
    //_tree = (TTree*)_file->Get("analyzed");
    //if(_tree) delete _tree;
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
    
    cout << "Created tree [" << _tree->GetName() << "] in file [" << filename << "]" << endl;
}

WaveAnalyzer::~WaveAnalyzer()
{
    _file->Close();
    delete _file;
}

void WaveAnalyzer::ResetOutput()
{
    _evID = 0;
    for (int k = 0; k < PADS; k++){
        
        _padStatus[k]=0;
        _flags[k]=0;
        _baseline[k][0]=0;
        _baseline[k][1]=0;
        _integrals[k]=0;
        _maxAmplitudes[k]=0;
        _maxTimes[k]=0; 
    }
}

void WaveAnalyzer::WriteOutput()
{
    _file->cd();
    _tree->Write("",TObject::kOverwrite);

}

void WaveAnalyzer::IdentifyPadStatus(const double waveforms[PADS][SAMPLES])
{
    int margin_max_position = 3;
    double threshold_amplitude = 20;
    double threshold_saturation = 3900;
    
    vector<double> valid_amp;

    //loop over the pads
    for (int k = 0; k < PADS; k++){
        
        valid_amp.clear();
        for(int s = 0; s < SAMPLES; s++){
            //Fill the valid_amp with all non-zero samples
            if(waveforms[k][s]>0){
                valid_amp.push_back(waveforms[k][s]);
            }
        }
        //check directly the activity of the pad
        if(valid_amp.size() < 5){
            _padStatus[k] = 0;                               
            continue;
        } 
        
        //Now we check the goodness of the waveform shape 
        bool is_saturated = false;
        bool is_noisy = false;

        auto max_it = max_element(valid_amp.begin(), valid_amp.end());
        double max_value = *max_it;
        auto max_index = distance(valid_amp.begin(), max_it);
        auto min_it = min_element(valid_amp.begin(), valid_amp.end());
        double min_value = *min_it;

        int saturation_count = 0;
        for (size_t s = 1; s < valid_amp.size(); s++){
            if(abs(valid_amp[s] - max_value) < 1) saturation_count++;
        }

        if(saturation_count > 3 && saturation_count < 100 && max_value > threshold_saturation) is_saturated = true;
        if(saturation_count >= 100) is_noisy = true;
        if(max_value - min_value < threshold_amplitude) is_noisy = true;
        if(max_index < margin_max_position || max_index > valid_amp.size() - margin_max_position) is_noisy = true;

        if(is_noisy){
            _padStatus[k] = 4;      //pad is noisy
            continue;
        } else if(is_saturated){
            _padStatus[k] = 2;      //pad has good signal, but it is saturated
            continue;
        } else {
            _padStatus[k] = 1;      //pad has a good signal
        }
    }
}



void WaveAnalyzer::AnalyzeEvent(int ev, const double waveforms[PADS][SAMPLES], bool fit = false)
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
        //find naive values for max amplitude, time, baseline and integral
        max = *max_element(amp.begin(), amp.end());
        time_max = time[distance(amp.begin(), max_element(amp.begin(), amp.end()))];

        _baseline[k][1] = (amp[0] - amp.back()) / (time[0] - time.back());      //slope
        _baseline[k][0] = amp[0] - _baseline[k][1] * time[0];                   //offset
        _maxAmplitudes[k] = max - _baseline[k][0] - _baseline[k][1] * time_max; //amplitude w/o bg 
        _maxTimes[k] = time_max;                                                //time of max

        //integral with trapezoid method
        for (size_t s = 1; s < time.size(); s++){
            double dt = time[s] - time[s-1];
            double amp_s = amp[s] - _baseline[k][0] - _baseline[k][1] * time[s];
            double amp_s_1 = amp[s-1] - _baseline[k][0] - _baseline[k][1] * time[s-1];
            integral += 1/2 * dt * (amp_s + amp_s_1);
        }
        _integrals[k] = integral;
        if(!fit) continue; //skip the fit if not needed


        //IN CASE OF GOOD SIGNAL, FIT THE WAVEFORM
        if(_padStatus[k] == 4) continue; //pad is noisy, we skip the fit directly
        FillFitVector(sat, amp, time, fit_amp, fit_time);
        TGraph* g = new TGraph(fit_amp.size(), &fit_time[0], &fit_amp[0]);
        f_bigaus->SetParameters(max, time_max, 10, 10);
        f_bigaus->SetParLimits(0, 1, 100000);
        f_bigaus->SetParLimits(1, time_max-5, time_max+5);
        f_bigaus->SetParLimits(2, 0.1, 100);
        f_bigaus->SetParLimits(3, 0.1, 100);
        TFitResultPtr res = g->Fit(f_bigaus, "QRS");
        
        //check if fit was successful
        if(res && res->IsValid()){
            double chi2 = res->Chi2();
            int ndf = res->Ndf();
            if(ndf > 0){
                double prob = TMath::Prob(chi2, ndf);
                if(prob > 1.e-08) _flags[k] = 0;        //flag = 0 for good fit
                else _flags[k] = 1;                     //flag = 1 for bad / suspect fit --> maybe useful to check for noisy pads
            }
            else _flags[k] = 1;
        }
        else _flags[k] = 2;                             //flag = 2 for unsuccessful / no fit


        //fill in the baseline, max ampl and time, integral for good fit
        if(_flags[k] == 0){

            _baseline[k][0] = f_bigaus->GetParameter(4);
            _baseline[k][1] = f_bigaus->GetParameter(5);

            //NB: the timing of the signal here is stored as the time of the max...
            //We can implement a cfd algorithm if we need a more solid approach
            _maxTimes[k] = f_bigaus->GetParameter(1);
            _maxAmplitudes[k] = f_bigaus->Eval(_maxTimes[k]) - _baseline[k][0] - _baseline[k][1] * _maxTimes[k];

            f_bckg->SetParameters(_baseline[k][0], _baseline[k][1]);
            _integrals[k] = f_bigaus->Integral(time[0], time.back()) - f_bckg->Integral(time[0], time.back());
            
        } 
        
    }
    _tree->Fill();
    delete f_bigaus;
    delete f_bckg;
    
}





#endif