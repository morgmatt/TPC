#include "WaveformQualityTable.hh"
#include <algorithm>
#include <iomanip>
#include <map>

std::vector<size_t> WaveformQualityTable::findByQualityType(QualityType type) const {
    std::vector<size_t> indices;
    for (size_t i = 0; i < _qualityType.size(); ++i) {
        if (_qualityType[i] == type) {
            indices.push_back(i);
        }
    }
    return indices;
}

std::vector<size_t> WaveformQualityTable::findByQualityScore(float minScore) const {
    std::vector<size_t> indices;
    for (size_t i = 0; i < _qualityScore.size(); ++i) {
        if (_qualityScore[i] >= minScore) {
            indices.push_back(i);
        }
    }
    return indices;
}

int WaveformQualityTable::findQualityEntry(size_t waveformIndex) const {
    auto it = std::find(_waveformIndex.begin(), _waveformIndex.end(), waveformIndex);
    if (it != _waveformIndex.end()) {
        return static_cast<int>(std::distance(_waveformIndex.begin(), it));
    }
    return -1;
}

std::string WaveformQualityTable::qualityTypeToString(QualityType type) {
    switch (type) {
        case QualityType::GOOD:           return "GOOD";
        case QualityType::SATURATED:      return "SATURATED";
        case QualityType::NOISY:          return "NOISY";
        case QualityType::DOUBLE_PEAK:    return "DOUBLE_PEAK";
        case QualityType::BASELINE_SHIFT: return "BASELINE_SHIFT";
        case QualityType::TOO_SMALL:      return "TOO_SMALL";
        case QualityType::UNKNOWN:        return "UNKNOWN";
        default:                          return "INVALID";
    }
}

void WaveformQualityTable::printInfo() const {
    std::cout << "\n=== Waveform Quality Table Info ===\n";
    std::cout << "Total entries: " << size() << "\n";
    
    if (empty()) {
        std::cout << "Table is empty!\n";
        return;
    }
    
    // Statistiche generali
    float avgScore = 0.0f;
    float avgSNR = 0.0f;
    int totalSaturated = 0;
    
    for (size_t i = 0; i < size(); ++i) {
        avgScore += _qualityScore[i];
        avgSNR += _signalToNoise[i];
        if (_isSaturated[i]) totalSaturated++;
    }
    
    avgScore /= static_cast<float>(size());
    avgSNR /= static_cast<float>(size());
    
    std::cout << "Average quality score: " << std::fixed << std::setprecision(3) << avgScore << "\n";
    std::cout << "Average S/N ratio: " << std::fixed << std::setprecision(2) << avgSNR << "\n";
    std::cout << "Saturated waveforms: " << totalSaturated << " (" 
              << std::fixed << std::setprecision(1) 
              << (100.0f * totalSaturated / size()) << "%)\n";
    
    printQualityStatistics();
}

void WaveformQualityTable::printEntry(size_t index) const {
    if (index >= size()) {
        std::cout << "Invalid index: " << index << "\n";
        return;
    }
    
    std::cout << "\n--- Quality Entry " << index << " ---\n";
    std::cout << "Waveform index: " << _waveformIndex[index] << "\n";
    std::cout << "Quality type: " << qualityTypeToString(_qualityType[index]) << "\n";
    std::cout << "Quality score: " << std::fixed << std::setprecision(3) << _qualityScore[index] << "\n";
    std::cout << "Signal/Noise: " << std::fixed << std::setprecision(2) << _signalToNoise[index] << "\n";
    std::cout << "Peak amplitude: " << std::fixed << std::setprecision(1) << _peakAmplitude[index] << " ADC\n";
    std::cout << "Baseline RMS: " << std::fixed << std::setprecision(2) << _baselineRMS[index] << " ADC\n";
    std::cout << "Peak position: " << _peakPosition[index] << " samples\n";
    std::cout << "Number of peaks: " << _numPeaks[index] << "\n";
    std::cout << "Is saturated: " << (_isSaturated[index] ? "YES" : "NO") << "\n";
}

void WaveformQualityTable::printQualityStatistics() const {
    std::cout << "\n--- Quality Type Statistics ---\n";
    
    // Conta per ogni tipo
    std::map<QualityType, int> typeCounts;
    for (QualityType type : _qualityType) {
        typeCounts[type]++;
    }
    
    for (const auto& [type, count] : typeCounts) {
        float percentage = 100.0f * count / size();
        std::cout << std::setw(15) << qualityTypeToString(type) << ": " 
                  << std::setw(6) << count << " (" 
                  << std::fixed << std::setprecision(1) << std::setw(5) << percentage 
                  << "%)\n";
    }
}
