#ifndef WAVEFORM_QUALITY_ANALYSIS_TASK_HH
#define WAVEFORM_QUALITY_ANALYSIS_TASK_HH

#include "../core/TPCTask.hh"
#include "../core/DataManager.hh"
#include "../tables/WaveformsTable.hh"
#include "../tables/WaveformQualityTable.hh"

#include <vector>
#include <cmath>
#include <algorithm>
#include <numeric>

/// @brief Task per analizzare la qualità delle waveforms e assegnare indici di qualità
/// Analizza forma, rumore, saturazione, picchi multipli etc.
class WaveformQualityAnalysisTask : public TPCTask {
private:
    Config _config;
    
    // Parametri configurabili per l'analisi di qualità
    float _minSignalToNoise;      // S/N minimo per considerare buona una waveform
    float _saturationThreshold;   // Soglia ADC per considerare saturazione (es. 4000 ADC)
    float _noiseThreshold;        // Soglia RMS per considerare troppo rumorosa
    int _baselineSamples;         // Numero di campioni per calcolare baseline (dall'inizio)
    int _minPeakDistance;         // Distanza minima tra picchi per considerarli separati
    float _peakFindingThreshold;  // Soglia per trovare picchi (multipli di sigma)
    
    // Statistiche dell'analisi
    int _waveformsAnalyzed = 0;
    int _goodWaveforms = 0;
    int _saturatedWaveforms = 0;
    int _noisyWaveforms = 0;
    int _doublePeakWaveforms = 0;
    int _baselineShiftWaveforms = 0;
    int _tooSmallWaveforms = 0;
    
public:
    /// @brief Costruttore
    WaveformQualityAnalysisTask() {
        // Parametri di default per l'analisi di qualità
        _config.set("min_signal_to_noise", 5.0);      // S/N minimo per qualità GOOD
        _config.set("saturation_threshold", 4000.0);  // ADC per saturazione
        _config.set("noise_threshold", 50.0);         // RMS massimo per non essere noisy
        _config.set("baseline_samples", 100);         // Campioni per baseline (primi 100)
        _config.set("min_peak_distance", 20);         // Distanza minima tra picchi
        _config.set("peak_finding_threshold", 3.0);   // Soglia per peak finding (3-sigma)
    }

    /// @brief Configura la task
    void configure(const Config& config) override {
        _config = config;
        
        _minSignalToNoise = _config.get<float>("min_signal_to_noise", 5.0f);
        _saturationThreshold = _config.get<float>("saturation_threshold", 4000.0f);
        _noiseThreshold = _config.get<float>("noise_threshold", 50.0f);
        _baselineSamples = _config.get<int>("baseline_samples", 100);
        _minPeakDistance = _config.get<int>("min_peak_distance", 20);
        _peakFindingThreshold = _config.get<float>("peak_finding_threshold", 3.0f);
    }

    /// @brief Esegui l'analisi di qualità
    void execute(DataManager& dataManager) override;

    /// @brief Stampa statistiche dell'analisi
    void printStatistics() const;

private:
    /// @brief Analizza una singola waveform e determina la sua qualità
    void analyzeWaveform(size_t wfIndex, 
                        const WaveformsTable& waveforms, 
                        WaveformQualityTable& qualityTable);
    
    /// @brief Calcola baseline e RMS da una waveform
    std::pair<float, float> calculateBaseline(const std::vector<double>& waveform, int nSamples);
    
    /// @brief Trova picchi in una waveform
    std::vector<int> findPeaks(const std::vector<double>& waveform, 
                              float baseline, float rms, 
                              float threshold);
    
    /// @brief Calcola il rapporto segnale/rumore
    float calculateSignalToNoise(const std::vector<double>& waveform, 
                                float baseline, float rms);
    
    /// @brief Verifica se la waveform è saturata
    bool checkSaturation(const std::vector<double>& waveform);
    
    /// @brief Calcola uno score di qualità generale [0-1]
    float calculateQualityScore(float snr, bool isSaturated, int numPeaks, 
                               float baselineRMS);
    
    /// @brief Determina il tipo di qualità principale
    WaveformQualityTable::QualityType determineQualityType(
        float snr, bool isSaturated, int numPeaks, 
        float baselineRMS, float qualityScore);
};

#endif // WAVEFORM_QUALITY_ANALYSIS_TASK_HH
