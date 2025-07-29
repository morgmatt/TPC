#include "TPCWorkflow.hh"
#include "TPCObjects.hh"
#include "TPCTasks.hh"
#include <iostream>
#include <memory>

// ===================================================================
// Example usage of the new TPC Analysis Framework
// ===================================================================

int main_driftVelocity(const std::string& filename) {
    std::cout << "=== Drift Velocity Analysis ===" << std::endl;
    
    // Create and configure workflow
    auto workflow = TPCWorkflow::createDriftVelocityWorkflow(filename);
    workflow.setLogLevel(LogLevel::INFO);
    
    // Configure and run
    workflow.configure();
    workflow.run();
    workflow.finalize();
    
    std::cout << "Processed " << workflow.getProcessedEvents() << " events" << std::endl;
    return 0;
}

int main_chargeAnalysis(const std::string& filename) {
    std::cout << "=== Charge Analysis (DLC Gain) ===" << std::endl;
    
    auto workflow = TPCWorkflow::createChargeAnalysisWorkflow(filename);
    workflow.setLogLevel(LogLevel::INFO);
    
    workflow.configure();
    workflow.run();
    workflow.finalize();
    
    std::cout << "Processed " << workflow.getProcessedEvents() << " events" << std::endl;
    return 0;
}

int main_laserAnalysis(const std::string& filename) {
    std::cout << "=== Laser Analysis ===" << std::endl;
    
    auto workflow = TPCWorkflow::createLaserAnalysisWorkflow(filename);
    workflow.setLogLevel(LogLevel::INFO);
    
    workflow.configure();
    workflow.run();
    workflow.finalize();
    
    std::cout << "Processed " << workflow.getProcessedEvents() << " events" << std::endl;
    return 0;
}

int main_trackAnalysis(const std::string& filename) {
    std::cout << "=== Track Analysis ===" << std::endl;
    
    auto workflow = TPCWorkflow::createTrackAnalysisWorkflow(filename);
    workflow.setLogLevel(LogLevel::INFO);
    
    workflow.configure();
    workflow.run();
    workflow.finalize();
    
    std::cout << "Processed " << workflow.getProcessedEvents() << " events" << std::endl;
    return 0;
}

int main_visualization(const std::string& filename, int maxEvents = 10) {
    std::cout << "=== Event Visualization ===" << std::endl;
    
    auto workflow = TPCWorkflow::createVisualizationWorkflow(filename, maxEvents);
    workflow.setLogLevel(LogLevel::INFO);
    
    workflow.configure();
    workflow.run();
    workflow.finalize();
    
    std::cout << "Visualized " << workflow.getProcessedEvents() << " events" << std::endl;
    return 0;
}

int main_customWorkflow(const std::string& filename) {
    std::cout << "=== Custom Analysis Workflow ===" << std::endl;
    
    // Create custom workflow
    TPCWorkflow workflow;
    workflow.setInputFile(filename);
    workflow.setLogLevel(LogLevel::INFO);
    
    // Add specific tasks
    workflow.addTask(std::make_shared<HitFinderTask>());
    workflow.addTask(std::make_shared<ClusteringTask>());
    workflow.addTask(std::make_shared<TrackReconstructionTask>());
    workflow.addTask(std::make_shared<EventClassificationTask>());
    
    // Add analysis tasks based on event type
    auto driftTask = std::make_shared<DriftVelocityTask>("custom_drift.root");
    auto chargeTask = std::make_shared<ChargeAnalysisTask>("custom_charge.root");
    auto trackTask = std::make_shared<TrackAnalysisTask>("custom_tracks.root");
    
    workflow.addTask(driftTask);
    workflow.addTask(chargeTask);
    workflow.addTask(trackTask);
    
    // Configure and run
    workflow.configure();
    workflow.run();
    workflow.finalize();
    
    std::cout << "Processed " << workflow.getProcessedEvents() << " events" << std::endl;
    return 0;
}

int main_fullAnalysis(const std::string& filename) {
    std::cout << "=== Full TPC Analysis ===" << std::endl;
    
    TPCWorkflow workflow;
    workflow.setInputFile(filename);
    workflow.setLogLevel(LogLevel::INFO);
    workflow.setupFullAnalysis();
    
    workflow.configure();
    workflow.run();
    workflow.finalize();
    
    std::cout << "Full analysis completed!" << std::endl;
    std::cout << "Processed " << workflow.getProcessedEvents() << " events" << std::endl;
    return 0;
}

// Example of analyzing different types of objects
int main_objectSpecificAnalysis(const std::string& filename) {
    std::cout << "=== Object-Specific Analysis ===" << std::endl;
    
    // 1. Muon track analysis
    {
        TPCWorkflow muonWorkflow;
        muonWorkflow.setInputFile(filename);
        muonWorkflow.setupTrackAnalysis();
        
        // Configure for muon-specific analysis
        auto trackTask = std::static_pointer_cast<TrackAnalysisTask>(
            muonWorkflow.getTask("TrackAnalysis"));
        if (trackTask) {
            trackTask->setTargetTrackType(TPCTrack::TrackType::Muon);
            trackTask->setOutputFile("muon_analysis.root");
        }
        
        muonWorkflow.configure();
        muonWorkflow.run();
        muonWorkflow.finalize();
    }
    
    // 2. Alpha particle analysis
    {
        TPCWorkflow alphaWorkflow;
        alphaWorkflow.setInputFile(filename);
        alphaWorkflow.setupChargeAnalysis();
        
        auto chargeTask = std::static_pointer_cast<ChargeAnalysisTask>(
            alphaWorkflow.getTask("ChargeAnalysis"));
        if (chargeTask) {
            chargeTask->setOutputFile("alpha_analysis.root");
        }
        
        alphaWorkflow.configure();
        alphaWorkflow.run();
        alphaWorkflow.finalize();
    }
    
    // 3. Laser beam analysis
    {
        TPCWorkflow laserWorkflow;
        laserWorkflow.setInputFile(filename);
        laserWorkflow.setupLaserAnalysis();
        
        auto laserTask = std::static_pointer_cast<LaserAnalysisTask>(
            laserWorkflow.getTask("LaserAnalysis"));
        if (laserTask) {
            laserTask->setLaserParameters(150.0, 30.0); // Expected time and window
            laserTask->setOutputFile("laser_analysis.root");
        }
        
        laserWorkflow.configure();
        laserWorkflow.run();
        laserWorkflow.finalize();
    }
    
    std::cout << "Object-specific analysis completed!" << std::endl;
    return 0;
}

// Main function to demonstrate usage
int main(int argc, char** argv) {
    if (argc < 3) {
        std::cout << "Usage: " << argv[0] << " <analysis_type> <input_file>" << std::endl;
        std::cout << "Analysis types:" << std::endl;
        std::cout << "  drift       - Drift velocity analysis" << std::endl;
        std::cout << "  charge      - Charge analysis (DLC gain)" << std::endl;
        std::cout << "  laser       - Laser analysis" << std::endl;
        std::cout << "  tracks      - Track analysis" << std::endl;
        std::cout << "  visualize   - Event visualization" << std::endl;
        std::cout << "  custom      - Custom workflow example" << std::endl;
        std::cout << "  full        - Full analysis chain" << std::endl;
        std::cout << "  objects     - Object-specific analysis" << std::endl;
        return 1;
    }
    
    std::string analysisType = argv[1];
    std::string inputFile = argv[2];
    
    try {
        if (analysisType == "drift") {
            return main_driftVelocity(inputFile);
        } else if (analysisType == "charge") {
            return main_chargeAnalysis(inputFile);
        } else if (analysisType == "laser") {
            return main_laserAnalysis(inputFile);
        } else if (analysisType == "tracks") {
            return main_trackAnalysis(inputFile);
        } else if (analysisType == "visualize") {
            int maxEvents = (argc > 3) ? std::atoi(argv[3]) : 10;
            return main_visualization(inputFile, maxEvents);
        } else if (analysisType == "custom") {
            return main_customWorkflow(inputFile);
        } else if (analysisType == "full") {
            return main_fullAnalysis(inputFile);
        } else if (analysisType == "objects") {
            return main_objectSpecificAnalysis(inputFile);
        } else {
            std::cerr << "Unknown analysis type: " << analysisType << std::endl;
            return 1;
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
