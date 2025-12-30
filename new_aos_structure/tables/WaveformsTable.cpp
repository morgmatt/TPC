#include "WaveformsTable.hh"
#include "../core/Log.hh"
#include <algorithm>
#include <cmath>
#include <iomanip>

// ROOT includes
#include <TFile.h>
#include <TTree.h>

std::vector<double> WaveformsTable::getFullWaveform(size_t wfIndex, int totalSamples) const {
    std::vector<double> fullWaveform(totalSamples, 0.0);
    
    if (wfIndex >= _samples.size()) return fullWaveform;
    
    const auto& samples = _samples[wfIndex];
    const auto& timeIndices = _timeIndices[wfIndex];
    
    // Reconstruct inserting at the right time indices
    for (size_t i = 0; i < samples.size() && i < timeIndices.size(); ++i) {
        int timeIndex = timeIndices[i];
        if (timeIndex >= 0 && timeIndex < totalSamples) {
            fullWaveform[timeIndex] = static_cast<double>(samples[i]);
        }
    }
    
    return fullWaveform;
}

std::vector<size_t> WaveformsTable::findWaveformsInEvent(int eventId) const {
    std::vector<size_t> result;
    for (size_t i = 0; i < _eventId.size(); ++i) {
        if (_eventId[i] == eventId) {
            result.push_back(i);
        }
    }
    return result;
}

void WaveformsTable::printInfo() const {
    TPCLogging::logHeader("WaveformsTable Info");
    TPCLogging::logInfo("Total waveforms: " + std::to_string(size()));

    if (empty()) {
        TPCLogging::logInfo("Table is empty!");
        return;
    }
    
    size_t totalCompressedSamples = 0;
    size_t totalOriginalSamples = size() * TPCConstants::SAMPLES;
    
    for (const auto& samples : _samples) {
        totalCompressedSamples += samples.size();
    }
    
    double compressionRatio = static_cast<double>(totalOriginalSamples) / totalCompressedSamples;
    TPCLogging::logInfo("Compression ratio: " + std::to_string(compressionRatio) + "x");

    if (!_eventId.empty()) {
        int minEvent = *std::min_element(_eventId.begin(), _eventId.end());
        int maxEvent = *std::max_element(_eventId.begin(), _eventId.end());
        TPCLogging::logInfo("Event range: [" + std::to_string(minEvent) + ", " + std::to_string(maxEvent) + "]");
    }
}

void WaveformsTable::printWaveform(size_t wfIndex) const {
    if (wfIndex >= size()) {
        TPCLogging::logError("Invalid waveform index: " + std::to_string(wfIndex));
        return;
    }
    
    TPCLogging::logInfo("Waveform " + std::to_string(wfIndex) + ":");
    TPCLogging::logInfo("  Event: " + std::to_string(_eventId[wfIndex]));
    TPCLogging::logInfo("  Pad: " + std::to_string(_padId[wfIndex]));
    TPCLogging::logInfo("  Compressed samples: " + std::to_string(_samples[wfIndex].size()));

    // Show first samples
    const auto& samples = _samples[wfIndex];
    const auto& timeIndices = _timeIndices[wfIndex];
    if (!samples.empty()) {
        TPCLogging::logInfo("  First few samples: ");
        size_t showCount = std::min(size_t(5), samples.size());
        for (size_t i = 0; i < showCount; ++i) {
            TPCLogging::logInfo("    t" + std::to_string(timeIndices[i]) + "=" + std::to_string(samples[i]));
        }
        if (samples.size() > showCount) {
            TPCLogging::logInfo("    ...");
        }
    }
}

bool WaveformsTable::saveToROOT(const std::string& filename, const std::string& treeName) const {
    if (empty()) {
        TPCLogging::logWarning("Cannot save empty WaveformsTable");
        return false;
    }
    
    TPCLogging::logInfo("Saving WaveformsTable to: " + filename);
    
    TFile* file = new TFile(filename.c_str(), "RECREATE");
    if (!file || file->IsZombie()) {
        TPCLogging::logError("Cannot create file: " + filename);
        return false;
    }
    
    TTree* tree = new TTree(treeName.c_str(), "TPC Waveforms Data");
    
    // Branch variables (per waveform)
    int eventId, padId;
    int nSamples;
    std::vector<short> samples;
    std::vector<int> timeIndices;
    
    tree->Branch("eventId", &eventId);
    tree->Branch("padId", &padId);
    tree->Branch("nSamples", &nSamples);
    tree->Branch("samples", &samples);
    tree->Branch("timeIndices", &timeIndices);
    
    // Fill tree
    for (size_t i = 0; i < size(); ++i) {
        eventId = _eventId[i];
        padId = _padId[i];
        samples = _samples[i];
        timeIndices = _timeIndices[i];
        nSamples = samples.size();
        
        tree->Fill();
    }
    
    tree->Write();
    file->Close();
    delete file;
    
    TPCLogging::logSuccess("Saved " + std::to_string(size()) + " waveforms to " + filename);
    return true;
}

bool WaveformsTable::loadFromROOT(const std::string& filename, const std::string& treeName) {
    TPCLogging::logInfo("Loading WaveformsTable from: " + filename);
    
    TFile* file = new TFile(filename.c_str(), "READ");
    if (!file || file->IsZombie()) {
        TPCLogging::logError("Cannot open file: " + filename);
        return false;
    }
    
    TTree* tree = (TTree*)file->Get(treeName.c_str());
    if (!tree) {
        TPCLogging::logError("Cannot find tree: " + treeName);
        file->Close();
        delete file;
        return false;
    }
    
    // Clear existing data
    clear();
    
    // Branch variables
    int eventId, padId;
    int nSamples;
    std::vector<short>* samples = nullptr;
    std::vector<int>* timeIndices = nullptr;
    
    tree->SetBranchAddress("eventId", &eventId);
    tree->SetBranchAddress("padId", &padId);
    tree->SetBranchAddress("nSamples", &nSamples);
    tree->SetBranchAddress("samples", &samples);
    tree->SetBranchAddress("timeIndices", &timeIndices);
    
    // Read all entries
    Long64_t nEntries = tree->GetEntries();
    for (Long64_t i = 0; i < nEntries; ++i) {
        tree->GetEntry(i);
        
        if (samples && timeIndices) {
            addWaveform(eventId, padId, *samples, *timeIndices);
        }
        
        if (i % 1000 == 0 || i == nEntries - 1) {
            TPCLogging::logProgress("Loading waveforms", i + 1, nEntries);
        }
    }
    
    file->Close();
    delete file;
    
    TPCLogging::logSuccess("Loaded " + std::to_string(size()) + " waveforms from " + filename);
    return true;
}
