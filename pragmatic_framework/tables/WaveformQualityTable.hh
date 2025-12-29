#ifndef WAVEFORM_QUALITY_TABLE_HH
#define WAVEFORM_QUALITY_TABLE_HH

#include <vector>
#include <iostream>
#include <string>
#include <cstdint>

/// @brief Tabella per contenere gli indici di qualità delle waveforms
/// Collega ogni waveform (identificata da global index) ai suoi parametri di qualità
class WaveformQualityTable {
public:
    /// @brief Tipi di qualità delle waveforms
    enum class QualityType {
        GOOD = 0,           // Waveform normale con picco ben definito
        SATURATED = 1,      // Waveform saturata al centro
        NOISY = 2,          // Waveform con troppo rumore
        DOUBLE_PEAK = 3,    // Waveform con due picchi
        BASELINE_SHIFT = 4, // Waveform con baseline spostata
        TOO_SMALL = 5,      // Segnale troppo piccolo rispetto al rumore
        UNKNOWN = 99        // Non classificata o errore
    };

private:
    std::vector<size_t> _waveformIndex;    // Global index della waveform (riferimento a WaveformsTable)
    std::vector<QualityType> _qualityType; // Tipo di qualità
    std::vector<float> _qualityScore;      // Punteggio di qualità [0-1] (1 = ottima qualità)
    std::vector<float> _signalToNoise;     // Rapporto segnale/rumore
    std::vector<float> _peakAmplitude;     // Ampiezza massima del picco [ADC]
    std::vector<float> _baselineRMS;       // RMS della baseline [ADC]
    std::vector<int> _peakPosition;        // Posizione temporale del picco principale [samples]
    std::vector<int> _numPeaks;            // Numero di picchi identificati
    std::vector<bool> _isSaturated;        // Flag saturazione
    
public:
    /// @brief Costruttore
    WaveformQualityTable() = default;

    /// @brief Aggiungi una entry di qualità
    void addQualityEntry(size_t waveformIndex, 
                        QualityType qualityType,
                        float qualityScore,
                        float signalToNoise,
                        float peakAmplitude,
                        float baselineRMS,
                        int peakPosition,
                        int numPeaks = 1,
                        bool isSaturated = false) {
        _waveformIndex.push_back(waveformIndex);
        _qualityType.push_back(qualityType);
        _qualityScore.push_back(qualityScore);
        _signalToNoise.push_back(signalToNoise);
        _peakAmplitude.push_back(peakAmplitude);
        _baselineRMS.push_back(baselineRMS);
        _peakPosition.push_back(peakPosition);
        _numPeaks.push_back(numPeaks);
        _isSaturated.push_back(isSaturated);
    }

    /// @brief Numero di entries
    size_t size() const { 
        return _waveformIndex.size(); 
    }

    /// @brief Tabella vuota?
    bool empty() const { 
        return _waveformIndex.empty(); 
    }

    /// @brief Svuota tutto
    void clear() {
        _waveformIndex.clear();
        _qualityType.clear();
        _qualityScore.clear();
        _signalToNoise.clear();
        _peakAmplitude.clear();
        _baselineRMS.clear();
        _peakPosition.clear();
        _numPeaks.clear();
        _isSaturated.clear();
    }

    // Data access - single entry
    size_t getWaveformIndex(size_t index) const {
        return (index < _waveformIndex.size()) ? _waveformIndex[index] : SIZE_MAX;
    }
    
    QualityType getQualityType(size_t index) const {
        return (index < _qualityType.size()) ? _qualityType[index] : QualityType::UNKNOWN;
    }
    
    float getQualityScore(size_t index) const {
        return (index < _qualityScore.size()) ? _qualityScore[index] : -1.0f;
    }
    
    float getSignalToNoise(size_t index) const {
        return (index < _signalToNoise.size()) ? _signalToNoise[index] : -1.0f;
    }
    
    float getPeakAmplitude(size_t index) const {
        return (index < _peakAmplitude.size()) ? _peakAmplitude[index] : 0.0f;
    }
    
    float getBaselineRMS(size_t index) const {
        return (index < _baselineRMS.size()) ? _baselineRMS[index] : 0.0f;
    }
    
    int getPeakPosition(size_t index) const {
        return (index < _peakPosition.size()) ? _peakPosition[index] : -1;
    }
    
    int getNumPeaks(size_t index) const {
        return (index < _numPeaks.size()) ? _numPeaks[index] : 0;
    }
    
    bool getIsSaturated(size_t index) const {
        return (index < _isSaturated.size()) ? _isSaturated[index] : false;
    }

    // Data access - all entries
    const std::vector<size_t>& waveformIndex() const { return _waveformIndex; }
    const std::vector<QualityType>& qualityType() const { return _qualityType; }
    const std::vector<float>& qualityScore() const { return _qualityScore; }
    const std::vector<float>& signalToNoise() const { return _signalToNoise; }
    const std::vector<float>& peakAmplitude() const { return _peakAmplitude; }
    const std::vector<float>& baselineRMS() const { return _baselineRMS; }
    const std::vector<int>& peakPosition() const { return _peakPosition; }
    const std::vector<int>& numPeaks() const { return _numPeaks; }
    const std::vector<bool>& isSaturated() const { return _isSaturated; }

    // Utility functions
    
    /// @brief Trova tutti gli indici di qualità per waveforms di un determinato tipo
    std::vector<size_t> findByQualityType(QualityType type) const;
    
    /// @brief Trova tutti gli indici di qualità con score sopra una soglia
    std::vector<size_t> findByQualityScore(float minScore) const;
    
    /// @brief Trova la entry di qualità per una specifica waveform
    int findQualityEntry(size_t waveformIndex) const;
    
    /// @brief Converti QualityType in stringa
    static std::string qualityTypeToString(QualityType type);
    
    /// @brief Stampa info della tabella
    void printInfo() const;
    
    /// @brief Stampa dettagli di una entry
    void printEntry(size_t index) const;
    
    /// @brief Stampa statistiche sui tipi di qualità
    void printQualityStatistics() const;
};

#endif // WAVEFORM_QUALITY_TABLE_HH
