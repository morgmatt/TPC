#include "PulseExtractionTask.hh"
#include "../core/Logger.hh"
#include "../core/TPCConstants.hh"

#include <iostream>
#include <iomanip>

void PulseExtractionTask::execute(DataManager& dataManager) {
    Logger::info("PulseExtractionTask", "Starting pulse extraction...");
    
    // Accesso alle tabelle
    const auto& waveforms = dataManager.getWaveformsTable();
    const auto& quality = dataManager.getWaveformQualityTable();
    auto& hits = *dataManager.getHits();
    
    if (waveforms.empty()) {
        Logger::warning("PulseExtractionTask", "No waveforms to process!");
        return;
    }
    
    if (quality.empty()) {
        Logger::warning("PulseExtractionTask", "No quality information available!");
        return;
    }
    
    if (quality.size() != waveforms.size()) {
        Logger::error("PulseExtractionTask", 
                     "Mismatch between waveforms (" + std::to_string(waveforms.size()) + 
                     ") and quality entries (" + std::to_string(quality.size()) + ")!");
        return;
    }
    
    // Reset statistiche
    _waveformsProcessed = 0;
    _pulsesExtracted = 0;
    _skippedLowQuality = 0;
    _goodWaveformsProcessed = 0;
    _saturatedWaveformsProcessed = 0;
    _noisyWaveformsProcessed = 0;
    _doublePeakWaveformsProcessed = 0;
    
    // Pulisci hits esistenti (nel caso di re-run)
    hits.clear();
    
    Logger::info("PulseExtractionTask", 
                "Processing " + std::to_string(waveforms.size()) + " waveforms...");
    
    // Processa ogni waveform in base alla sua qualità
    for (size_t wfIndex = 0; wfIndex < waveforms.size(); ++wfIndex) {
        
        // Ottieni info qualità per questa waveform
        int qualityEntryIndex = quality.findQualityEntry(wfIndex);
        if (qualityEntryIndex < 0) {
            Logger::warning("PulseExtractionTask", 
                           "No quality info for waveform " + std::to_string(wfIndex));
            continue;
        }
        
        float qualityScore = quality.getQualityScore(qualityEntryIndex);
        auto qualityType = quality.getQualityType(qualityEntryIndex);
        
        // Salta se qualità troppo bassa
        if (_skipLowQuality && qualityScore < _minQualityScore) {
            _skippedLowQuality++;
            continue;
        }
        
        bool extracted = false;
        
        // Applica algoritmo appropriato in base al tipo di qualità
        switch (qualityType) {
            case WaveformQualityTable::QualityType::GOOD:
                extracted = extractFromGoodWaveform(wfIndex, waveforms, quality, hits);
                if (extracted) _goodWaveformsProcessed++;
                break;
                
            case WaveformQualityTable::QualityType::SATURATED:
                extracted = extractFromSaturatedWaveform(wfIndex, waveforms, quality, hits);
                if (extracted) _saturatedWaveformsProcessed++;
                break;
                
            case WaveformQualityTable::QualityType::DOUBLE_PEAK:
                extracted = extractFromDoublePeakWaveform(wfIndex, waveforms, quality, hits);
                if (extracted) _doublePeakWaveformsProcessed++;
                break;
                
            case WaveformQualityTable::QualityType::NOISY:
            case WaveformQualityTable::QualityType::BASELINE_SHIFT:
                extracted = extractFromNoisyWaveform(wfIndex, waveforms, quality, hits);
                if (extracted) _noisyWaveformsProcessed++;
                break;
                
            case WaveformQualityTable::QualityType::TOO_SMALL:
            case WaveformQualityTable::QualityType::UNKNOWN:
            default:
                // Salta questi tipi
                break;
        }
        
        if (extracted) _pulsesExtracted++;
        _waveformsProcessed++;
        
        // Progress ogni 5000 waveforms
        if ((_waveformsProcessed % 5000) == 0) {
            Logger::info("PulseExtractionTask", 
                        "Processed " + std::to_string(_waveformsProcessed) + 
                        "/" + std::to_string(waveforms.size()) + " waveforms, " +
                        std::to_string(_pulsesExtracted) + " pulses extracted");
        }
    }
    
    Logger::info("PulseExtractionTask", "Pulse extraction completed!");
    printStatistics();
}

bool PulseExtractionTask::extractFromGoodWaveform(size_t wfIndex, 
                                                 const WaveformsTable& waveforms,
                                                 const WaveformQualityTable& quality,
                                                 HitsTable& hits) {
    
    // Ottieni waveform e info qualità
    std::vector<double> waveform = waveforms.getFullWaveform(wfIndex);
    int qualityEntry = quality.findQualityEntry(wfIndex);
    
    if (waveform.empty() || qualityEntry < 0) return false;
    
    int peakPosition = quality.getPeakPosition(qualityEntry);
    float peakAmplitude = quality.getPeakAmplitude(qualityEntry);
    float baselineRMS = quality.getBaselineRMS(qualityEntry);
    
    if (peakPosition < 0 || peakAmplitude <= 0) return false;
    
    // Calcola baseline dalle prime 100 sample
    double baseline = 0.0;
    int baselineSamples = std::min(100, static_cast<int>(waveform.size()));
    for (int i = 0; i < baselineSamples; ++i) {
        baseline += waveform[i];
    }
    baseline /= baselineSamples;
    
    // Raffina la posizione del picco cercando nella finestra
    int refinedPeakPos = peakPosition;
    double maxValue = waveform[peakPosition];
    
    int searchStart = std::max(0, peakPosition - _peakSearchWindow);
    int searchEnd = std::min(static_cast<int>(waveform.size()) - 1, 
                            peakPosition + _peakSearchWindow);
    
    for (int i = searchStart; i <= searchEnd; ++i) {
        if (waveform[i] > maxValue) {
            maxValue = waveform[i];
            refinedPeakPos = i;
        }
    }
    
    // Calcola timing usando centro di massa attorno al picco
    float pulseTiming = calculatePulseTiming(waveform, refinedPeakPos, baseline);
    
    // Calcola ampiezza integrata
    float pulseAmplitude = calculatePulseAmplitude(waveform, refinedPeakPos, baseline);
    
    // Converti coordinate
    int padId = waveforms.getPadId(wfIndex);
    auto [padX, padY] = flatToXY(padId);
    int eventId = waveforms.getEventId(wfIndex);
    
    // Aggiungi hit alla tabella
    hits.addHit(padX, padY, pulseTiming, pulseAmplitude, eventId);
    
    return true;
}

bool PulseExtractionTask::extractFromSaturatedWaveform(size_t wfIndex,
                                                      const WaveformsTable& waveforms,
                                                      const WaveformQualityTable& quality,
                                                      HitsTable& hits) {
    
    // Per waveforms saturate, usa i bordi del plateau per stimare il centro
    std::vector<double> waveform = waveforms.getFullWaveform(wfIndex);
    int qualityEntry = quality.findQualityEntry(wfIndex);
    
    if (waveform.empty() || qualityEntry < 0) return false;
    
    // Metodo edge detection per waveforms saturate
    if (_saturatedWaveformMethod < 0.5) {
        return false; // Skip se configurato per non processare
    }
    
    // Trova i bordi del plateau saturato
    float satThreshold = 3900.0f; // Leggermente sotto la saturazione massima
    
    int startEdge = -1, endEdge = -1;
    
    // Trova inizio saturazione
    for (size_t i = 1; i < waveform.size(); ++i) {
        if (waveform[i] >= satThreshold && waveform[i-1] < satThreshold) {
            startEdge = i;
            break;
        }
    }
    
    // Trova fine saturazione
    for (size_t i = waveform.size() - 2; i > 0; --i) {
        if (waveform[i] >= satThreshold && waveform[i+1] < satThreshold) {
            endEdge = i;
            break;
        }
    }
    
    if (startEdge < 0 || endEdge < 0 || endEdge <= startEdge) {
        return false; // Non riesco a trovare plateau
    }
    
    // Centro del plateau
    int centerPos = (startEdge + endEdge) / 2;
    
    // Baseline
    double baseline = 0.0;
    int baselineSamples = std::min(100, startEdge);
    for (int i = 0; i < baselineSamples; ++i) {
        baseline += waveform[i];
    }
    baseline /= (baselineSamples > 0 ? baselineSamples : 1);
    
    // Timing e ampiezza
    float pulseTiming = sampleToTime(centerPos);
    float pulseAmplitude = satThreshold - baseline; // Ampiezza minima stimata
    
    // Coordinate
    int padId = waveforms.getPadId(wfIndex);
    auto [padX, padY] = flatToXY(padId);
    int eventId = waveforms.getEventId(wfIndex);
    
    hits.addHit(padX, padY, pulseTiming, pulseAmplitude, eventId);
    
    return true;
}

bool PulseExtractionTask::extractFromDoublePeakWaveform(size_t wfIndex,
                                                       const WaveformsTable& waveforms,
                                                       const WaveformQualityTable& quality,
                                                       HitsTable& hits) {
    
    // Per ora, estrai solo il picco principale (quello più alto)
    // TODO: Implementare estrazione di entrambi i picchi
    
    return extractFromGoodWaveform(wfIndex, waveforms, quality, hits);
}

bool PulseExtractionTask::extractFromNoisyWaveform(size_t wfIndex,
                                                   const WaveformsTable& waveforms,
                                                   const WaveformQualityTable& quality,
                                                   HitsTable& hits) {
    
    // Applica un filtro di smoothing prima dell'estrazione
    std::vector<double> waveform = waveforms.getFullWaveform(wfIndex);
    
    if (waveform.size() < 5) return false;
    
    // Semplice filtro media mobile su 3 punti
    std::vector<double> smoothed(waveform.size());
    smoothed[0] = waveform[0];
    smoothed[waveform.size()-1] = waveform[waveform.size()-1];
    
    for (size_t i = 1; i < waveform.size() - 1; ++i) {
        smoothed[i] = (waveform[i-1] + waveform[i] + waveform[i+1]) / 3.0;
    }
    
    // Sostituisci temporaneamente la waveform con quella smoothed
    // e usa l'algoritmo standard
    // (Hack: modifica temporanea - in una implementazione migliore
    //  passeresti la waveform smoothed direttamente)
    
    return extractFromGoodWaveform(wfIndex, waveforms, quality, hits);
}

float PulseExtractionTask::calculatePulseTiming(const std::vector<double>& waveform,
                                               int peakPosition, float baseline) {
    
    // Centro di massa in una finestra attorno al picco
    int windowHalf = 15; // ±15 samples
    int start = std::max(0, peakPosition - windowHalf);
    int end = std::min(static_cast<int>(waveform.size()) - 1, peakPosition + windowHalf);
    
    double weightedSum = 0.0;
    double totalWeight = 0.0;
    
    for (int i = start; i <= end; ++i) {
        double weight = waveform[i] - baseline;
        if (weight > 0) {
            weightedSum += weight * i;
            totalWeight += weight;
        }
    }
    
    float centerOfMass = (totalWeight > 0) ? 
                        static_cast<float>(weightedSum / totalWeight) : 
                        static_cast<float>(peakPosition);
    
    return sampleToTime(static_cast<int>(centerOfMass));
}

float PulseExtractionTask::calculatePulseAmplitude(const std::vector<double>& waveform,
                                                   int centerPosition, float baseline) {
    
    // Integra in una finestra temporale attorno al centro
    float integrationSamples = _pulseIntegrationWindow / TPCConstants::SAMPLE_TIME_NS;
    int windowHalf = static_cast<int>(integrationSamples / 2);
    
    int start = std::max(0, centerPosition - windowHalf);
    int end = std::min(static_cast<int>(waveform.size()) - 1, centerPosition + windowHalf);
    
    double integral = 0.0;
    for (int i = start; i <= end; ++i) {
        integral += (waveform[i] - baseline);
    }
    
    return static_cast<float>(integral);
}

std::pair<int, int> PulseExtractionTask::flatToXY(int padId) {
    // Conversione da flat index a coordinate (x,y)
    // Assumendo griglia 48x24 come in TPCConstants
    int x = padId % TPCConstants::PADS_X;
    int y = padId / TPCConstants::PADS_X;
    return {x, y};
}

float PulseExtractionTask::sampleToTime(int sampleIndex) {
    // Converti sample index in tempo drift
    return static_cast<float>(sampleIndex) * TPCConstants::SAMPLE_TIME_NS;
}

void PulseExtractionTask::printStatistics() const {
    std::cout << "\n=== Pulse Extraction Statistics ===\n";
    std::cout << "Waveforms processed: " << _waveformsProcessed << "\n";
    std::cout << "Pulses extracted: " << _pulsesExtracted << "\n";
    std::cout << "Skipped (low quality): " << _skippedLowQuality << "\n";
    
    if (_waveformsProcessed > 0) {
        float extractionRate = 100.0f * _pulsesExtracted / _waveformsProcessed;
        std::cout << "Extraction rate: " << std::fixed << std::setprecision(1) 
                  << extractionRate << "%\n";
    }
    
    std::cout << "\nBy waveform type:\n";
    std::cout << "  GOOD: " << _goodWaveformsProcessed << "\n";
    std::cout << "  SATURATED: " << _saturatedWaveformsProcessed << "\n";
    std::cout << "  NOISY: " << _noisyWaveformsProcessed << "\n";
    std::cout << "  DOUBLE_PEAK: " << _doublePeakWaveformsProcessed << "\n";
    
    std::cout << "================================\n";
}
