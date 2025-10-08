#include "WaveformQualityAnalysisTask.hh"
#include "../core/Logger.hh"

#include <iostream>
#include <iomanip>

void WaveformQualityAnalysisTask::execute(DataManager& dataManager) {
    Logger::info("WaveformQualityAnalysisTask", "Starting waveform quality analysis...");
    
    // Accesso alle tabelle
    const auto& waveforms = dataManager.getWaveformsTable();
    auto& qualityTable = dataManager.getWaveformQualityTable();
    
    if (waveforms.empty()) {
        Logger::warning("WaveformQualityAnalysisTask", "No waveforms to analyze!");
        return;
    }
    
    // Reset statistiche
    _waveformsAnalyzed = 0;
    _goodWaveforms = 0;
    _saturatedWaveforms = 0;
    _noisyWaveforms = 0;
    _doublePeakWaveforms = 0;
    _baselineShiftWaveforms = 0;
    _tooSmallWaveforms = 0;
    
    // Svuota la tabella qualità (nel caso di re-run)
    qualityTable.clear();
    
    Logger::info("WaveformQualityAnalysisTask", 
                "Analyzing " + std::to_string(waveforms.size()) + " waveforms...");
    
    // Analizza ogni waveform
    for (size_t wfIndex = 0; wfIndex < waveforms.size(); ++wfIndex) {
        analyzeWaveform(wfIndex, waveforms, qualityTable);
        _waveformsAnalyzed++;
        
        // Progress ogni 1000 waveforms
        if ((_waveformsAnalyzed % 1000) == 0) {
            Logger::info("WaveformQualityAnalysisTask", 
                        "Analyzed " + std::to_string(_waveformsAnalyzed) + 
                        "/" + std::to_string(waveforms.size()) + " waveforms");
        }
    }
    
    Logger::info("WaveformQualityAnalysisTask", "Quality analysis completed!");
    printStatistics();
}

void WaveformQualityAnalysisTask::analyzeWaveform(size_t wfIndex, 
                                                 const WaveformsTable& waveforms, 
                                                 WaveformQualityTable& qualityTable) {
    
    // Ottieni la waveform completa
    std::vector<double> waveform = waveforms.getFullWaveform(wfIndex);
    
    if (waveform.empty()) {
        // Waveform vuota - marca come UNKNOWN
        qualityTable.addQualityEntry(wfIndex, WaveformQualityTable::QualityType::UNKNOWN,
                                   0.0f, 0.0f, 0.0f, 0.0f, -1, 0, false);
        return;
    }
    
    // 1. Calcola baseline e RMS
    auto [baseline, baselineRMS] = calculateBaseline(waveform, _baselineSamples);
    
    // 2. Verifica saturazione
    bool isSaturated = checkSaturation(waveform);
    
    // 3. Trova picchi
    std::vector<int> peaks = findPeaks(waveform, baseline, baselineRMS, _peakFindingThreshold);
    int numPeaks = static_cast<int>(peaks.size());
    
    // 4. Calcola S/N ratio
    float snr = calculateSignalToNoise(waveform, baseline, baselineRMS);
    
    // 5. Trova il picco principale (quello con ampiezza maggiore)
    int mainPeakPos = -1;
    float peakAmplitude = 0.0f;
    
    if (!peaks.empty()) {
        // Trova il picco con ampiezza massima
        for (int peakPos : peaks) {
            float amplitude = std::abs(waveform[peakPos] - baseline);
            if (amplitude > peakAmplitude) {
                peakAmplitude = amplitude;
                mainPeakPos = peakPos;
            }
        }
    }
    
    // 6. Calcola score di qualità generale
    float qualityScore = calculateQualityScore(snr, isSaturated, numPeaks, baselineRMS);
    
    // 7. Determina il tipo di qualità principale
    WaveformQualityTable::QualityType qualityType = 
        determineQualityType(snr, isSaturated, numPeaks, baselineRMS, qualityScore);
    
    // 8. Aggiorna statistiche
    switch (qualityType) {
        case WaveformQualityTable::QualityType::GOOD:           _goodWaveforms++; break;
        case WaveformQualityTable::QualityType::SATURATED:      _saturatedWaveforms++; break;
        case WaveformQualityTable::QualityType::NOISY:          _noisyWaveforms++; break;
        case WaveformQualityTable::QualityType::DOUBLE_PEAK:    _doublePeakWaveforms++; break;
        case WaveformQualityTable::QualityType::BASELINE_SHIFT: _baselineShiftWaveforms++; break;
        case WaveformQualityTable::QualityType::TOO_SMALL:      _tooSmallWaveforms++; break;
        default: break;
    }
    
    // 9. Aggiungi alla tabella qualità
    qualityTable.addQualityEntry(wfIndex, qualityType, qualityScore, snr,
                                peakAmplitude, baselineRMS, mainPeakPos,
                                numPeaks, isSaturated);
}

std::pair<float, float> WaveformQualityAnalysisTask::calculateBaseline(
    const std::vector<double>& waveform, int nSamples) {
    
    if (waveform.empty()) return {0.0f, 0.0f};
    
    // Usa i primi nSamples per calcolare baseline
    int samples = std::min(nSamples, static_cast<int>(waveform.size()));
    
    // Media
    double sum = 0.0;
    for (int i = 0; i < samples; ++i) {
        sum += waveform[i];
    }
    float baseline = static_cast<float>(sum / samples);
    
    // RMS
    double sumSq = 0.0;
    for (int i = 0; i < samples; ++i) {
        double diff = waveform[i] - baseline;
        sumSq += diff * diff;
    }
    float rms = static_cast<float>(std::sqrt(sumSq / samples));
    
    return {baseline, rms};
}

std::vector<int> WaveformQualityAnalysisTask::findPeaks(
    const std::vector<double>& waveform, float baseline, float rms, float threshold) {
    
    std::vector<int> peaks;
    
    if (waveform.size() < 3) return peaks;
    
    float detectionThreshold = baseline + threshold * rms;
    
    // Simple peak finding: cerca massimi locali sopra soglia
    for (size_t i = 1; i < waveform.size() - 1; ++i) {
        if (waveform[i] > detectionThreshold &&
            waveform[i] > waveform[i-1] &&
            waveform[i] > waveform[i+1]) {
            
            // Verifica distanza minima dal picco precedente
            if (peaks.empty() || 
                static_cast<int>(i) - peaks.back() >= _minPeakDistance) {
                peaks.push_back(static_cast<int>(i));
            }
        }
    }
    
    return peaks;
}

float WaveformQualityAnalysisTask::calculateSignalToNoise(
    const std::vector<double>& waveform, float baseline, float rms) {
    
    if (rms <= 0.0f) return 0.0f;
    
    // Trova il massimo segnale
    float maxSignal = 0.0f;
    for (double sample : waveform) {
        float signal = std::abs(static_cast<float>(sample) - baseline);
        if (signal > maxSignal) {
            maxSignal = signal;
        }
    }
    
    return maxSignal / rms;
}

bool WaveformQualityAnalysisTask::checkSaturation(const std::vector<double>& waveform) {
    // Conta quanti campioni sono sopra la soglia di saturazione
    int saturatedSamples = 0;
    for (double sample : waveform) {
        if (sample >= _saturationThreshold) {
            saturatedSamples++;
        }
    }
    
    // Se più di 3 campioni consecutivi sono saturi, considera saturata
    return saturatedSamples >= 3;
}

float WaveformQualityAnalysisTask::calculateQualityScore(
    float snr, bool isSaturated, int numPeaks, float baselineRMS) {
    
    float score = 1.0f;
    
    // Penalità per S/N basso
    if (snr < _minSignalToNoise) {
        score *= (snr / _minSignalToNoise);
    }
    
    // Penalità per saturazione
    if (isSaturated) {
        score *= 0.5f;
    }
    
    // Penalità per picchi multipli
    if (numPeaks > 1) {
        score *= (1.0f / numPeaks);
    }
    
    // Penalità per rumore eccessivo
    if (baselineRMS > _noiseThreshold) {
        score *= (_noiseThreshold / baselineRMS);
    }
    
    // Assicurati che il score sia in [0,1]
    return std::max(0.0f, std::min(1.0f, score));
}

WaveformQualityTable::QualityType WaveformQualityAnalysisTask::determineQualityType(
    float snr, bool isSaturated, int numPeaks, float baselineRMS, float qualityScore) {
    
    // Ordine di priorità per la classificazione
    
    // 1. Se saturata
    if (isSaturated) {
        return WaveformQualityTable::QualityType::SATURATED;
    }
    
    // 2. Se troppo rumorosa
    if (baselineRMS > _noiseThreshold) {
        return WaveformQualityTable::QualityType::NOISY;
    }
    
    // 3. Se S/N troppo basso
    if (snr < (_minSignalToNoise * 0.5f)) {  // Molto sotto soglia
        return WaveformQualityTable::QualityType::TOO_SMALL;
    }
    
    // 4. Se ha picchi multipli
    if (numPeaks > 1) {
        return WaveformQualityTable::QualityType::DOUBLE_PEAK;
    }
    
    // 5. Se baseline shifted (RMS alto ma non classificato come noisy)
    if (baselineRMS > (_noiseThreshold * 0.7f)) {
        return WaveformQualityTable::QualityType::BASELINE_SHIFT;
    }
    
    // 6. Se tutto ok
    if (snr >= _minSignalToNoise && numPeaks == 1) {
        return WaveformQualityTable::QualityType::GOOD;
    }
    
    // Default per casi edge
    return WaveformQualityTable::QualityType::UNKNOWN;
}

void WaveformQualityAnalysisTask::printStatistics() const {
    std::cout << "\n=== Waveform Quality Analysis Statistics ===\n";
    std::cout << "Total waveforms analyzed: " << _waveformsAnalyzed << "\n";
    
    if (_waveformsAnalyzed == 0) return;
    
    auto printCategory = [this](const std::string& name, int count) {
        float percentage = 100.0f * count / _waveformsAnalyzed;
        std::cout << std::setw(20) << name << ": " 
                  << std::setw(6) << count << " (" 
                  << std::fixed << std::setprecision(1) << std::setw(5) << percentage 
                  << "%)\n";
    };
    
    printCategory("GOOD", _goodWaveforms);
    printCategory("SATURATED", _saturatedWaveforms);
    printCategory("NOISY", _noisyWaveforms);
    printCategory("DOUBLE_PEAK", _doublePeakWaveforms);
    printCategory("BASELINE_SHIFT", _baselineShiftWaveforms);
    printCategory("TOO_SMALL", _tooSmallWaveforms);
    
    std::cout << "=========================================\n";
}
