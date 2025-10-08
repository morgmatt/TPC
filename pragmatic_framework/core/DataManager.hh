#ifndef DATA_MANAGER_HH
#define DATA_MANAGER_HH

#include "../tables/HitsTable.hh"
#include "../tables/WaveformsTable.hh"
#include "../tables/WaveformQualityTable.hh"
#include <memory>
#include <string>
#include <iostream>

/// @brief Gestisce tutte le tabelle di dati TPC
/// È l'oggetto che passa tra i task nel workflow
class DataManager {
private:
    std::shared_ptr<HitsTable> _hitsTable;
    std::shared_ptr<WaveformsTable> _waveformsTable;
    std::shared_ptr<WaveformQualityTable> _waveformQualityTable;
    // TODO: Aggiungere altre tabelle quando servono
    // std::shared_ptr<ClustersTable> _clustersTable;
    // std::shared_ptr<TracksTable> _tracksTable;
    // std::shared_ptr<EventsTable> _eventsTable;

    std::string _inputFile;
    std::string _outputFile;

public:
    /// @brief Costruttore
    DataManager() : 
        _hitsTable(std::make_shared<HitsTable>()),
        _waveformsTable(std::make_shared<WaveformsTable>()),
        _waveformQualityTable(std::make_shared<WaveformQualityTable>()) {}

    /// @brief Accesso alla tabella hit
    std::shared_ptr<HitsTable> getHits() { return _hitsTable; }
    const std::shared_ptr<HitsTable> getHits() const { return _hitsTable; }
    
    /// @brief Accesso alla tabella waveforms
    std::shared_ptr<WaveformsTable> getWaveforms() { return _waveformsTable; }
    const std::shared_ptr<WaveformsTable> getWaveforms() const { return _waveformsTable; }

    /// @brief Accesso diretto alla tabella waveforms (per compatibilità)
    WaveformsTable& getWaveformsTable() { return *_waveformsTable; }
    const WaveformsTable& getWaveformsTable() const { return *_waveformsTable; }
    
    /// @brief Accesso alla tabella qualità waveforms
    std::shared_ptr<WaveformQualityTable> getWaveformQuality() { return _waveformQualityTable; }
    const std::shared_ptr<WaveformQualityTable> getWaveformQuality() const { return _waveformQualityTable; }

    /// @brief Accesso diretto alla tabella qualità waveforms
    WaveformQualityTable& getWaveformQualityTable() { return *_waveformQualityTable; }
    const WaveformQualityTable& getWaveformQualityTable() const { return *_waveformQualityTable; }

    /// @brief Imposta file di input
    void setInputFile(const std::string& filename) { _inputFile = filename; }
    
    /// @brief Imposta file di output  
    void setOutputFile(const std::string& filename) { _outputFile = filename; }

    /// @brief Ottiene file di input
    const std::string& getInputFile() const { return _inputFile; }
    
    /// @brief Ottiene file di output
    const std::string& getOutputFile() const { return _outputFile; }

    /// @brief Carica dati da file (semplificato per ora)
    /// TODO: Implementare caricamento da ROOT file via DataReader
    void loadFromFile(const std::string& filename) {
        _inputFile = filename;
        // TODO: Usare DataReader per caricare in HitsTable
        std::cout << "TODO: Caricamento da " << filename << std::endl;
    }

    /// @brief Salva dati su file (semplificato per ora)
    /// TODO: Implementare salvataggio in ROOT file
    void saveToFile(const std::string& filename) {
        _outputFile = filename;
        // TODO: Salvare tutte le tabelle in ROOT file
        std::cout << "TODO: Salvataggio su " << filename << std::endl;
    }

    /// @brief Informazioni di debug
    void printInfo() const {
        std::cout << "=== DataManager Status ===" << std::endl;
        std::cout << "Input file: " << _inputFile << std::endl;
        std::cout << "Output file: " << _outputFile << std::endl;
        
        if (_hitsTable) {
            std::cout << "Hits: " << _hitsTable->size() << " hit caricati" << std::endl;
        }
        
        if (_waveformsTable) {
            std::cout << "Waveforms: " << _waveformsTable->size() << " waveform caricate" << std::endl;
        }
        
        if (_waveformQualityTable) {
            std::cout << "Waveform Quality: " << _waveformQualityTable->size() << " quality entries" << std::endl;
        }
        
        // TODO: Info altre tabelle
        std::cout << "=========================" << std::endl;
    }

    /// @brief Reset di tutte le tabelle
    void clear() {
        if (_hitsTable) _hitsTable->clear();
        if (_waveformsTable) _waveformsTable->clear();
        if (_waveformQualityTable) _waveformQualityTable->clear();
        // TODO: Clear altre tabelle
    }
};

#endif // DATA_MANAGER_HH
