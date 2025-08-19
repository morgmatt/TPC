#ifndef WAVEFORMS_TABLE_SIMPLE_HH
#define WAVEFORMS_TABLE_SIMPLE_HH

#include <vector>
#include <iostream>
#include "../core/TPCConstants.hh"
#include "../core/Logger.hh"


class WaveformsTable {
private:
    std::vector<int> _eventId;                     // ID evento
    std::vector<int> _padId;                       // ID pad (flat index 0-1151)
    std::vector<std::vector<short>> _samples;      // Sample compressi (solo non-zero)
    std::vector<std::vector<int>> _timeIndices;    // Indici temporali corrispondenti
    
public: 

    // Basic table functions
    WaveformsTable() = default;

    void addWaveform(int eventId, int padId, const std::vector<short>& samples, const std::vector<int>& timeIndices) {
        _eventId.push_back(eventId);
        _padId.push_back(padId);
        _samples.push_back(samples);
        _timeIndices.push_back(timeIndices);
    }

    size_t size() const { 
        return _eventId.size(); 
    }

    bool empty() const { 
        return _eventId.empty(); 
    }

    void clear() {
        _eventId.clear();
        _padId.clear();
        _samples.clear();
        _timeIndices.clear();
    }

    // Data access (all entries)
    const std::vector<int>& eventId() const { return _eventId; }
    const std::vector<int>& padId() const { return _padId; }
    const std::vector<std::vector<short>>& samples() const { return _samples; }
    const std::vector<std::vector<int>>& timeIndices() const { return _timeIndices; }

    // Data access (single entry)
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

    // useful helper functions
    std::vector<double> getFullWaveform(size_t wfIndex, int totalSamples = TPCConstants::SAMPLES) const;
    std::vector<size_t> findWaveformsInEvent(int eventId) const;

    // show the data
    void printInfo() const;
    void printWaveform(size_t wfIndex) const;
};

#endif // WAVEFORMS_TABLE_SIMPLE_HH
