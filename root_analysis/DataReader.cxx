#include <DataReader.hh>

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
    _tree->SetBranchAddress("evID",&_waveform);
    _tree->SetBranchAddress("wf",&_evID);
    _tree->SetBranchAddress("maxA",&_maxA);
    _tree->SetBranchAddress("maxT",&_maxT);

    _nEntries = _tree->GetEntries();

}

DataReader::~DataReader()
{
    _file->Close();
    delete _file;
}

bool DataReader::nextEvent()
{
    if (_currentEntry >= _nEntries) return false;
    _tree->GetEntry(_currentEntry++);
    return true;
}

const short DataReader::getWaveforms()
{
    return _waveform;
}
