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
class LegacyDataReaderTask : public TPCTask {
private:
    Config _config;
    
    // Parametri configurabili
    std::string _fileName;            // File ROOT da leggere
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
        // Configura logger prima di tutto
        TPCTask::configure(config);

        logInfo("Configuration of the Legacy Data Reader...");

        // Legge parametri dalla configurazione
        _fileName = _config.getString("input_file");
        _treeName = _config.getString("tree_name"); 
        _maxEvents = static_cast<int>(_config.get("max_events"));
        _skipEmptyPads = _config.get("skip_empty_pads") > 0.5;

        logInfo("File input: " + _fileName);
        logInfo("Tree name: " + _treeName);
        logInfo("Max events: " + (_maxEvents < 0 ? std::string("all") : std::to_string(_maxEvents)));
        logInfo("Skip empty pads: " + std::string(_skipEmptyPads ? "yes" : "no"));
    }

    /// @brief Processo principale del task
    void process(DataManager& dataManager) override {
        logInfo("Reading data from legacy format...");
        
        // Get WaveformsTable from DataManager  
        auto waveformsTable = dataManager.getWaveforms();
        if (!waveformsTable) {
            logError("WaveformsTable not found in DataManager!");
            return;
        }
        
        // Main loop
        readAllEvents(waveformsTable);

        logSuccess("Reading completed!");
    }

    void finalize() override {
        logInfo("Events read: " + std::to_string(_eventsRead));
        logInfo("Waveforms saved: " + std::to_string(_waveformsRead));
        logInfo("Waveforms skipped: " + std::to_string(_waveformsSkipped));

        if (_totalSamplesOriginal > 0) {
            double compressionRatio = static_cast<double>(_totalSamplesOriginal) / _totalSamplesCompressed;
            std::stringstream ss;
            ss << "Compression factor: " << std::fixed << std::setprecision(1) << compressionRatio << "x";
            logInfo(ss.str());
        }
        
        TPCTask::finalize();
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
        if(!file || file->IsZombie()){
            logError("File not found or corrupted: " + _fileName);
            return;
        }

        TTree* tree = (TTree*)file->Get(_treeName.c_str());
        if(!tree){
            logError("Tree not found: " + _treeName);
            file->Close();
            delete file;
            return;
        }

        logInfo("Tree opened: " + std::to_string(tree->GetEntries()) + " events");

        double waveform[TPCConstants::PADS][TPCConstants::SAMPLES];
        int padStatus[TPCConstants::PADS];
        tree->SetBranchAddress("wf", &waveform);
        tree->SetBranchAddress("padStatus", &padStatus);
        int totalEntries = tree->GetEntries();

        int eventCount = 0;
        int maxEvents = (_maxEvents < 0) ? totalEntries : std::min(_maxEvents, totalEntries);
        std::vector<short> compressedWaveform;
        std::vector<int> timeIndices;

        logInfo("Starting to read " + std::to_string(maxEvents) + " events...");

        while (eventCount < maxEvents) {
            tree->GetEntry(eventCount);

            // Progress every 100 events or if it's the last one
            if (eventCount % 100 == 0 || eventCount == maxEvents - 1) {
                logProgress("Reading events", eventCount + 1, maxEvents);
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
                waveformsTable->addWaveform(eventCount + 1, pad, compressedWaveform, timeIndices); 

                _waveformsRead++;

                const auto& lastSamples = waveformsTable->getSamples(waveformsTable->size() - 1);
                _totalSamplesCompressed += lastSamples.size();
            }

            _eventsRead++;
            eventCount++;
        }
        
        file->Close();
        delete file;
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