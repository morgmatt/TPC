#include "../core/Workflow.hh"
#include "../tasks/DriftVelocityTask.hh"
#include "../tasks/HitFinderTask.hh"
#include <iostream>
#include <memory>

/// @brief Test completo con multiple task nel workflow
int main() {
    std::cout << "🚂 === TEST WORKFLOW MULTI-TASK ===" << std::endl;
    std::cout << "🎯 Dimostrazione pipeline completa con più vagoni\n" << std::endl;

    // 1. Crea il workflow
    Workflow workflow;

    // 2. Configurazione e aggiunta task
    std::cout << "🔧 Configurando pipeline di analisi..." << std::endl;
    
    // Task 1: Hit Finder (simula lettura raw data)
    auto hitFinderTask = std::make_shared<HitFinderTask>();
    auto& hitConfig = hitFinderTask->getConfig();
    hitConfig.set("noise_threshold", 25.0);    // Soglia personalizzata
    hitConfig.set("min_amplitude", 30.0);      // Range personalizzato
    
    workflow.addTask(hitFinderTask);
    
    // Task 2: Drift Velocity Analysis
    auto driftTask = std::make_shared<DriftVelocityTask>();
    auto& driftConfig = driftTask->getConfig();
    driftConfig.set("voltage_hv", 275.0);         // Setup sperimentale
    driftConfig.set("drift_length", 19.2);        // Geometria detector
    driftConfig.set("amplitude_threshold", 40.0); // Soglia per analisi
    
    workflow.addTask(driftTask);
    
    // TODO: Aggiungi altri task
    // workflow.addTask(std::make_shared<ClusteringTask>());
    // workflow.addTask(std::make_shared<TrackFindingTask>());

    // 3. Mostra pipeline configurata
    workflow.listTasks();

    // 4. Configura tutti i task
    workflow.configure();

    // 5. Esegue il workflow completo
    workflow.run();

    // 6. Finalizza tutti i task
    workflow.finalize();

    // 7. Report finale della pipeline
    std::cout << "\n🎯 === REPORT FINALE PIPELINE ===" << std::endl;
    
    // Hit Finder risultati
    std::cout << "📊 Hit Finder:" << std::endl;
    std::cout << "   - Sample processati: " << hitFinderTask->getRawSamplesProcessed() << std::endl;
    std::cout << "   - Hit trovati: " << hitFinderTask->getHitsFound() << std::endl;
    
    // Drift Velocity risultati  
    std::cout << "📈 Drift Velocity:" << std::endl;
    std::cout << "   - Velocity: " << driftTask->getDriftVelocity() << " cm/µs" << std::endl;
    std::cout << "   - Hit analizzati: " << driftTask->getHitsAnalyzed() << std::endl;
    
    // Stato finale DataManager
    auto dataManager = workflow.getDataManager();
    dataManager->printInfo();

    std::cout << "\n✅ === PIPELINE COMPLETATA ===" << std::endl;
    std::cout << "🚂 Pipeline di " << workflow.getDataManager()->getHits()->size() 
              << " hit processati attraverso " << "2 task modulari!" << std::endl;
    std::cout << "🔧 Aggiungere nuovi task è semplicissimo!" << std::endl;
    
    return 0;
}
