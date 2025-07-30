#ifndef EVENTS_TABLE_HH
#define EVENTS_TABLE_HH

#include <vector>
#include <cstdint>

/// @brief Enum per classificare il tipo di evento
enum class EventType {
    COSMIC = 0,      ///< Raggi cosmici / muoni
    LASER = 1,       ///< Calibrazione laser
    ALPHA = 2,       ///< Particelle alpha
    CALIBRATION = 3, ///< Dati di calibrazione
    UNKNOWN = 4      ///< Tipo non identificato
};

/// @brief Struttura dati per un singolo evento TPC
struct EventData {
    int64_t globalIndex;     ///< ID univoco dell'evento
    float electricField;     ///< Campo elettrico applicato [V/cm]
    float driftVoltage;      ///< Voltaggio di drift [V]
    int timestamp;           ///< Timestamp acquisizione [Unix time]
    EventType type;          ///< Tipo di evento
    int nHits;              ///< Numero di hit nell'evento
    int nTracks;            ///< Numero di tracce ricostruite
    float eventEnergy;      ///< Energia totale depositata [keV]
    float acquisitionTime;  ///< Durata acquisizione [ms]
    int runNumber;          ///< Numero del run
    int eventNumber;        ///< Numero evento nel run
};

/// @brief Tabella per gestire collezioni di eventi TPC
/// Implementazione Structure-of-Arrays (SOA) per ottimizzazioni performance
class EventsTable {
private:
    std::vector<int64_t> _globalIndex;
    std::vector<float> _electricField;
    std::vector<float> _driftVoltage;
    std::vector<int> _timestamp;
    std::vector<EventType> _type;
    std::vector<int> _nHits;
    std::vector<int> _nTracks;
    std::vector<float> _eventEnergy;
    std::vector<float> _acquisitionTime;
    std::vector<int> _runNumber;
    std::vector<int> _eventNumber;

public:
    /// @brief Costruttore default
    EventsTable() = default;

    /// @brief Aggiunge un evento alla tabella
    /// @param event Dati dell'evento da aggiungere
    void addEvent(const EventData& event);

    /// @brief Rimuove tutti gli eventi dalla tabella
    void clear();

    /// @brief Ritorna il numero di eventi nella tabella
    /// @return Numero di eventi
    size_t size() const { return _globalIndex.size(); }

    /// @brief Verifica se la tabella è vuota
    /// @return true se vuota, false altrimenti
    bool empty() const { return _globalIndex.empty(); }

    /// @brief Riserva memoria per un numero specificato di eventi
    /// @param capacity Numero di eventi per cui riservare memoria
    void reserve(size_t capacity);

    // Accessors per i dati (const e non-const)
    const std::vector<int64_t>& globalIndex() const { return _globalIndex; }
    const std::vector<float>& electricField() const { return _electricField; }
    const std::vector<float>& driftVoltage() const { return _driftVoltage; }
    const std::vector<int>& timestamp() const { return _timestamp; }
    const std::vector<EventType>& type() const { return _type; }
    const std::vector<int>& nHits() const { return _nHits; }
    const std::vector<int>& nTracks() const { return _nTracks; }
    const std::vector<float>& eventEnergy() const { return _eventEnergy; }
    const std::vector<float>& acquisitionTime() const { return _acquisitionTime; }
    const std::vector<int>& runNumber() const { return _runNumber; }
    const std::vector<int>& eventNumber() const { return _eventNumber; }

    // Accessors non-const per modifiche
    std::vector<int64_t>& globalIndex() { return _globalIndex; }
    std::vector<float>& electricField() { return _electricField; }
    std::vector<float>& driftVoltage() { return _driftVoltage; }
    std::vector<int>& timestamp() { return _timestamp; }
    std::vector<EventType>& type() { return _type; }
    std::vector<int>& nHits() { return _nHits; }
    std::vector<int>& nTracks() { return _nTracks; }
    std::vector<float>& eventEnergy() { return _eventEnergy; }
    std::vector<float>& acquisitionTime() { return _acquisitionTime; }
    std::vector<int>& runNumber() { return _runNumber; }
    std::vector<int>& eventNumber() { return _eventNumber; }

    /// @brief Ottiene i dati di un evento specifico per index
    /// @param index Indice dell'evento (0-based)
    /// @return Struttura EventData con i dati dell'evento
    EventData getEvent(size_t index) const;

    /// @brief Trova eventi per tipo
    /// @param eventType Tipo di evento da cercare
    /// @return Vettore di indici degli eventi del tipo specificato
    std::vector<size_t> findByType(EventType eventType) const;

    /// @brief Trova eventi in un range di timestamp
    /// @param startTime Timestamp iniziale
    /// @param endTime Timestamp finale
    /// @return Vettore di indici degli eventi nel range temporale
    std::vector<size_t> findByTimeRange(int startTime, int endTime) const;

    /// @brief Trova eventi per numero di run
    /// @param runNum Numero del run
    /// @return Vettore di indici degli eventi del run specificato
    std::vector<size_t> findByRun(int runNum) const;

    /// @brief Calcola statistiche sulla tabella
    /// @return Struttura con statistiche aggregate
    struct Statistics {
        size_t totalEvents;
        float avgElectricField;
        float avgEventEnergy;
        int minTimestamp, maxTimestamp;
        std::map<EventType, size_t> eventTypeCounts;
    };
    Statistics calculateStatistics() const;

    /// @brief Esporta la tabella in formato ROOT TTree
    /// @param filename Nome del file ROOT di output
    /// @param treeName Nome del TTree
    void exportToROOT(const std::string& filename, const std::string& treeName = "Events") const;

    /// @brief Importa dati da ROOT TTree
    /// @param filename Nome del file ROOT
    /// @param treeName Nome del TTree
    void importFromROOT(const std::string& filename, const std::string& treeName = "Events");
};

/// @brief Converte EventType in stringa per debug/output
/// @param type Tipo evento da convertire
/// @return Stringa rappresentante il tipo
std::string eventTypeToString(EventType type);

/// @brief Converte stringa in EventType 
/// @param typeStr Stringa del tipo evento
/// @return EventType corrispondente
EventType stringToEventType(const std::string& typeStr);

#endif // EVENTS_TABLE_HH
