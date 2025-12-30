#ifndef WORKFLOW_HH
#define WORKFLOW_HH

#include "TPCTask.hh"
#include "DataManager.hh"
#include "Log.hh"
#include <vector>
#include <memory>
#include <iostream>
#include <chrono>

// Workflow manager to handle sequence of tasks
class Workflow {
private:
    std::vector<std::shared_ptr<TPCTask>> _tasks;
    std::shared_ptr<DataManager> _dataManager;
    
public:
    // Constructor
    Workflow() : _dataManager(std::make_shared<DataManager>()) {}

    // Access to DataManager
    std::shared_ptr<DataManager> getDataManager() { return _dataManager; }

    // Add a task to the workflow
    // @param task Task to add
    void addTask(std::shared_ptr<TPCTask> task) {
        _tasks.push_back(task);
        TPCLogging::logInfo("Added task: " + task->getName());
    }

    // Configure all tasks
    void configure() {
        TPCLogging::logWarning("=== Workflow Configuration ===");
        
        for (auto& task : _tasks) {
            TPCLogging::logInfo("Configuring " + task->getName() + "...");
            // For now, use empty config -- tasks should be pre-configured
            Config emptyConfig; 
            task->configure(emptyConfig);
        }
        
        TPCLogging::logSuccess("Configuration completed");
    }

    // Run the entire workflow
    void run() {
        TPCLogging::logInfo("=== WORKFLOW START ===");
        TPCLogging::logInfo("Available data:");
        _dataManager->printInfo();
        
        auto start = std::chrono::high_resolution_clock::now();
        
        // Execute each task in sequence
        for (size_t i = 0; i < _tasks.size(); ++i) {
            auto& task = _tasks[i];
            
            TPCLogging::logInfo("[" + std::to_string(i+1) + "/" + std::to_string(_tasks.size()) + "] "
                    + "Executing " + task->getName() + "...");
            
            auto taskStart = std::chrono::high_resolution_clock::now();
            
            // Execute the task passing the DataManager
            task->process(*_dataManager);
            
            auto taskEnd = std::chrono::high_resolution_clock::now();
            auto taskTime = std::chrono::duration_cast<std::chrono::milliseconds>
                           (taskEnd - taskStart).count();
            
            TPCLogging::logSuccess("Task " + task->getName() + " completed in " + std::to_string(taskTime) + " ms");
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        auto totalTime = std::chrono::duration_cast<std::chrono::milliseconds>
                        (end - start).count();
        
        TPCLogging::logSuccess("=== WORKFLOW COMPLETED ===");
        TPCLogging::logInfo("Total time: " + std::to_string(totalTime) + " ms");
        TPCLogging::logInfo("Tasks executed: " + std::to_string(_tasks.size()));
    }

    // Finalize all tasks
    void finalize() {
        TPCLogging::logInfo("=== FINALIZATION ===");
        
        for (auto& task : _tasks) {
            TPCLogging::logInfo("Finalizing " + task->getName() + "...");
            task->finalize();
        }
        
        TPCLogging::logSuccess("Finalization completed");
    }

    // List tasks in the workflow
    void listTasks() const {
        TPCLogging::logInfo("=== TASKS IN WORKFLOW ===");
        
        if (_tasks.empty()) {
            TPCLogging::logInfo("No tasks configured");
            return;
        }
        
        for (size_t i = 0; i < _tasks.size(); ++i) {
            TPCLogging::logInfo("[" + std::to_string(i+1) + "] " + _tasks[i]->getName());
        }
        
        TPCLogging::logInfo("Total: " + std::to_string(_tasks.size()) + " tasks");
    }

    // Clear all tasks
    void clear() {
        _tasks.clear();
        _dataManager->clear();
        TPCLogging::logInfo("Workflow cleared");
    }

    // Load data into DataManager
    void loadData(const std::string& inputFile) {
        TPCLogging::logInfo("Loading data from: " + inputFile);
        _dataManager->loadFromFile(inputFile);
    }

    // Save results from DataManager
    void saveResults(const std::string& outputFile) {
        TPCLogging::logInfo("Saving results to: " + outputFile);
        _dataManager->saveToFile(outputFile);
    }
};

#endif // WORKFLOW_HH
