#ifndef TPCWORKFLOW_HH
#define TPCWORKFLOW_HH

#include "TPCObjects.hh"
#include "TPCTasks.hh"
#include "DataReader.hh"
#include "Log.hh"
#include <vector>
#include <memory>
#include <map>
#include <string>

// ===================================================================
// TPC Analysis Workflow Manager
// ===================================================================
class TPCWorkflow {
private:
    std::vector<std::shared_ptr<TPCTaskBase>> _tasks;
    std::map<std::string, std::shared_ptr<TPCTaskBase>> _taskMap;
    Logger _logger;
    
    // Configuration
    std::string _inputFile;
    std::string _treeName;
    int _maxEvents;
    int _skipEvents;
    bool _isConfigured;
    
    // Statistics
    int _processedEvents;
    int _totalEvents;
    
public:
    TPCWorkflow() : _logger(LogLevel::INFO), _inputFile(""), _treeName("analyzed"),
                    _maxEvents(-1), _skipEvents(0), _isConfigured(false),
                    _processedEvents(0), _totalEvents(0) {}
    
    ~TPCWorkflow() = default;
    
    // Configuration
    void setInputFile(const std::string& filename) { _inputFile = filename; }
    void setTreeName(const std::string& treename) { _treeName = treename; }
    void setMaxEvents(int max) { _maxEvents = max; }
    void setSkipEvents(int skip) { _skipEvents = skip; }
    void setLogLevel(LogLevel level) { _logger.setLevel(level); }
    
    // Task management
    void addTask(std::shared_ptr<TPCTaskBase> task);
    void removeTask(const std::string& taskName);
    std::shared_ptr<TPCTaskBase> getTask(const std::string& taskName);
    
    // Workflow execution
    void configure();
    void run();
    void finalize();
    
    // Predefined workflows
    void setupBasicAnalysis();
    void setupDriftVelocityAnalysis();
    void setupChargeAnalysis();
    void setupLaserAnalysis();
    void setupTrackAnalysis();
    void setupVisualization();
    void setupFullAnalysis();
    
    // Convenience methods for common workflows
    static TPCWorkflow createDriftVelocityWorkflow(const std::string& inputFile);
    static TPCWorkflow createChargeAnalysisWorkflow(const std::string& inputFile);
    static TPCWorkflow createLaserAnalysisWorkflow(const std::string& inputFile);
    static TPCWorkflow createTrackAnalysisWorkflow(const std::string& inputFile);
    static TPCWorkflow createVisualizationWorkflow(const std::string& inputFile, int maxEvents = 10);
    
    // Statistics
    int getProcessedEvents() const { return _processedEvents; }
    int getTotalEvents() const { return _totalEvents; }
    
private:
    std::shared_ptr<TPCEvent> convertToTPCEvent(DataReader& reader);
    void printStatistics();
};

// ===================================================================
// Implementation of convenience workflow creators
// ===================================================================

inline TPCWorkflow TPCWorkflow::createDriftVelocityWorkflow(const std::string& inputFile) {
    TPCWorkflow workflow;
    workflow.setInputFile(inputFile);
    workflow.setupDriftVelocityAnalysis();
    return workflow;
}

inline TPCWorkflow TPCWorkflow::createChargeAnalysisWorkflow(const std::string& inputFile) {
    TPCWorkflow workflow;
    workflow.setInputFile(inputFile);
    workflow.setupChargeAnalysis();
    return workflow;
}

inline TPCWorkflow TPCWorkflow::createLaserAnalysisWorkflow(const std::string& inputFile) {
    TPCWorkflow workflow;
    workflow.setInputFile(inputFile);
    workflow.setupLaserAnalysis();
    return workflow;
}

inline TPCWorkflow TPCWorkflow::createTrackAnalysisWorkflow(const std::string& inputFile) {
    TPCWorkflow workflow;
    workflow.setInputFile(inputFile);
    workflow.setupTrackAnalysis();
    return workflow;
}

inline TPCWorkflow TPCWorkflow::createVisualizationWorkflow(const std::string& inputFile, int maxEvents) {
    TPCWorkflow workflow;
    workflow.setInputFile(inputFile);
    workflow.setMaxEvents(maxEvents);
    workflow.setupVisualization();
    return workflow;
}

// ===================================================================
// Utility functions for workflow configuration
// ===================================================================

namespace TPCWorkflowUtils {
    
    // Load workflow configuration from JSON file
    TPCWorkflow loadWorkflowFromConfig(const std::string& configFile);
    
    // Save workflow configuration to JSON file
    void saveWorkflowConfig(const TPCWorkflow& workflow, const std::string& configFile);
    
    // Create analysis chain for specific physics objects
    std::vector<std::shared_ptr<TPCTaskBase>> createMuonAnalysisChain();
    std::vector<std::shared_ptr<TPCTaskBase>> createAlphaAnalysisChain();
    std::vector<std::shared_ptr<TPCTaskBase>> createLaserAnalysisChain();
    std::vector<std::shared_ptr<TPCTaskBase>> createKinkAnalysisChain();
    
    // Quality control tasks
    std::shared_ptr<TPCTaskBase> createQualityControlTask();
    std::shared_ptr<TPCTaskBase> createCalibrationTask();
    
}

#endif // TPCWORKFLOW_HH
