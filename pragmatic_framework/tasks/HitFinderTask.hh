#ifndef HIT_FINDER_TASK_HH
#define HIT_FINDER_TASK_HH

#include "../core/TPCTask.hh"
#include "../core/DataManager.hh"
#include <iostream>
#include <vector>

/// @brief Task esempio per trovare hit dai raw data
/// Mostra come creare un nuovo task nel framework
class HitFinderTask : public TPCTask {
private:
    Config _config;
    
    // Parametri del task
    double _noiseThreshold = 20.0;  // Soglia rumore [ADC]
    int _timeWindow = 100;          // Finestra temporale [ns]
    
    // Statistiche
    int _rawSamplesProcessed = 0;
    int _hitsFound = 0;
    
public:
    /// @brief Costruttore
    HitFinderTask() {
        // Configura parametri di default
        _config.set("noise_threshold", _noiseThreshold);
        _config.set("time_window", static_cast<double>(_timeWindow));
        _config.set("min_amplitude", 50.0);    // Ampiezza minima hit
        _config.set("max_amplitude", 4000.0);  // Ampiezza massima hit
    }

    /// @brief Nome del task
    std::string getName() const override {
        return "HitFinderTask";
    }

    /// @brief Configurazione del task
    void configure(const Config& config) override {
        std::cout << "  ⚙️  Configurando hit finder..." << std::endl;
        
        // Aggiorna parametri dalla configurazione
        _noiseThreshold = _config.get("noise_threshold");
        _timeWindow = static_cast<int>(_config.get("time_window"));
        
        std::cout << "     📋 Soglia rumore: " << _noiseThreshold << " ADC" << std::endl;
        std::cout << "     📋 Finestra temporale: " << _timeWindow << " ns" << std::endl;
        std::cout << "     📋 Range ampiezza: [" << _config.get("min_amplitude") 
                  << ", " << _config.get("max_amplitude") << "] ADC" << std::endl;
    }

    /// @brief Processo principale del task
    void process(DataManager& dataManager) override {
        auto hitsTable = dataManager.getHits();
        
        std::cout << "     📊 Simulando hit finder sui raw data..." << std::endl;
        
        // Simula il processing di raw data (normalmente caricherebbe da file)
        _rawSamplesProcessed = simulateRawDataProcessing(hitsTable);
        
        std::cout << "     ✅ Processati " << _rawSamplesProcessed << " sample raw" << std::endl;
        std::cout << "     🎯 Trovati " << _hitsFound << " nuovi hit" << std::endl;
    }

    /// @brief Finalizzazione del task
    void finalize() override {
        std::cout << "  📊 === RISULTATI HIT FINDER ===" << std::endl;
        std::cout << "     📈 Sample processati: " << _rawSamplesProcessed << std::endl;
        std::cout << "     🎯 Hit trovati: " << _hitsFound << std::endl;
        
        if (_rawSamplesProcessed > 0) {
            double efficiency = (double)_hitsFound / _rawSamplesProcessed * 100.0;
            std::cout << "     ⚡ Efficienza: " << efficiency << "%" << std::endl;
        }
    }

    /// @brief Accesso alla configurazione
    Config& getConfig() { return _config; }

    /// @brief Risultati dell'analisi
    int getRawSamplesProcessed() const { return _rawSamplesProcessed; }
    int getHitsFound() const { return _hitsFound; }

private:
    /// @brief Simula il processing di raw data per trovare hit
    /// @param hitsTable Tabella dove aggiungere i nuovi hit
    /// @return Numero di sample processati
    int simulateRawDataProcessing(std::shared_ptr<HitsTable> hitsTable) {
        double minAmp = _config.get("min_amplitude");
        double maxAmp = _config.get("max_amplitude");
        
        // Simula 1000 sample di raw data
        int samples = 1000;
        _hitsFound = 0;
        
        for (int i = 0; i < samples; ++i) {
            // Simula un sample con rumore + possibile segnale
            double amplitude = _noiseThreshold * 0.5; // Rumore base
            
            // 10% probabilità di avere un hit vero
            if ((i % 10) == 0) {
                amplitude += 100.0 + (i % 200); // Segnale simulato
            }
            
            // Se sopra soglia, è un hit candidato
            if (amplitude > _noiseThreshold && 
                amplitude >= minAmp && 
                amplitude <= maxAmp) {
                
                // Aggiungi hit alla tabella
                int padX = i % 128;  // Distribuzione sui pad
                int padY = i % 64;
                double time = i * 2.5; // Tempo in ns
                int eventId = i / 100; // Un evento ogni 100 sample
                
                hitsTable->addHit(padX, padY, time, amplitude, eventId);
                _hitsFound++;
            }
        }
        
        return samples;
    }
};

#endif // HIT_FINDER_TASK_HH
