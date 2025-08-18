#ifndef HITS_TABLE_SIMPLE_HH
#define HITS_TABLE_SIMPLE_HH

#include <vector>
#include <string>
#include <iostream>

/// @brief Versione SUPER SEMPLICE della tabella hit
/// Solo quello che serve per iniziare a capire
class HitsTable {
private:
    // I dati più essenziali di un hit TPC
    std::vector<int> _padX;        // Coordinate pad X
    std::vector<int> _padY;        // Coordinate pad Y  
    std::vector<float> _time;      // Tempo drift [ns]
    std::vector<float> _amplitude; // Ampiezza segnale [ADC]
    std::vector<int> _eventId;     // ID evento di appartenenza

public:
    /// @brief Costruttore - non fa nulla di speciale
    HitsTable() = default;

    /// @brief Aggiungi un hit alla tabella
    void addHit(int padX, int padY, float time, float amplitude, int eventId) {
        _padX.push_back(padX);
        _padY.push_back(padY);
        _time.push_back(time);
        _amplitude.push_back(amplitude);
        _eventId.push_back(eventId);
    }

    /// @brief Quanti hit ci sono?
    size_t size() const { 
        return _padX.size(); 
    }

    /// @brief La tabella è vuota?
    bool empty() const { 
        return _padX.empty(); 
    }

    /// @brief Svuota tutto
    void clear() {
        _padX.clear();
        _padY.clear();
        _time.clear();
        _amplitude.clear();
        _eventId.clear();
    }

    /// @brief Accesso diretto ai dati (come i tuoi array)
    const std::vector<int>& padX() const { return _padX; }
    const std::vector<int>& padY() const { return _padY; }
    const std::vector<float>& time() const { return _time; }
    const std::vector<float>& amplitude() const { return _amplitude; }
    const std::vector<int>& eventId() const { return _eventId; }

    /// @brief Trova hit di un evento specifico
    /// @param eventId ID dell'evento
    /// @return Vettore di indici degli hit in quell'evento
    std::vector<size_t> findHitsInEvent(int eventId) const {
        std::vector<size_t> result;
        for (size_t i = 0; i < _eventId.size(); ++i) {
            if (_eventId[i] == eventId) {
                result.push_back(i);
            }
        }
        return result;
    }

    /// @brief Trova hit sopra una certa ampiezza
    /// @param threshold Soglia di ampiezza
    /// @return Vettore di indici degli hit sopra soglia
    std::vector<size_t> findHitsAboveThreshold(float threshold) const {
        std::vector<size_t> result;
        for (size_t i = 0; i < _amplitude.size(); ++i) {
            if (_amplitude[i] >= threshold) {
                result.push_back(i);
            }
        }
        return result;
    }

    /// @brief Stampa informazioni di base
    void printInfo() const {
        std::cout << "HitsTable: " << size() << " hit totali" << std::endl;
        
        if (empty()) return;
        
        // Trova min/max ampiezza
        float minAmp = _amplitude[0], maxAmp = _amplitude[0];
        for (float amp : _amplitude) {
            if (amp < minAmp) minAmp = amp;
            if (amp > maxAmp) maxAmp = amp;
        }
        
        std::cout << "  - Ampiezza range: [" << minAmp << ", " << maxAmp << "]" << std::endl;
        
        // Trova range temporale
        float minTime = _time[0], maxTime = _time[0];
        for (float t : _time) {
            if (t < minTime) minTime = t;
            if (t > maxTime) maxTime = t;
        }
        
        std::cout << "  - Tempo range: [" << minTime << ", " << maxTime << "] ns" << std::endl;
    }

    /// @brief Stampa dettagli di un hit specifico
    void printHit(size_t index) const {
        if (index >= size()) {
            std::cout << "Errore: indice " << index << " non valido!" << std::endl;
            return;
        }
        
        std::cout << "Hit " << index << ": "
                  << "pad(" << _padX[index] << "," << _padY[index] << "), "
                  << "time=" << _time[index] << " ns, "
                  << "amp=" << _amplitude[index] << ", "
                  << "event=" << _eventId[index] << std::endl;
    }
};

#endif // HITS_TABLE_SIMPLE_HH
