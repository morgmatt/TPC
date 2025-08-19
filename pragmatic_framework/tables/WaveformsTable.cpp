#include "WaveformsTable.hh"
#include <algorithm>
#include <cmath>
#include <iomanip>

std::vector<double> WaveformsTable::getFullWaveform(size_t wfIndex, int totalSamples) const {
    std::vector<double> fullWaveform(totalSamples, 0.0);
    
    if (wfIndex >= _samples.size()) return fullWaveform;
    
    const auto& samples = _samples[wfIndex];
    const auto& timeIndices = _timeIndices[wfIndex];
    
    // Reconstruct inserting at the right time indices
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
    logHeader("WaveformsTable Info");
    logInfo("Total waveforms: " + std::to_string(size()));

    if (empty()) {
        logInfo("Table is empty!");
        return;
    }
    
    size_t totalCompressedSamples = 0;
    size_t totalOriginalSamples = size() * TPCConstants::SAMPLES;
    
    for (const auto& samples : _samples) {
        totalCompressedSamples += samples.size();
    }
    
    double compressionRatio = static_cast<double>(totalOriginalSamples) / totalCompressedSamples;
    logInfo("Compression ratio: " + std::to_string(compressionRatio) + "x");

    if (!_eventId.empty()) {
        int minEvent = *std::min_element(_eventId.begin(), _eventId.end());
        int maxEvent = *std::max_element(_eventId.begin(), _eventId.end());
        logInfo("Event range: [" + std::to_string(minEvent) + ", " + std::to_string(maxEvent) + "]");
    }
}

void WaveformsTable::printWaveform(size_t wfIndex) const {
    if (wfIndex >= size()) {
        logError("Invalid waveform index: " + std::to_string(wfIndex));
        return;
    }
    
    auto [x, y] = padIdToCoords(_padId[wfIndex]);
    logInfo("Waveform " + std::to_string(wfIndex) + ":");
    logInfo("  Event: " + std::to_string(_eventId[wfIndex]));
    logInfo("  Pad: " + std::to_string(_padId[wfIndex]) + " (x=" + std::to_string(x) + ", y=" + std::to_string(y) + ")");
    logInfo("  Compressed samples: " + std::to_string(_samples[wfIndex].size()));

    // Show first samples
    const auto& samples = _samples[wfIndex];
    const auto& timeIndices = _timeIndices[wfIndex];
    if (!samples.empty()) {
        logInfo("  First few samples: ");
        size_t showCount = std::min(size_t(5), samples.size());
        for (size_t i = 0; i < showCount; ++i) {
            logInfo("t" + std::to_string(timeIndices[i]) + "=" + std::to_string(samples[i]) + " ");
        }
        if (samples.size() > showCount) logInfo("...");
        std::cout << std::endl;
    }
}

