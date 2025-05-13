#ifndef DATA_READER
#define DATA_READER

#include "GlobalFunctions.hh"
#include "ConstantsTPC.hh"

#include <TFile.h>
#include <TTree.h>

using namespace std;

enum class TreeFormat
{
    Basic,
    Analyzed
};

// DATA READER CLASS
// Now it handles both analyzed and basic wf trees
class DataReader
{
private:
    TFile* _file;
    TTree* _tree;
    TreeFormat _format;

    //Branches
    int _evID;
    double _waveform[PADS][SAMPLES];
    double _maxA[PADS];
    double _maxT[PADS];
    int _padStatus[PADS];
    int _flags[PADS];
    double _baseline[PADS][2];
    double _integrals[PADS];

    //Variables
    Long64_t _currentEntry;
    Long64_t _nEntries;

    TreeFormat detectFormat(const string& treename)
    {
        if (treename == "analyzed") return TreeFormat::Analyzed;
        else if (treename == "events") return TreeFormat::Basic;
        else {
            cerr << FAIL2 << "Tree format not recognized [" << treename << "] (press a key...)" << ENDC << endl;
            cin.get();
            return TreeFormat::Basic;
        }
    }

public:
    DataReader(const string& filename, const string& treename);
    ~DataReader();

    bool getEvent(int ev);
    bool nextEvent();
    double getSample(int pad, int t) const;
    const double (&getWaveforms() const)[PADS][SAMPLES];
    const double (&getAmplitudeMax() const)[PADS];
    const double (&getTimeMax() const)[PADS];
    const double (&getIntegrals() const)[PADS];
    const int (&getPadStatus() const)[PADS];
    const int (&getFlags() const)[PADS];
    vector<Pulse> EventPulseConversion();
    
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
    _format = detectFormat(treename);
    _tree->SetBranchAddress("evID",&_evID);
    _tree->SetBranchAddress("maxA",&_maxA);
    _tree->SetBranchAddress("maxT",&_maxT);
    if (_format == TreeFormat::Basic){
        _tree->SetBranchAddress("wf",&_waveform);
    }
    else if (_format == TreeFormat::Analyzed){
        _tree->SetBranchAddress("padStatus", &_padStatus);
        _tree->SetBranchAddress("flags", &_flags);
        _tree->SetBranchAddress("baseline", &_baseline);
        _tree->SetBranchAddress("integral", &_integrals);
    }

    _nEntries = _tree->GetEntries();
    cout << "Opened tree [" << treename << "] in file [" << filename << "] with " << _nEntries << " entries" << endl;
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
    if (_format != TreeFormat::Basic) {
        cerr << FAIL2 << "This tree does not have waveforms (press a key...)" << ENDC << endl;
        cin.get();
        return -1;
    }
    if (pad < 0 || pad >= PADS) {
        cerr << FAIL2 << "Pad index out of range [" << pad << "] (press a key...)" << ENDC << endl;
        cin.get();
        return -2;
    }
    if (t < 0 || t >= SAMPLES) {
        cerr << FAIL2 << "Sample index out of range [" << t << "] (press a key...)" << ENDC << endl;
        cin.get();
        return -3;
    }
    return _waveform[pad][t];
}

const double (&DataReader::getWaveforms() const)[PADS][SAMPLES]
{
    if (_format != TreeFormat::Basic) {
        cerr << FAIL2 << "This tree does not have waveforms (press a key...)" << ENDC << endl;
        cin.get();
    }
    return _waveform;
}

const double (&DataReader::getAmplitudeMax() const)[PADS]
{
    return _maxA;
}

const double (&DataReader::getTimeMax() const)[PADS]
{
    return _maxT;
}

const double (&DataReader::getIntegrals() const)[PADS]
{
    if (_format != TreeFormat::Analyzed) {
        cerr << FAIL2 << "This tree does not have integrals (press a key...)" << ENDC << endl;
        cin.get();
    }
    return _integrals;
}

const int (&DataReader::getPadStatus() const)[PADS]
{
    if (_format != TreeFormat::Analyzed) {
        cerr << FAIL2 << "This tree does not have pad status info (press a key...)" << ENDC << endl;
        cin.get();
    }
    return _padStatus;
}

const int (&DataReader::getFlags() const)[PADS]
{
    if (_format != TreeFormat::Analyzed) {
        cerr << FAIL2 << "This tree does not have pad status info (press a key...)" << ENDC << endl;
        cin.get();
    }
    return _flags;
}

vector<Pulse> DataReader::EventPulseConversion()
{
    vector<Pulse> pulses;
    if(_format != TreeFormat::Analyzed){
        cerr << FAIL2 << "This tree does not have the right structure for pulse conversion" << ENDC << endl;
        return pulses;
    }
    //pulses.reserve(PADS);
    for(int k = 0; k < PADS; k++){
        if(_padStatus[k] != 0 && _padStatus[k] != 4){
            Pulse pulse;
            pulse.xpad = XFrompad(k);
            pulse.ypad = YFrompad(k);
            pulse.time = _maxT[k];
            pulse.amplitude = _maxA[k];
            pulse.integral = _integrals[k];
            pulse.baseline = _baseline[k][0] + _baseline[k][1] * pulse.time;
            pulse.flag = _flags[k] * 10 + _padStatus[k];
            pulse.clusterID = -1;
            pulse.visited = false;
            pulses.push_back(pulse);
        }
    }
    return pulses;
}

#endif // DATA_READER