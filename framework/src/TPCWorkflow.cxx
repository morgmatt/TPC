#include "TPCWorkflow.hh"
#include <iostream>
#include <algorithm>

// ===================================================================
// TPCWorkflow implementation
// ===================================================================

void TPCWorkflow::addTask(std::shared_ptr<TPCTaskBase> task) {
    if (!task) {
        _logger.error("Cannot add null task to workflow");
        return;
    }
    
    std::string taskName = task->getName();
    
    // Check if task already exists
    if (_taskMap.find(taskName) != _taskMap.end()) {
        _logger.warning("Task " + taskName + " already exists, replacing it");
        // Remove from vector
        auto it = std::find(_tasks.begin(), _tasks.end(), _taskMap[taskName]);
        if (it != _tasks.end()) {
            _tasks.erase(it);
        }
    }
    
    _tasks.push_back(task);
    _taskMap[taskName] = task;
    
    _logger.info("Added task: " + taskName);
}

void TPCWorkflow::removeTask(const std::string& taskName) {
    auto it = _taskMap.find(taskName);
    if (it != _taskMap.end()) {
        // Remove from vector
        auto vecIt = std::find(_tasks.begin(), _tasks.end(), it->second);
        if (vecIt != _tasks.end()) {
            _tasks.erase(vecIt);
        }
        
        // Remove from map
        _taskMap.erase(it);
        
        _logger.info("Removed task: " + taskName);
    } else {
        _logger.warning("Task " + taskName + " not found for removal");
    }
}

std::shared_ptr<TPCTaskBase> TPCWorkflow::getTask(const std::string& taskName) {
    auto it = _taskMap.find(taskName);
    if (it != _taskMap.end()) {
        return it->second;
    }
    return nullptr;
}

void TPCWorkflow::configure() {
    _logger.info("Configuring workflow with " + std::to_string(_tasks.size()) + " tasks");
    
    if (_inputFile.empty()) {
        _logger.error("No input file specified");
        return;
    }
    
    // Configure all tasks
    for (auto& task : _tasks) {
        _logger.info("Configuring task: " + task->getName());
        task->configure();
    }
    
    _isConfigured = true;
    _logger.info("Workflow configuration complete");
}

void TPCWorkflow::run() {
    if (!_isConfigured) {
        _logger.error("Workflow not configured. Call configure() first.");
        return;
    }
    
    _logger.info("Starting workflow execution");
    _logger.info("Input file: " + _inputFile);
    _logger.info("Tree name: " + _treeName);
    
    try {
        // Open input file
        DataReader reader(_inputFile, _treeName);
        
        _processedEvents = 0;
        int eventCounter = 0;
        
        // Event loop
        while (reader.nextEvent()) {
            eventCounter++;
            
            // Skip events if requested
            if (eventCounter <= _skipEvents) {
                continue;
            }
            
            // Check max events limit
            if (_maxEvents > 0 && _processedEvents >= _maxEvents) {
                _logger.info("Reached maximum events limit: " + std::to_string(_maxEvents));
                break;
            }
            
            // Convert DataReader event to TPCEvent
            auto event = convertToTPCEvent(reader);
            if (!event) {
                _logger.warning("Failed to convert event " + std::to_string(eventCounter));
                continue;
            }
            
            // Process event with all tasks
            for (auto& task : _tasks) {
                try {
                    task->process(event);
                } catch (const std::exception& e) {
                    _logger.error("Task " + task->getName() + " failed: " + e.what());
                }
            }
            
            _processedEvents++;
            
            // Progress reporting
            if (_processedEvents % 100 == 0) {
                _logger.info("Processed " + std::to_string(_processedEvents) + " events");
            }
        }
        
        _totalEvents = eventCounter;
        
    } catch (const std::exception& e) {
        _logger.error("Workflow execution failed: " + std::string(e.what()));
    }
    
    _logger.info("Workflow execution complete");
    printStatistics();
}

void TPCWorkflow::finalize() {
    _logger.info("Finalizing workflow");
    
    // Finalize all tasks
    for (auto& task : _tasks) {
        try {
            _logger.info("Finalizing task: " + task->getName());
            task->finalize();
        } catch (const std::exception& e) {
            _logger.error("Task " + task->getName() + " finalization failed: " + e.what());
        }
    }
    
    _logger.info("Workflow finalization complete");
}

std::shared_ptr<TPCEvent> TPCWorkflow::convertToTPCEvent(DataReader& reader) {
    // Create new TPCEvent
    auto event = std::make_shared<TPCEvent>(0, 0); // Event ID will be set later
    
    // Convert hits from DataReader format
    auto& maxA = reader.getAmplitudeMax();
    auto& maxT = reader.getTimeMax();
    auto& clustID = reader.getClusters();
    auto& padStatus = reader.getPadStatus();
    
    // Create hits
    for (int k = 0; k < PADS; k++) {
        if (padStatus[k] == 1 && maxA[k] > 0) {
            int padX = XFrompad(k);
            int padY = YFrompad(k);
            
            auto hit = std::make_shared<TPCHit>(padX, padY, maxT[k], maxA[k]);
            hit->setStatus(padStatus[k]);
            hit->setId(k);
            
            event->addHit(hit);
        }
    }
    
    // Create clusters (simplified - in real implementation you'd use the clustering task)
    std::map<int, std::vector<std::shared_ptr<TPCHit>>> clusterMap;
    for (const auto& hit : event->getHits()) {
        int clusterID = clustID[hit->getId()];
        if (clusterID > 0) {
            clusterMap[clusterID].push_back(hit);
        }
    }
    
    for (const auto& [clusterID, hits] : clusterMap) {
        auto cluster = std::make_shared<TPCCluster>();
        cluster->setId(clusterID);
        
        for (auto& hit : hits) {
            cluster->addHit(hit);
        }
        
        cluster->calculateProperties();
        event->addCluster(cluster);
    }
    
    // Set event type from DataReader
    event->setEventType(static_cast<EventType>(reader.getEventType()));
    
    // Calculate event properties
    event->calculateEventProperties();
    
    return event;
}

void TPCWorkflow::printStatistics() {
    _logger.info("=== Workflow Statistics ===");
    _logger.info("Total events in file: " + std::to_string(_totalEvents));
    _logger.info("Events processed: " + std::to_string(_processedEvents));
    _logger.info("Events skipped: " + std::to_string(_skipEvents));
    
    if (_totalEvents > 0) {
        double efficiency = static_cast<double>(_processedEvents) / _totalEvents * 100.0;
        _logger.info("Processing efficiency: " + std::to_string(efficiency) + "%");
    }
    
    _logger.info("Tasks executed: " + std::to_string(_tasks.size()));
    for (const auto& task : _tasks) {
        _logger.info("  - " + task->getName());
    }
    _logger.info("===========================");
}

// ===================================================================
// Predefined workflow setups
// ===================================================================

void TPCWorkflow::setupBasicAnalysis() {
    _logger.info("Setting up basic analysis workflow");
    
    addTask(std::make_shared<HitFinderTask>());
    addTask(std::make_shared<ClusteringTask>());
    addTask(std::make_shared<TrackReconstructionTask>());
    addTask(std::make_shared<EventClassificationTask>());
}

void TPCWorkflow::setupDriftVelocityAnalysis() {
    _logger.info("Setting up drift velocity analysis workflow");
    
    setupBasicAnalysis();
    addTask(std::make_shared<DriftVelocityTask>("drift_velocity_results.root"));
}

void TPCWorkflow::setupChargeAnalysis() {
    _logger.info("Setting up charge analysis workflow");
    
    setupBasicAnalysis();
    addTask(std::make_shared<ChargeAnalysisTask>("charge_analysis_results.root"));
}

void TPCWorkflow::setupLaserAnalysis() {
    _logger.info("Setting up laser analysis workflow");
    
    addTask(std::make_shared<HitFinderTask>());
    addTask(std::make_shared<LaserAnalysisTask>("laser_analysis_results.root"));
}

void TPCWorkflow::setupTrackAnalysis() {
    _logger.info("Setting up track analysis workflow");
    
    setupBasicAnalysis();
    addTask(std::make_shared<TrackAnalysisTask>("track_analysis_results.root"));
}

void TPCWorkflow::setupVisualization() {
    _logger.info("Setting up visualization workflow");
    
    setupBasicAnalysis();
    addTask(std::make_shared<VisualizationTask>("event_displays"));
}

void TPCWorkflow::setupFullAnalysis() {
    _logger.info("Setting up full analysis workflow");
    
    setupBasicAnalysis();
    addTask(std::make_shared<DriftVelocityTask>("full_drift_velocity.root"));
    addTask(std::make_shared<ChargeAnalysisTask>("full_charge_analysis.root"));
    addTask(std::make_shared<TrackAnalysisTask>("full_track_analysis.root"));
}

// ===================================================================
// TPCWorkflowUtils namespace implementation (stubs)
// ===================================================================

namespace TPCWorkflowUtils {

TPCWorkflow loadWorkflowFromConfig(const std::string& configFile) {
    // TODO: Implement JSON parsing
    // For now, return a basic workflow
    TPCWorkflow workflow;
    workflow.setupBasicAnalysis();
    return workflow;
}

void saveWorkflowConfig(const TPCWorkflow& workflow, const std::string& configFile) {
    // TODO: Implement JSON writing
    std::cout << "Saving workflow config to " << configFile << " (not implemented yet)" << std::endl;
}

std::vector<std::shared_ptr<TPCTaskBase>> createMuonAnalysisChain() {
    std::vector<std::shared_ptr<TPCTaskBase>> tasks;
    tasks.push_back(std::make_shared<HitFinderTask>());
    tasks.push_back(std::make_shared<ClusteringTask>());
    tasks.push_back(std::make_shared<TrackReconstructionTask>());
    
    auto trackTask = std::make_shared<TrackAnalysisTask>("muon_analysis.root");
    trackTask->setTargetTrackType(TPCTrack::TrackType::Muon);
    tasks.push_back(trackTask);
    
    return tasks;
}

std::vector<std::shared_ptr<TPCTaskBase>> createAlphaAnalysisChain() {
    std::vector<std::shared_ptr<TPCTaskBase>> tasks;
    tasks.push_back(std::make_shared<HitFinderTask>());
    tasks.push_back(std::make_shared<ClusteringTask>());
    tasks.push_back(std::make_shared<ChargeAnalysisTask>("alpha_analysis.root"));
    return tasks;
}

std::vector<std::shared_ptr<TPCTaskBase>> createLaserAnalysisChain() {
    std::vector<std::shared_ptr<TPCTaskBase>> tasks;
    tasks.push_back(std::make_shared<HitFinderTask>());
    tasks.push_back(std::make_shared<LaserAnalysisTask>("laser_analysis.root"));
    return tasks;
}

std::vector<std::shared_ptr<TPCTaskBase>> createKinkAnalysisChain() {
    // TODO: Implement kink analysis
    std::vector<std::shared_ptr<TPCTaskBase>> tasks;
    tasks.push_back(std::make_shared<HitFinderTask>());
    tasks.push_back(std::make_shared<ClusteringTask>());
    tasks.push_back(std::make_shared<TrackReconstructionTask>());
    return tasks;
}

std::shared_ptr<TPCTaskBase> createQualityControlTask() {
    // TODO: Implement quality control task
    return std::make_shared<HitFinderTask>(); // Placeholder
}

std::shared_ptr<TPCTaskBase> createCalibrationTask() {
    // TODO: Implement calibration task
    return std::make_shared<HitFinderTask>(); // Placeholder
}

} // namespace TPCWorkflowUtils
