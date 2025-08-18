#ifndef DRIFT_VELOCITY_TASK_HH
#define DRIFT_VELOCITY_TASK_HH

#include "../core/TPCTask.hh"
#include "../core/DataManager.hh"
#include <iostream>
#include <vector>
#include <cmath>

/// @brief Task per l'analisi della drift velocity
/// Rimpiazza la funzione originale driftVelocity.cxx
class DriftVelocityTask : public TPCTask {
private:
    Config _config;
    
    // Parametri specifici del task (con valori di default)
    double _voltageHV = 300.0;  // Tensione di drift [V]
    double _pressure = 1.0;     // Pressione [bar]
    double _driftLength = 20.0; // Lunghezza drift [cm]
    
    // Risultati dell'analisi
    double _calculatedVelocity = 0.0;
    int _hitsAnalyzed = 0;
    
public:
    /// @brief Costruttore
    DriftVelocityTask() {
        // Configura parametri di default
        _config.set("voltage_hv", _voltageHV);
        _config.set("pressure", _pressure);
        _config.set("drift_length", _driftLength);
        _config.set("time_window_min", 0.0);     // Finestra temporale [µs]
        _config.set("time_window_max", 1000.0);  // Finestra temporale [µs]
        _config.set("amplitude_threshold", 50.0); // Soglia ampiezza ADC
    }

    /// @brief Nome del task
    std::string getName() const override {
        return "DriftVelocityTask";
    }

    /// @brief Configurazione del task
    void configure(const Config& config) override {
        std::cout << "  ⚙️  Configurando parametri drift velocity..." << std::endl;
        
        // Legge parametri dalla configurazione
        _voltageHV = _config.get("voltage_hv");
        _pressure = _config.get("pressure");
        _driftLength = _config.get("drift_length");
        
        std::cout << "     📋 Tensione HV: " << _voltageHV << " V" << std::endl;
        std::cout << "     📋 Pressione: " << _pressure << " bar" << std::endl;
        std::cout << "     📋 Lunghezza drift: " << _driftLength << " cm" << std::endl;
        std::cout << "     📋 Soglia ampiezza: " << _config.get("amplitude_threshold") << " ADC" << std::endl;
    }

    /// @brief Processo principale del task
    void process(DataManager& dataManager) override {
        auto hitsTable = dataManager.getHits();
        
        if (!hitsTable || hitsTable->size() == 0) {
            std::cout << "     ⚠️  Nessun hit disponibile per l'analisi" << std::endl;
            return;
        }
        
        std::cout << "     📊 Analizzando " << hitsTable->size() << " hit..." << std::endl;
        
        // Analisi semplificata della drift velocity
        _hitsAnalyzed = analyzeDriftVelocity(hitsTable);
        
        std::cout << "     ✅ Analizzati " << _hitsAnalyzed << " hit validi" << std::endl;
        std::cout << "     📈 Drift velocity calcolata: " << _calculatedVelocity << " cm/µs" << std::endl;
        
        // TODO: Aggiungere hit processati a una nuova tabella o aggiornare quella esistente
    }

    /// @brief Finalizzazione del task
    void finalize() override {
        std::cout << "  📊 === RISULTATI DRIFT VELOCITY ===" << std::endl;
        std::cout << "     🎯 Velocity finale: " << _calculatedVelocity << " cm/µs" << std::endl;
        std::cout << "     📋 Hit processati: " << _hitsAnalyzed << std::endl;
        std::cout << "     ⚡ Campo elettrico: " << _voltageHV/_driftLength << " V/cm" << std::endl;
        
        // TODO: Salvare risultati in un file ROOT o tabella dedicata
    }

    /// @brief Accesso alla configurazione
    Config& getConfig() { return _config; }

    /// @brief Risultati dell'analisi
    double getDriftVelocity() const { return _calculatedVelocity; }
    int getHitsAnalyzed() const { return _hitsAnalyzed; }

private:
    /// @brief Analisi effettiva della drift velocity
    /// @param hitsTable Tabella con i hit da analizzare
    /// @return Numero di hit analizzati
    int analyzeDriftVelocity(std::shared_ptr<HitsTable> hitsTable) {
        double timeMin = _config.get("time_window_min");
        double timeMax = _config.get("time_window_max");
        double amplitudeThreshold = _config.get("amplitude_threshold");
        
        int validHits = 0;
        std::vector<double> driftTimes;
        
        // Scorri tutti gli hit
        for (size_t i = 0; i < hitsTable->size(); ++i) {
            double time = hitsTable->time()[i];
            double amplitude = hitsTable->amplitude()[i];
            
            // Filtri di selezione
            if (time < timeMin || time > timeMax) continue;
            if (amplitude < amplitudeThreshold) continue;
            
            // Hit valido per l'analisi
            driftTimes.push_back(time);
            validHits++;
        }
        
        // Calcolo semplificato della drift velocity
        if (!driftTimes.empty()) {
            // Media dei tempi di drift
            double meanTime = 0.0;
            for (double t : driftTimes) {
                meanTime += t;
            }
            meanTime /= driftTimes.size();
            
            // Velocity = distanza / tempo
            _calculatedVelocity = _driftLength / meanTime;
        }
        
        return validHits;
    }
};

#endif // DRIFT_VELOCITY_TASK_HH
