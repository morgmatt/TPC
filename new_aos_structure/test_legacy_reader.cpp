#include "core/DataManager.hh"
#include "core/Workflow.hh"
#include "tasks/LegacyDataReaderTask.hh"
#include "core/Log.hh"
#include <iostream>
#include <fstream>

// Test for LegacyDataReaderTask
int main() {
    std::cout << "=== Test LegacyDataReaderTask ===" << std::endl;
    
    // Create workflow and data manager
    Workflow workflow;
    auto dataManager = workflow.getDataManager();
    
    // Create the legacy data reader task
    auto legacyReader = std::make_shared<LegacyDataReaderTask>();
    
    // Configure the task
    auto& config = legacyReader->getConfig();
    
    // CONFIGURATION 
    config.set("input_file", std::string("file.root"));  
    config.set("tree_name", std::string("events"));                         
    config.set("max_events", 10.0);                                        
    config.set("skip_empty_pads", 1.0);                                    
    config.set("noise_threshold", 5.0);                                    
    
    // OPTION A: Test with real file (if exists)
    std::string testFile = "/home/matteo_morgante/projects/TPC/root_data/muons/R2025_04_01-18_36_01-000.root";
    
    // Check if file exists
    std::ifstream file(testFile);
    if (file.good()) {
        std::cout << "Found test file: " << testFile << std::endl;
        config.set("input_file", testFile);
        
        // Configure the task
        legacyReader->configure(config);
    }
    
    // Add task to the workflow
    workflow.addTask(legacyReader);
    
    if (file.good()) {
        // Run the workflow
        std::cout << std::endl << "Running workflow..." << std::endl;
        workflow.run();
        
        // Show results
        std::cout << std::endl << "Loading results:" << std::endl;
        dataManager->printInfo();
        
        // Save converted data to a new ROOT file
        std::string outputFile = "converted_waveforms.root";
        std::cout << std::endl << "Saving converted data to: " << outputFile << std::endl;
        dataManager->saveToFile(outputFile);
        
    } else {
        std::cout << "Test file not found: " << testFile << std::endl;
        std::cout << "Skipping workflow execution." << std::endl;
    }
    
    std::cout << std::endl << "Test completed!" << std::endl;
  
    return 0;
}
