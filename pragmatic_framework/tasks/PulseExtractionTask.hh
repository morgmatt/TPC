#ifndef PULSE_EXTRACTION_TASK_HH
#define PULSE_EXTRACTION_TASK_HH

#include "../core/TPCTask.hh"
#include "../core/DataManager.hh"
#include "../tables/WaveformsTable.hh"
#include "../tables/WaveformQualityTable.hh"
#include "../tables/HitsTable.hh"

#include <vector>
#include <cmath>
#include <algorithm>

/// @brief Task per estrarre pulses/hit dalle waveforms basandosi sulla loro qualità
/// Applica algoritmi diversi a seconda del tipo di waveform
class PulseExtractionTask : public TPCTask {
private:
    Config _config;
    
    // Parametri per l'estrazione dei pulses
    float _minQualityScore;           // Score minimo per processare una waveform
    float _goodWaveformThreshold;     // Threshold per algoritmo standard
    float _saturatedWaveformMethod;   // Metodo per waveforms saturate
    int _peakSearchWindow;            // Finestra per cercare il centro del pulse
    float _pulseIntegrationWindow;    // Finestra per integrare il pulse [ns]
    bool _skipLowQuality;             // Salta waveforms di qualità troppo bassa
    
    // Statistiche estrazione
    int _waveformsProcessed = 0;
    int _pulsesExtracted = 0;
    int _skippedLowQuality = 0;
    int _goodWaveformsProcessed = 0;
    int _saturatedWaveformsProcessed = 0;
    int _noisyWaveformsProcessed = 0;
    int _doublePeakWaveformsProcessed = 0;
    
public:
    /// @brief Costruttore
    PulseExtractionTask() {
        // Parametri di default
        _config.set("min_quality_score", 0.3);        // Score minimo per processare
        _config.set("good_waveform_threshold", 3.0);  // Sigma per threshold su waveforms buone
        _config.set("saturated_waveform_method", 1.0);// Metodo per saturate (0=skip, 1=edge)
        _config.set("peak_search_window", 10);        // ±10 samples per cercare centro
        _config.set("pulse_integration_window", 100.0);// 100 ns di integrazione
        _config.set("skip_low_quality", 1.0);         // Salta waveforms di bassa qualità
    }

    /// @brief Configura la task
    void configure(const Config& config) override {
        _config = config;
        
        _minQualityScore = _config.get<float>("min_quality_score", 0.3f);
        _goodWaveformThreshold = _config.get<float>("good_waveform_threshold", 3.0f);
        _saturatedWaveformMethod = _config.get<float>("saturated_waveform_method", 1.0f);
        _peakSearchWindow = _config.get<int>("peak_search_window", 10);
        _pulseIntegrationWindow = _config.get<float>("pulse_integration_window", 100.0f);
        _skipLowQuality = _config.get<bool>("skip_low_quality", true);
    }

    /// @brief Esegui l'estrazione dei pulses
    void execute(DataManager& dataManager) override;

    /// @brief Stampa statistiche dell'estrazione
    void printStatistics() const;

private:
    /// @brief Estrai pulse da waveform di buona qualità
    bool extractFromGoodWaveform(size_t wfIndex, 
                                const WaveformsTable& waveforms,
                                const WaveformQualityTable& quality,
                                HitsTable& hits);
    
    /// @brief Estrai pulse da waveform saturata
    bool extractFromSaturatedWaveform(size_t wfIndex,
                                     const WaveformsTable& waveforms,
                                     const WaveformQualityTable& quality,
                                     HitsTable& hits);
    
    /// @brief Estrai pulse da waveform con doppio picco
    bool extractFromDoublePeakWaveform(size_t wfIndex,
                                      const WaveformsTable& waveforms,
                                      const WaveformQualityTable& quality,
                                      HitsTable& hits);
    
    /// @brief Estrai pulse da waveform rumorosa (con filtri)
    bool extractFromNoisyWaveform(size_t wfIndex,
                                 const WaveformsTable& waveforms,
                                 const WaveformQualityTable& quality,
                                 HitsTable& hits);
    
    /// @brief Calcola il timing del pulse usando il centro di massa
    float calculatePulseTiming(const std::vector<double>& waveform,
                              int peakPosition, float baseline);
    
    /// @brief Calcola l'ampiezza integrata del pulse
    float calculatePulseAmplitude(const std::vector<double>& waveform,
                                 int centerPosition, float baseline);
    
    /// @brief Converti coordinate pad flat in (x,y)
    std::pair<int, int> flatToXY(int padId);
    
    /// @brief Converti sample index in tempo drift [ns]
    float sampleToTime(int sampleIndex);
};

#endif // PULSE_EXTRACTION_TASK_HH
