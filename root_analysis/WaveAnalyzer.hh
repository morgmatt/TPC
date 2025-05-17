#ifndef TPC_ANALYSIS
#define TPC_ANALYSIS

#include "ConstantsTPC.hh"
#include "Log.hh"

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
    // The class mantains pointers to a ROOT TFile and TTree
    // The TTree contains the analyzed data
    // The TFile is created in the constructor and closed in the destructor
    // The TTree contains the following branches:
    // - evID: event ID
    // - eventType: type of event (0 = no event, 1 = signal, 2 = noise)
    // - padStatus: status of each pad (0 = inactive, 1 = active, 2 = saturated)
    // - clusterID: ID of the cluster for each pad
    // - baseline: a straight line (0 = offset, 1 = slope) so we can correct for both a constant offset and a slow drift for each pad .
    // - maxA: maximum amplitude of each pad
    // - maxT: time of maximum amplitude for each pad
    // - integral: integral of each pad
    // These are arrays to store and handle efficiently the data for all pads in a single event
    TFile* _file;
    TTree* _tree;
    Logger _logger;
    int _evID;
    int _eventType;
    int _padStatus[PADS];
    int _clusterID[PADS];
    double _baseline[PADS][2];
    double _maxAmplitudes[PADS];
    double _maxTimes[PADS];
    double _integrals[PADS];
    
    

public:
    // Constructor and destructor
    // The constructor takes a filename as input and creates the TFile and TTree
    // The destructor closes the TFile
    // - ResetOutput() method clear or initializes the output data for a new event
    // - SetPadStatus() method sets the pad status for each pad
    // - SetClusters() method sets the cluster ID for each pad
        // these two methods just copy the values from the input arrays to work with them internally in a more secure way
        // - AnalyzeEvent() core method that analyzes the waveform data for a given event, extracting features such as amplitude, time, baseline, and integral
    // - WriteOutput() method writes the TTree to the TFile   
    WaveAnalyzer(const string& filename); // constructor
    ~WaveAnalyzer(); // destructor

    void ResetOutput();
    void SetPadStatus(const int pS[PADS]);
    void SetClusters(const int id[PADS]);
    void AnalyzeEvent(int ev, int type, const double waveforms[PADS][SAMPLES]);
    void WriteOutput();
};

WaveAnalyzer::WaveAnalyzer(const string& filename)
{
    Logger l(LogLevel::WARNING);
    _logger = l;
    _file = new TFile(filename.c_str(), "RECREATE");
    if(!_file){
        _logger.error("File not found [" + filename + "] (press a key...)");
        cin.get();
        return;
    }

    _tree = new TTree("analyzed", "Analyzed_Events");
    if(!_tree){
        _logger.error("Problem in creation of TTree (press a key...)");
        cin.get();
        return;
    }

    _tree->Branch("evID", &_evID, "evID/I");
    _tree->Branch("type", &_eventType, "eventType/I");
    _tree->Branch("padStatus", &_padStatus, Form("padStatus[%d]/I", PADS));
    _tree->Branch("clusterID", &_clusterID, Form("clusterID[%d]/I", PADS));
    _tree->Branch("baseline", &_baseline, Form("baseline[%d][2]/D", PADS));
    _tree->Branch("maxA", &_maxAmplitudes, Form("maxA[%d]/D", PADS));
    _tree->Branch("maxT", &_maxTimes, Form("maxT[%d]/D", PADS));
    _tree->Branch("integral", &_integrals, Form("integrals[%d]/D", PADS));
    
    _logger.warning( "Created tree [analyzed] in file [" + filename + "]" );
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
        _clusterID[k]=0;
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

void WaveAnalyzer::SetPadStatus(const int ps[PADS])
{
    for (int k = 0; k < PADS; k++){
        _padStatus[k] = ps[k];
    }
}


void WaveAnalyzer::SetClusters(const int id[PADS])
{
    for (int k = 0; k < PADS; k++){
        _clusterID[k] = id[k];
    }
}


void WaveAnalyzer::AnalyzeEvent(int ev, int type, const double waveforms[PADS][SAMPLES])
{
    _evID = ev;
    _eventType = type;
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
        


        //IN CASE OF GOOD SIGNAL, FIT THE WAVEFORM
        if(_clusterID[k] <= 0) continue; // if the pad is not in a track, we skip the fit
        FillFitVector(sat, amp, time, fit_amp, fit_time);
        TGraph* g = new TGraph(fit_amp.size(), &fit_time[0], &fit_amp[0]);
        f_bigaus->SetParameters(max, time_max, 10, 10);
        f_bigaus->SetParLimits(0, 1, 100000);
        f_bigaus->SetParLimits(1, time_max-5, time_max+5);
        f_bigaus->SetParLimits(2, 0.1, 100);
        f_bigaus->SetParLimits(3, 0.1, 100);
        TFitResultPtr res = g->Fit(f_bigaus, "QRS");
        
        //check if fit was successful
        int fit_flag = 0;
        if(res && res->IsValid()){
            double chi2 = res->Chi2();
            int ndf = res->Ndf();
            if(ndf > 0){
                double prob = TMath::Prob(chi2, ndf);
                if(prob > 1.e-08) fit_flag = 0;        //flag = 0 for good fit
                else fit_flag = 1;                     //flag = 1 for bad / suspect fit --> maybe useful to check for noisy pads
            }
            else fit_flag = 1;
        }
        else fit_flag = 2;                             //flag = 2 for unsuccessful / no fit


        //fill in the baseline, max ampl and time, integral for good fit
        if(fit_flag == 0){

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