#ifndef TPC_FRAMEWORK_HH
#define TPC_FRAMEWORK_HH

/// @file TPCFramework.hh
/// @brief Header principale del framework TPC pragmatico
/// 
/// Include questo file per avere accesso a tutti i componenti del framework.
/// Organizzazione pulita e modularità garantita!

// ===== CORE COMPONENTS =====
#include "core/TPCTask.hh"       // Classe base per tutti i task
#include "core/DataManager.hh"   // Gestore centralizzato dei dati
#include "core/Workflow.hh"      // Sistema di workflow modulare
#include "core/TPCConstants.hh"  // Costanti comuni TPC

// ===== TABLES =====
#include "tables/HitsTable.hh"   // Tabella per i hit TPC
#include "tables/WaveformsTable.hh"  // Tabella per waveform compresse
// TODO: Aggiungere altre tabelle
// #include "tables/ClustersTable.hh"
// #include "tables/TracksTable.hh"
// #include "tables/EventsTable.hh"

// ===== TASKS DISPONIBILI =====
#include "tasks/DriftVelocityTask.hh"     // Analisi drift velocity
#include "tasks/HitFinderTask.hh"         // Hit finding da raw data
#include "tasks/LegacyDataReaderTask.hh"  // Caricamento dati legacy
// TODO: Aggiungere altri task
// #include "tasks/ClusteringTask.hh"
// #include "tasks/TrackFindingTask.hh"
// #include "tasks/DLCAnalysisTask.hh"
// #include "tasks/LaserAnalysisTask.hh"

/// @namespace TPCFramework
/// @brief Namespace principale del framework (futuro sviluppo)
/// 
/// Tutti i componenti saranno eventualmente in questo namespace
/// per evitare conflitti di naming
namespace TPCFramework {
    /// @brief Versione del framework
    constexpr const char* VERSION = "1.0.0-pragmatic";
    
    /// @brief Informazioni sul framework
    constexpr const char* DESCRIPTION = "Framework modulare per analisi TPC con approccio 'vagoni del treno'";
    
    /// @brief Autore
    constexpr const char* AUTHOR = "Matteo Morgante & GitHub Copilot";
    
    /// @brief Build system
    constexpr const char* BUILD_SYSTEM = "CMake + Makefile support";
    
    /// @brief Stampa informazioni del framework
    inline void printInfo() {
        std::cout << "🚂 === TPC PRAGMATIC FRAMEWORK ===" << std::endl;
        std::cout << "📋 Versione: " << VERSION << std::endl;
        std::cout << "📝 Descrizione: " << DESCRIPTION << std::endl;
        std::cout << "👨‍💻 Autore: " << AUTHOR << std::endl;
        std::cout << "🏗️ Build: " << BUILD_SYSTEM << std::endl;
        std::cout << "🎯 Design: Workflow modulare con task componibili" << std::endl;
        std::cout << "=================================" << std::endl;
    }
}

#endif // TPC_FRAMEWORK_HH
