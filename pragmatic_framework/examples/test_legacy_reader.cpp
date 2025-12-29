#include "../TPCFramework.hh"
#include <iostream>
#include <fstream>

/// @brief Esempio di utilizzo del LegacyDataReaderTask
/// Mostra come caricare dati dal vecchio formato e convertirli 
/// nella nuova WaveformsTable
int main() {
    std::cout << "=== Test LegacyDataReaderTask ===" << std::endl;
    
    // Crea workflow e data manager
    Workflow workflow;
    // Usa il DataManager del workflow invece di crearne uno locale
    auto dataManager = workflow.getDataManager();
    
    // Crea il task di caricamento legacy
    auto legacyReader = std::make_shared<LegacyDataReaderTask>();
    
    // Configura il task
    auto& config = legacyReader->getConfig();
    
    // CONFIGURAZIONE - modifica questi valori per i tuoi file!
    config.set("input_file", std::string("/path/to/your/root/file.root"));  // ⬅️ MODIFICA QUI
    config.set("tree_name", std::string("events"));                         // o "analyzed"
    config.set("max_events", 10.0);                                        // Leggi solo 10 eventi per test
    config.set("skip_empty_pads", 1.0);                                    // Salta pad vuoti
    config.set("noise_threshold", 5.0);                                    // Soglia compressione
    
    // OPZIONE A: Test con file vero (se esiste)
    std::string testFile = "/home/matteo_morgante/projects/TPC/root_data/muons/R2025_04_01-18_36_01-000.root";
    
    // Verifica se il file esiste
    std::ifstream file(testFile);
    if (file.good()) {
        std::cout << "📁 Trovato file di test: " << testFile << std::endl;
        config.set("input_file", testFile);
        
        // Configura il task PRIMA di aggiungerlo al workflow
        legacyReader->configure(config);
    }
    
    // Aggiungi task al workflow
    workflow.addTask(legacyReader);
    
    if (file.good()) {
        // Esegui il workflow
        std::cout << std::endl << "🚀 Eseguendo workflow..." << std::endl;
        workflow.run();
        
        // Mostra risultati
        std::cout << std::endl << "📊 Risultati caricamento:" << std::endl;
        dataManager->printInfo();
        
        auto wfTable = dataManager->getWaveforms();
        if (wfTable && !wfTable->empty()) {
            std::cout << std::endl;
            wfTable->printInfo();
            
            // Mostra dettagli di alcune waveform
            std::cout << std::endl << "📋 Dettagli prime waveform:" << std::endl;
            size_t maxShow = std::min(size_t(3), wfTable->size());
            for (size_t i = 0; i < maxShow; ++i) {
                wfTable->printWaveform(i);
                std::cout << std::endl;
            }
        }
        
    } else {
        // OPZIONE B: Test simulato (se non hai file disponibili)
        std::cout << "📁 File di test non trovato, eseguendo test simulato..." << std::endl;
        std::cout << std::endl << "💡 Per testare con dati veri:" << std::endl;
        std::cout << "   1. Modifica 'testFile' nel codice con un percorso valido" << std::endl;
        std::cout << "   2. Assicurati che il file sia in formato ROOT con tree 'events' o 'analyzed'" << std::endl;
        std::cout << "   3. Ricompila ed esegui" << std::endl;
        
        // Test con configurazione base
        std::cout << std::endl << "🧪 Test di configurazione task:" << std::endl;
        legacyReader->configure(config);
        
        std::cout << std::endl << "📋 Configurazione attuale:" << std::endl;
        std::cout << "   Input file: " << config.getString("input_file") << std::endl;
        std::cout << "   Tree name: " << config.getString("tree_name") << std::endl;
        std::cout << "   Max events: " << config.get("max_events") << std::endl;
        std::cout << "   Skip empty: " << (config.get("skip_empty_pads") > 0.5 ? "yes" : "no") << std::endl;
    }
    
    std::cout << std::endl << "✅ Test completato!" << std::endl;
    std::cout << std::endl << "🔄 Prossimi passi:" << std::endl;
    std::cout << "   1. Testa con i tuoi file ROOT legacy" << std::endl;
    std::cout << "   2. Crea un task di analisi che usa la WaveformsTable" << std::endl;
    std::cout << "   3. Collega al tuo workflow di analisi esistente" << std::endl;
    
    return 0;
}
