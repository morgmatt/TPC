#ifndef WAVEFORMS_TABLE_SIMPLE_HH
#define WAVEFORMS_TABLE_SIMPLE_HH

#include <vector>
#include <iostream>
#include "../core/TPCConstants.hh"

/// @brief Tabella SEMPLICE per waveform TPC
/// Solo i dati essenziali: evento, pad, waveform compressa
/// Analisi future in tabelle separate!
class WaveformsTable {
private:
    std::vector<int> _eventId;                     // ID evento
    std::vector<int> _padId;                       // ID pad (flat index 0-1151)
    std::vector<std::vector<short>> _samples;      // Sample compressi (solo non-zero)
    std::vector<std::vector<int>> _timeIndices;    // Indici temporali corrispondenti
    
    // Costante per compressione
    static constexpr double NOISE_THRESHOLD = TPCConstants::DEFAULT_NOISE_THRESHOLD;

public: 
    /// @brief Costruttore
    WaveformsTable() = default;

    /// @brief Aggiungi waveform già compressa
    void addWaveform(int eventId, int padId, const std::vector<short>& samples, 
                     const std::vector<int>& timeIndices) {
        _eventId.push_back(eventId);
        _padId.push_back(padId);
        _samples.push_back(samples);
        _timeIndices.push_back(timeIndices);
    }

    /// @brief Quante waveform ci sono?
    size_t size() const { 
        return _eventId.size(); 
    }

    /// @brief La tabella è vuota?
    bool empty() const { 
        return _eventId.empty(); 
    }

    /// @brief Svuota tutto
    void clear() {
        _eventId.clear();
        _padId.clear();
        _samples.clear();
        _timeIndices.clear();
    }

    // ===== ACCESSO AI DATI =====
    
    /// @brief Accesso diretto ai vettori
    const std::vector<int>& eventId() const { return _eventId; }
    const std::vector<int>& padId() const { return _padId; }
    const std::vector<std::vector<short>>& samples() const { return _samples; }
    const std::vector<std::vector<int>>& timeIndices() const { return _timeIndices; }

    /// @brief Accesso ai dati di una singola waveform
    int getEventId(size_t wfIndex) const {
        return (wfIndex < _eventId.size()) ? _eventId[wfIndex] : -1;
    }
    
    int getPadId(size_t wfIndex) const {
        return (wfIndex < _padId.size()) ? _padId[wfIndex] : -1;
    }
    
    const std::vector<short>& getSamples(size_t wfIndex) const {
        static std::vector<short> empty;
        return (wfIndex < _samples.size()) ? _samples[wfIndex] : empty;
    }
    
    const std::vector<int>& getTimeIndices(size_t wfIndex) const {
        static std::vector<int> empty;
        return (wfIndex < _timeIndices.size()) ? _timeIndices[wfIndex] : empty;
    }

    /// @brief Ricostruisce waveform completa (decompressione)
    std::vector<double> getFullWaveform(size_t wfIndex, int totalSamples = TPCConstants::SAMPLES) const;

    /// @brief Trova waveform di un evento specifico
    std::vector<size_t> findWaveformsInEvent(int eventId) const;

    /// @brief Stampa informazioni di base
    void printInfo() const;

    /// @brief Stampa dettagli waveform specifica
    void printWaveform(size_t wfIndex) const;

    /// @brief Conversioni coordinate (static utility)
    static std::pair<int,int> padIdToCoords(int padId) {
        return TPCConstants::padIdToCoords(padId);
    }
    
    static int coordsToPadId(int x, int y) {
        return TPCConstants::coordsToPadId(x, y);
    }
};

#endif // WAVEFORMS_TABLE_SIMPLE_HH
