#include "WaveformsTable.hh"
#include "../utils/Log.hh"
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
    TPCLogging::logHeader("WaveformsTable Info");
    TPCLogging::logInfo("Total waveforms: " + std::to_string(size()));

    if (empty()) {
        TPCLogging::logInfo("Table is empty!");
        return;
    }
    
    size_t totalCompressedSamples = 0;
    size_t totalOriginalSamples = size() * TPCConstants::SAMPLES;
    
    for (const auto& samples : _samples) {
        totalCompressedSamples += samples.size();
    }
    
    double compressionRatio = static_cast<double>(totalOriginalSamples) / totalCompressedSamples;
    TPCLogging::logInfo("Compression ratio: " + std::to_string(compressionRatio) + "x");

    if (!_eventId.empty()) {
        int minEvent = *std::min_element(_eventId.begin(), _eventId.end());
        int maxEvent = *std::max_element(_eventId.begin(), _eventId.end());
        TPCLogging::logInfo("Event range: [" + std::to_string(minEvent) + ", " + std::to_string(maxEvent) + "]");
    }
}

void WaveformsTable::printWaveform(size_t wfIndex) const {
    if (wfIndex >= size()) {
        TPCLogging::logError("Invalid waveform index: " + std::to_string(wfIndex));
        return;
    }
    
    TPCLogging::logInfo("Waveform " + std::to_string(wfIndex) + ":");
    TPCLogging::logInfo("  Event: " + std::to_string(_eventId[wfIndex]));
    TPCLogging::logInfo("  Pad: " + std::to_string(_padId[wfIndex]));
    TPCLogging::logInfo("  Compressed samples: " + std::to_string(_samples[wfIndex].size()));

    // Show first samples
    const auto& samples = _samples[wfIndex];
    const auto& timeIndices = _timeIndices[wfIndex];
    if (!samples.empty()) {
        TPCLogging::logInfo("  First few samples: ");
        size_t showCount = std::min(size_t(5), samples.size());
        for (size_t i = 0; i < showCount; ++i) {
            TPCLogging::logInfo("    t" + std::to_string(timeIndices[i]) + "=" + std::to_string(samples[i]));
        }
        if (samples.size() > showCount) {
            TPCLogging::logInfo("    ...");
        }
    }
}

