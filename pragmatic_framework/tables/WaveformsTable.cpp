#include "WaveformsTable.hh"
#include <algorithm>
#include <cmath>
#include <iomanip>


std::vector<double> WaveformsTable::getFullWaveform(size_t wfIndex, int totalSamples) const {
    std::vector<double> fullWaveform(totalSamples, 0.0);
    
    if (wfIndex >= _samples.size()) return fullWaveform;
    
    const auto& samples = _samples[wfIndex];
    const auto& timeIndices = _timeIndices[wfIndex];
    
    // Ricostruisci inserendo sample ai giusti indici temporali
    for (size_t i = 0; i < samples.size() && i < timeIndices.size(); ++i) {
        int timeIndex = timeIndices[i];
        if (timeIndex >= 0 && timeIndex < totalSamples) {
            fullWaveform[timeIndex] = static_cast<double>(samples[i]);
        }
    }
    
    return fullWaveform;
}

std::vector<size_t> WaveformsTable::findWaveformsInEvent(int eventId) const {
    std::vector<size_t> result;
    for (size_t i = 0; i < _eventId.size(); ++i) {
        if (_eventId[i] == eventId) {
            result.push_back(i);
        }
    }
    return result;
}

void WaveformsTable::printInfo() const {
    std::cout << "=== WaveformsTable Info ===" << std::endl;
    std::cout << "Total waveforms: " << size() << std::endl;
    
    if (empty()) {
        std::cout << "Table is empty!" << std::endl;
        return;
    }
    
    // Statistiche compressione
    size_t totalCompressedSamples = 0;
    size_t totalOriginalSamples = size() * TPCConstants::SAMPLES;
    
    for (const auto& samples : _samples) {
        totalCompressedSamples += samples.size();
    }
    
    double compressionRatio = static_cast<double>(totalOriginalSamples) / totalCompressedSamples;
    std::cout << "Compression ratio: " << std::fixed << std::setprecision(1) 
              << compressionRatio << "x" << std::endl;
    
    // Range eventi e pad
    if (!_eventId.empty()) {
        int minEvent = *std::min_element(_eventId.begin(), _eventId.end());
        int maxEvent = *std::max_element(_eventId.begin(), _eventId.end());
        std::cout << "Event range: [" << minEvent << ", " << maxEvent << "]" << std::endl;
    }
    
    if (!_padId.empty()) {
        int minPad = *std::min_element(_padId.begin(), _padId.end());
        int maxPad = *std::max_element(_padId.begin(), _padId.end());
        std::cout << "Pad range: [" << minPad << ", " << maxPad << "]" << std::endl;
    }
}

void WaveformsTable::printWaveform(size_t wfIndex) const {
    if (wfIndex >= size()) {
        std::cout << "Invalid waveform index: " << wfIndex << std::endl;
        return;
    }
    
    auto [x, y] = padIdToCoords(_padId[wfIndex]);
    std::cout << "Waveform " << wfIndex << ":" << std::endl;
    std::cout << "  Event: " << _eventId[wfIndex] << std::endl;
    std::cout << "  Pad: " << _padId[wfIndex] << " (x=" << x << ", y=" << y << ")" << std::endl;
    std::cout << "  Compressed samples: " << _samples[wfIndex].size() << std::endl;
    
    // Mostra primi sample se ci sono
    const auto& samples = _samples[wfIndex];
    const auto& timeIndices = _timeIndices[wfIndex];
    if (!samples.empty()) {
        std::cout << "  First few samples: ";
        size_t showCount = std::min(size_t(5), samples.size());
        for (size_t i = 0; i < showCount; ++i) {
            std::cout << "t" << timeIndices[i] << "=" << samples[i] << " ";
        }
        if (samples.size() > showCount) std::cout << "...";
        std::cout << std::endl;
    }
}

