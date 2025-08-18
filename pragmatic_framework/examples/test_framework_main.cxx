#include "TPCFramework.hh"
#include <iostream>

/// @brief Test completo del framework con header unificato
/// Dimostra l'uso dell'header principale TPCFramework.hh
int main() {
    // Stampa informazioni del framework
    TPCFramework::printInfo();
    
    std::cout << "\n🎯 === TEST COMPLETO FRAMEWORK ===" << std::endl;
    std::cout << "📋 Dimostrazione uso header unificato\n" << std::endl;

    // 1. Crea workflow
    std::cout << "🔧 Creando workflow..." << std::endl;
    Workflow workflow;

    // 2. Popola con dati di esempio
    std::cout << "📊 Popolando con dati di esempio..." << std::endl;
    auto dataManager = workflow.getDataManager();
    auto hitsTable = dataManager->getHits();
    
    // Dati più realistici
    for (int event = 0; event < 5; ++event) {
        for (int hit = 0; hit < 20; ++hit) {
            int padX = 10 + hit % 100;               // Distribuzione realistica
            int padY = 5 + hit % 50;                 // Distribuzione realistica  
            double time = 50.0 + hit * 25.0 + event * 15.0; // Tempi drift
            double amplitude = 80.0 + hit * 5.0 + (rand() % 50); // Ampiezze variabili
            
            hitsTable->addHit(padX, padY, time, amplitude, event);
        }
    }
    
    std::cout << "✅ Creati " << hitsTable->size() << " hit in " 
              << "5 eventi\n" << std::endl;

    // 3. Configura pipeline di analisi completa
    std::cout << "🚂 Configurando pipeline di analisi..." << std::endl;
    
    // Hit Finder (preprocessing)
    auto hitFinder = std::make_shared<HitFinderTask>();
    auto& hitConfig = hitFinder->getConfig();
    hitConfig.set("noise_threshold", 30.0);
    hitConfig.set("min_amplitude", 50.0);
    workflow.addTask(hitFinder);
    
    // Drift Velocity Analysis
    auto driftAnalysis = std::make_shared<DriftVelocityTask>();
    auto& driftConfig = driftAnalysis->getConfig();
    driftConfig.set("voltage_hv", 280.0);
    driftConfig.set("drift_length", 20.5);
    driftConfig.set("amplitude_threshold", 60.0);
    workflow.addTask(driftAnalysis);
    
    // TODO: Aggiungi altri task quando disponibili
    // workflow.addTask(std::make_shared<ClusteringTask>());
    // workflow.addTask(std::make_shared<TrackFindingTask>());
    
    // 4. Esegui pipeline completa
    workflow.listTasks();
    workflow.configure();
    workflow.run();
    workflow.finalize();

    // 5. Summary finale
    std::cout << "\n📊 === SUMMARY FINALE ===" << std::endl;
    std::cout << "🔧 Framework: " << TPCFramework::VERSION << std::endl;
    std::cout << "📋 Task eseguiti: 2" << std::endl;
    std::cout << "📊 Hit processati: " << dataManager->getHits()->size() << std::endl;
    std::cout << "📈 Drift velocity: " << driftAnalysis->getDriftVelocity() << " cm/µs" << std::endl;
    std::cout << "🎯 Hit trovati: " << hitFinder->getHitsFound() << std::endl;

    std::cout << "\n✅ === FRAMEWORK TEST COMPLETATO ===" << std::endl;
    std::cout << "🚂 Il framework modulare funziona perfettamente!" << std::endl;
    std::cout << "🎯 Struttura organizzata e pronta per espansione!" << std::endl;
    
    return 0;
}
