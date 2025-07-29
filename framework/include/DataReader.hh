#ifndef DATA_READER
#define DATA_READER

#include "GlobalFunctions.hh"
#include "ConstantsTPC.hh"
#include "Log.hh"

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

// This class reads the data from the ROOT file. 
// EventPulseConversion() converts the data into one flat vector of Pulse objects. 

class DataReader
{
private:
    TFile* _file;
    TTree* _tree;
    TreeFormat _format;
    Logger _logger;

    //Branches
    int _evID;
    int _evType;
    double _waveform[PADS][SAMPLES]; 
    double _maxA[PADS];
    double _maxT[PADS];
    int _padStatus[PADS];
    int _clusterID[PADS];
    double _baseline[PADS][2];
    double _integrals[PADS];

    //Variables
    Long64_t _currentEntry;
    Long64_t _nEntries;

    TreeFormat detectFormat(const string& treename)
    {
        if (treename == "analyzed") return TreeFormat::Analyzed; // with extra branches like clusters, integrals, baselines, etc.
        else if (treename == "events") return TreeFormat::Basic; // with only the basic branches: evID, waveforms, max amplitude, max time, pad status
        else {
            _logger.error( "Tree format not recognized [" + treename + "] (press a key...)" );
            cin.get();
            return TreeFormat::Basic;
        }
    }

public:
    DataReader(const string& filename, const string& treename);
    ~DataReader();

    void Close();
    bool getEvent(int ev);
    bool nextEvent();
    double getSample(int pad, int t) const;
    int getEventType();
    const double (&getWaveforms() const)[PADS][SAMPLES];
    const double (&getAmplitudeMax() const)[PADS];
    const double (&getTimeMax() const)[PADS];
    const double (&getIntegrals() const)[PADS];
    const int (&getPadStatus() const)[PADS];
    const int (&getClusters() const)[PADS];
    vector<Pulse> EventPulseConversion();
    
};

DataReader::DataReader(const string& filename, const string& treename)
{
    Logger l(LogLevel::WARNING);
    _logger = l;
    _currentEntry = 0;
    _file = new TFile(filename.c_str(), "READ");
    if(!_file){
        _logger.error("File not found [" + filename + "] (press a key...)");
        cin.get();
        return;
    }
    _tree = (TTree*)_file->Get(treename.c_str());
    if(!_tree){
        _logger.error("Tree not found [" + treename + "] (press a key...)");
        cin.get();
        return;
    }
    _format = detectFormat(treename);
    _tree->SetBranchAddress("evID",&_evID);
    _tree->SetBranchAddress("maxA",&_maxA);
    _tree->SetBranchAddress("maxT",&_maxT);
    _tree->SetBranchAddress("padStatus", &_padStatus);

    if (_format == TreeFormat::Basic){
        _tree->SetBranchAddress("wf",&_waveform);
    }
    else if (_format == TreeFormat::Analyzed){
        _tree->SetBranchAddress("type", &_evType);
        _tree->SetBranchAddress("clusterID", &_clusterID);
        _tree->SetBranchAddress("baseline", &_baseline);
        _tree->SetBranchAddress("integral", &_integrals);
    }

    _nEntries = _tree->GetEntries();
    _logger.warning("Opened tree [" + treename + "] in file [" + filename + "] with " + to_string(_nEntries) + " entries" );
}

DataReader::~DataReader()
{
    Close();
}
void DataReader::Close()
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
        _logger.error("This tree does not have waveforms (press a key...)");
        cin.get();
        return -1;
    }
    if (pad < 0 || pad >= PADS) {
        _logger.error("Pad index out of range [" + to_string(pad) + "] (press a key...)");
        cin.get();
        return -2;
    }
    if (t < 0 || t >= SAMPLES) {
        _logger.error( "Sample index out of range [" + to_string(t) + "] (press a key...)");
        cin.get();
        return -3;
    }
    return _waveform[pad][t];
}

const double (&DataReader::getWaveforms() const)[PADS][SAMPLES]
{
    if (_format != TreeFormat::Basic) {
        _logger.error("This tree does not have waveforms (press a key...)");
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

const int (&DataReader::getPadStatus() const)[PADS]
{
    return _padStatus;
}

int DataReader::getEventType()
{
    return _evType;
}
const double (&DataReader::getIntegrals() const)[PADS]
{
    if (_format != TreeFormat::Analyzed) {
        _logger.error("This tree does not have integrals (press a key...)");
        cin.get();
    }
    return _integrals;
}



const int (&DataReader::getClusters() const)[PADS]
{
    if (_format != TreeFormat::Analyzed) {
        _logger.error("This tree does not have pad status info (press a key...)");
        cin.get();
    }
    return _clusterID;
}

vector<Pulse> DataReader::EventPulseConversion() // works with all pads simultaneously
{
    vector<Pulse> pulses;
    
    for(int k = 0; k < PADS; k++){
        if(_padStatus[k] == 0 || _padStatus[k] == 4) continue;
        
        Pulse pulse;
        pulse.xpad = XFrompad(k);
        pulse.ypad = YFrompad(k);
        pulse.time = _maxT[k];
        pulse.amplitude = _maxA[k];
        pulse.clusterID = -1;           // useful for clustering algorithms
        pulse.visited = false;          //used for clustering algorithms

        pulse.integral = 0;
        pulse.baseline = 0;
        pulse.flag = _padStatus[k];

        if(_format == TreeFormat::Analyzed){
            pulse.clusterID = _clusterID[k];
            pulse.integral = _integrals[k];
            pulse.baseline = _baseline[k][0] + _baseline[k][1] * pulse.time;
            pulse.flag = _padStatus[k];
        }
        
        pulses.push_back(pulse);        
    }
    return pulses;
}

#endif // DATA_READER