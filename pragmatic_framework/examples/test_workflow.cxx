#include "../core/Workflow.hh"
#include "../tasks/DriftVelocityTask.hh"
#include <iostream>
#include <memory>

/// @brief Test del framework pragmatico con workflow "vagoni del treno"
int main() {
    std::cout << "🚂 === TEST PRAGMATIC FRAMEWORK ===" << std::endl;
    std::cout << "🎯 Dimostrazione workflow con task modulari\n" << std::endl;

    // 1. Crea il workflow
    Workflow workflow;
    
    // 2. Crea alcuni dati di test
    auto dataManager = workflow.getDataManager();
    auto hitsTable = dataManager->getHits();
    
    std::cout << "📊 Creando dati di test..." << std::endl;
    
    // Simula alcuni hit con tempi di drift realistici
    for (int event = 0; event < 3; ++event) {
        for (int hit = 0; hit < 10; ++hit) {
            double time = 100.0 + hit * 50.0 + event * 20.0; // Tempi crescenti
            double amplitude = 100.0 + hit * 10.0;           // Ampiezze crescenti
            int padX = hit % 128;                              // Distribuzione su pad X
            int padY = hit % 64;                               // Distribuzione su pad Y
            
            hitsTable->addHit(padX, padY, time, amplitude, event);
        }
    }
    
    std::cout << "✅ Creati " << hitsTable->size() << " hit di test\n" << std::endl;

    // 3. Crea e configura i task
    std::cout << "🔧 Configurando task..." << std::endl;
    
    // Task per drift velocity
    auto driftTask = std::make_shared<DriftVelocityTask>();
    
    // Personalizza configurazione del task
    auto& config = driftTask->getConfig();
    config.set("voltage_hv", 250.0);      // Tensione personalizzata
    config.set("drift_length", 18.5);     // Lunghezza personalizzata
    config.set("amplitude_threshold", 80.0); // Soglia personalizzata
    
    // Aggiunge task al workflow
    workflow.addTask(driftTask);
    
    // TODO: Aggiungere altri task esempio
    // workflow.addTask(std::make_shared<HitFinderTask>());
    // workflow.addTask(std::make_shared<ClusteringTask>());
    
    // 4. Lista task configurati
    workflow.listTasks();

    // 5. Configura tutti i task
    workflow.configure();

    // 6. Esegue il workflow completo
    workflow.run();

    // 7. Finalizza
    workflow.finalize();

    // 8. Risultati finali
    std::cout << "\n🎯 === RISULTATI FINALI ===" << std::endl;
    std::cout << "📈 Drift velocity: " << driftTask->getDriftVelocity() << " cm/µs" << std::endl;
    std::cout << "📊 Hit analizzati: " << driftTask->getHitsAnalyzed() << std::endl;
    
    dataManager->printInfo();

    std::cout << "\n✅ === TEST COMPLETATO ===" << std::endl;
    std::cout << "🚂 Il workflow funziona come treno con vagoni modulari!" << std::endl;
    
    return 0;
}
