#ifndef LEGACY_DATA_READER_TASK_HH
#define LEGACY_DATA_READER_TASK_HH

#include "../core/TPCTask.hh"
#include "../core/DataManager.hh"
#include "../core/TPCConstants.hh"
#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <algorithm>
#include <climits>
#include <iomanip>

// ROOT includes
#include <TFile.h>
#include <TTree.h>

/// @brief Task per caricare dati dal formato legacy
/// Legge file ROOT con waveform e li converte in WaveformsTable compressa
/// Versione semplificata che non usa DataReader per evitare dipendenze complesse
class LegacyDataReaderTask : public TPCTask {
private:
    Config _config;
    
    // Parametri configurabili
    std::string _fileName;           // File ROOT da leggere
    std::string _treeName;            // Nome del tree ("events" o "analyzed")
    int _maxEvents;                   // Numero massimo eventi da leggere (-1 = tutti)
    bool _skipEmptyPads;              // Salta pad senza segnale significativo

    // Costante per compressione
    static constexpr double NOISE_THRESHOLD = TPCConstants::DEFAULT_NOISE_THRESHOLD;
    
    // Statistiche di conversione
    int _eventsRead = 0;
    int _waveformsRead = 0;
    int _waveformsSkipped = 0;        // Waveform saltate (solo rumore)
    int _totalSamplesOriginal = 0;    // Sample totali pre-compressione
    int _totalSamplesCompressed = 0;  // Sample post-compressione
    
public:
    /// @brief Costruttore
    LegacyDataReaderTask() : _maxEvents(-1), _skipEmptyPads(true) {
        // Configura parametri di default
        _config.set("input_file", std::string(""));
        _config.set("tree_name", std::string("events"));  // Default al tree basic
        _config.set("max_events", -1.0);                  // Leggi tutti gli eventi
        _config.set("skip_empty_pads", 1.0);              // Salta pad vuoti
        _config.set("noise_threshold", TPCConstants::DEFAULT_NOISE_THRESHOLD);  // Soglia rumore per compressione
    }

    /// @brief Nome del task
    std::string getName() const override {
        return "LegacyDataReaderTask";
    }

    /// @brief Configurazione del task
    void configure(const Config& config) override {
        std::cout << "  Configuration Legacy Data Reader..." << std::endl;

        // Legge parametri dalla configurazione
        _fileName = _config.getString("input_file");
        _treeName = _config.getString("tree_name"); 
        _maxEvents = static_cast<int>(_config.get("max_events"));
        _skipEmptyPads = _config.get("skip_empty_pads") > 0.5;

        std::cout << "     File input: " << _fileName << std::endl;
        std::cout << "     Tree name: " << _treeName << std::endl;
        std::cout << "     Max events: " << (_maxEvents < 0 ? "all" : std::to_string(_maxEvents)) << std::endl;
        std::cout << "     Skip empty pads: " << (_skipEmptyPads ? "yep" : "no") << std::endl;
        
    }

    /// @brief Processo principale del task
    void process(DataManager& dataManager) override {
        
        std::cout << "Reading data from legacy format..." << std::endl;
        
        // Get WaveformsTable from DataManager  
        auto waveformsTable = dataManager.getWaveforms();
        if (!waveformsTable) {
            std::cout << "WaveformsTable not found in DataManager!" << std::endl;
            return;
        }
        
        // Main loop
        readAllEvents(waveformsTable);

        std::cout << "     Reading completed: " << _eventsRead << " events, "
                  << _waveformsRead << " waveforms" << std::endl;
    }

    void finalize() override {
        std::cout << "  === RESULTS LEGACY DATA READER ===" << std::endl;
        std::cout << "      Events read: " << _eventsRead << std::endl;
        std::cout << "      Waveforms saved: " << _waveformsRead << std::endl;
        std::cout << "      Waveforms skipped: " << _waveformsSkipped << std::endl;

        if (_totalSamplesOriginal > 0) {
            double compressionRatio = static_cast<double>(_totalSamplesOriginal) / _totalSamplesCompressed;
            std::cout << "    Compression factor: " << std::fixed << std::setprecision(1) 
                      << compressionRatio << "x" << std::endl;
        }
    }

    /// Access to config and results
    Config& getConfig() { return _config; }
    int getEventsRead() const { return _eventsRead; }
    int getWaveformsRead() const { return _waveformsRead; }
    int getWaveformsSkipped() const { return _waveformsSkipped; }
    double getCompressionRatio() const { 
        return (_totalSamplesCompressed > 0) ? 
               static_cast<double>(_totalSamplesOriginal) / _totalSamplesCompressed : 0.0;
    }

private:
    
    void readAllEvents(std::shared_ptr<WaveformsTable> waveformsTable) {
        TFile* file = new TFile(_fileName.c_str(), "READ");
        if(!file){
            std::cout << "File not found !" << std::endl;
            return;
        }

        TTree* tree = (TTree*)file->Get(_treeName.c_str());
        if(!tree){
            std::cout << "Tree not found !" << std::endl;
            return;
        }

        double waveform[TPCConstants::PADS][TPCConstants::SAMPLES];
        int padStatus[TPCConstants::PADS];
        tree->SetBranchAddress("wf", &waveform);
        tree->SetBranchAddress("padStatus", &padStatus);
        int totalEntries = tree->GetEntries();

        int eventCount = 0;
        int maxEvents = (_maxEvents < 0) ? INT_MAX : _maxEvents;
        std::vector<short> compressedWaveform;
        std::vector<int> timeIndices;

        while (eventCount < totalEntries && eventCount < maxEvents) {
            eventCount++;
            tree->GetEntry(eventCount);
            
            if (eventCount % 100 == 0) {
                std::cout << "     Event " << eventCount << "..." << std::endl;
            }
            
            for (int pad = 0; pad < TPCConstants::PADS; ++pad) {
                // Skip non active pads
                if (_skipEmptyPads && (padStatus[pad] == TPCConstants::PAD_STATUS_DISABLED || 
                                     padStatus[pad] == TPCConstants::PAD_STATUS_NOISY)) {
                    _waveformsSkipped++;
                    continue;
                }
                _totalSamplesOriginal += TPCConstants::SAMPLES;

                compressWaveform(waveform[pad], TPCConstants::SAMPLES, compressedWaveform, timeIndices);
                waveformsTable->addWaveform(eventCount, pad, compressedWaveform, timeIndices);

                _waveformsRead++;

                const auto& lastSamples = waveformsTable->getSamples(waveformsTable->size() - 1);
                _totalSamplesCompressed += lastSamples.size();

            }

            _eventsRead++;
        }
    }

    void compressWaveform(const double* waveform, int samples, 
                            std::vector<short>& compressedSamples,
                            std::vector<int>& timeIndices) {
        compressedSamples.clear();
        timeIndices.clear();
    
        for (int i = 0; i < samples; ++i) {
            if (std::abs(waveform[i]) > NOISE_THRESHOLD) {
            
                short sample = static_cast<short>(std::clamp(waveform[i], 
                                                            static_cast<double>(-TPCConstants::MAX_ADC_VALUE), 
                                                            static_cast<double>(TPCConstants::MAX_ADC_VALUE)));
                compressedSamples.push_back(sample);
                timeIndices.push_back(i);
            }
        }
    }
};

#endif // LEGACY_DATA_READER_TASK_HH