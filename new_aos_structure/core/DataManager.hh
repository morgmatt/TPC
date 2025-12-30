#ifndef DATA_MANAGER_HH
#define DATA_MANAGER_HH

#include "Log.hh"
#include "../tables/WaveformsTable.hh"

#include <memory>
#include <string>
#include <iostream>

/// @brief Main table manager
class DataManager {
private:
    std::shared_ptr<WaveformsTable> _waveformsTable;
    
    std::string _inputFile;
    std::string _outputFile;

public:
    
    DataManager() : 
        _waveformsTable(std::make_shared<WaveformsTable>()) {}

    std::shared_ptr<WaveformsTable> getWaveforms() { return _waveformsTable; }
    const std::shared_ptr<WaveformsTable> getWaveforms() const { return _waveformsTable; }

    // Set and get input/output files
    void setInputFile(const std::string& filename) { _inputFile = filename; }
    void setOutputFile(const std::string& filename) { _outputFile = filename; }
    const std::string& getInputFile() const { return _inputFile; }
    const std::string& getOutputFile() const { return _outputFile; }

    //Load and save methods (simplified for now)
    void loadFromFile(const std::string& filename) {
        _inputFile = filename;
        if (_waveformsTable) {
            _waveformsTable->loadFromROOT(filename, "waveforms");
        }
    }

    void saveToFile(const std::string& filename) {
        _outputFile = filename;
        if (_waveformsTable) {
            _waveformsTable->saveToROOT(filename, "waveforms");
        }
    }

    // Debug info
    void printInfo() const {
        TPCLogging::logInfo("=== DataManager Status ===");
        TPCLogging::logInfo("Input file: " + _inputFile);
        TPCLogging::logInfo("Output file: " + _outputFile);
        
        if (_waveformsTable) {
            TPCLogging::logInfo("Waveforms: " + std::to_string(_waveformsTable->size()) + " waveform caricate");
        }
        
        TPCLogging::logInfo("=========================");
    }

    // Clear all data
    void clear() {
        if (_waveformsTable) _waveformsTable->clear();
    }
};

#endif // DATA_MANAGER_HH
