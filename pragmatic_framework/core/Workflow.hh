#ifndef WORKFLOW_HH
#define WORKFLOW_HH

#include "TPCTask.hh"
#include "DataManager.hh"
#include <vector>
#include <memory>
#include <iostream>
#include <chrono>

/// @brief Sistema di workflow per analisi TPC
/// Gestisce una sequenza di task come "vagoni del treno"
class Workflow {
private:
    std::vector<std::shared_ptr<TPCTask>> _tasks;
    std::shared_ptr<DataManager> _dataManager;
    
public:
    /// @brief Costruttore
    Workflow() : _dataManager(std::make_shared<DataManager>()) {}

    /// @brief Accesso al DataManager
    std::shared_ptr<DataManager> getDataManager() { return _dataManager; }

    /// @brief Aggiunge un task al workflow
    /// @param task Task da aggiungere
    void addTask(std::shared_ptr<TPCTask> task) {
        _tasks.push_back(task);
        std::cout << "➕ Aggiunto task: " << task->getName() << std::endl;
    }

    /// @brief Configura tutti i task
    void configure() {
        std::cout << "\n🔧 === CONFIGURAZIONE WORKFLOW ===" << std::endl;
        
        for (auto& task : _tasks) {
            std::cout << "⚙️  Configurando " << task->getName() << "..." << std::endl;
            Config emptyConfig; // Per ora configurazione vuota
            task->configure(emptyConfig);
        }
        
        std::cout << "✅ Configurazione completata\n" << std::endl;
    }

    /// @brief Esegue tutto il workflow
    void run() {
        std::cout << "🚂 === AVVIO WORKFLOW ===" << std::endl;
        std::cout << "📊 Dati disponibili:" << std::endl;
        _dataManager->printInfo();
        
        auto start = std::chrono::high_resolution_clock::now();
        
        // Esegue ogni task in sequenza
        for (size_t i = 0; i < _tasks.size(); ++i) {
            auto& task = _tasks[i];
            
            std::cout << "\n🔄 [" << (i+1) << "/" << _tasks.size() << "] "
                      << "Eseguendo " << task->getName() << "..." << std::endl;
            
            auto taskStart = std::chrono::high_resolution_clock::now();
            
            // Esegue il task passando il DataManager
            task->process(*_dataManager);
            
            auto taskEnd = std::chrono::high_resolution_clock::now();
            auto taskTime = std::chrono::duration_cast<std::chrono::milliseconds>
                           (taskEnd - taskStart).count();
            
            std::cout << "✅ " << task->getName() 
                      << " completato in " << taskTime << " ms" << std::endl;
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        auto totalTime = std::chrono::duration_cast<std::chrono::milliseconds>
                        (end - start).count();
        
        std::cout << "\n🎯 === WORKFLOW COMPLETATO ===" << std::endl;
        std::cout << "⏱️  Tempo totale: " << totalTime << " ms" << std::endl;
        std::cout << "📋 Task eseguiti: " << _tasks.size() << std::endl;
    }

    /// @brief Finalizza tutti i task
    void finalize() {
        std::cout << "\n🏁 === FINALIZZAZIONE ===" << std::endl;
        
        for (auto& task : _tasks) {
            std::cout << "🧹 Finalizzando " << task->getName() << "..." << std::endl;
            task->finalize();
        }
        
        std::cout << "✅ Finalizzazione completata" << std::endl;
    }

    /// @brief Lista i task nel workflow
    void listTasks() const {
        std::cout << "\n📋 === TASK NEL WORKFLOW ===" << std::endl;
        
        if (_tasks.empty()) {
            std::cout << "❌ Nessun task configurato" << std::endl;
            return;
        }
        
        for (size_t i = 0; i < _tasks.size(); ++i) {
            std::cout << "[" << (i+1) << "] " << _tasks[i]->getName() << std::endl;
        }
        
        std::cout << "📊 Totale: " << _tasks.size() << " task" << std::endl;
    }

    /// @brief Rimuove tutti i task
    void clear() {
        _tasks.clear();
        _dataManager->clear();
        std::cout << "🧹 Workflow svuotato" << std::endl;
    }

    /// @brief Carica dati nel DataManager
    void loadData(const std::string& inputFile) {
        std::cout << "📁 Caricamento dati da: " << inputFile << std::endl;
        _dataManager->loadFromFile(inputFile);
    }

    /// @brief Salva risultati dal DataManager
    void saveResults(const std::string& outputFile) {
        std::cout << "💾 Salvataggio risultati su: " << outputFile << std::endl;
        _dataManager->saveToFile(outputFile);
    }
};

#endif // WORKFLOW_HH
