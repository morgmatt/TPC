#include "core/DataManager.hh"
#include "core/Log.hh"
#include <iostream>

// Test to load data saved in WaveformsTable
int main() {
    std::cout << "=== Test Load WaveformsTable ===" << std::endl;
    
    // Create DataManager
    DataManager dataManager;
    
    // Load data from previously saved file
    std::string inputFile = "converted_waveforms.root";
    std::cout << "Loading data from: " << inputFile << std::endl;
    
    dataManager.loadFromFile(inputFile);
    
    // Show info
    std::cout << "Data loaded:" << std::endl;
    dataManager.printInfo();
    
    auto wfTable = dataManager.getWaveforms();
    if (wfTable && !wfTable->empty()) {
        std::cout << std::endl;
        wfTable->printInfo();
        
        // Show some waveforms
        std::cout << "First 5 loaded waveforms:" << std::endl;
        for (size_t i = 0; i < std::min(size_t(5), wfTable->size()); ++i) {
            wfTable->printWaveform(i);
            std::cout << std::endl;
        }
        
    } else {
        std::cout << "No waveforms loaded!" << std::endl;
    }
    
    std::cout << "Test completed!" << std::endl;
    return 0;
}
