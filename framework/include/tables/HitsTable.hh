#ifndef HITS_TABLE_HH
#define HITS_TABLE_HH

#include <vector>
#include <cstdint>

/// @brief Enum per lo stato di un hit TPC
enum class HitStatus {
    VALID = 0,        ///< Hit valido per analisi
    NOISE = 1,        ///< Hit identificato come rumore
    SATURATED = 2,    ///< Hit con segnale saturato
    DEAD_CHANNEL = 3, ///< Hit da canale morto
    CROSSTALK = 4,    ///< Hit da crosstalk
    UNKNOWN = 5       ///< Stato non determinato
};

/// @brief Struttura dati per un singolo hit TPC
struct HitData {
    int64_t globalIndex;    ///< ID univoco del hit
    int64_t eventIndex;     ///< Link all'evento (Events table)
    int padX;              ///< Coordinata X del pad
    int padY;              ///< Coordinata Y del pad  
    float time;            ///< Tempo di drift [ns]
    float amplitude;       ///< Ampiezza del segnale [ADC counts]
    float charge;          ///< Carica depositata [fC]
    float timeOverThreshold; ///< Tempo sopra soglia [ns]
    HitStatus status;      ///< Stato del hit
    float snr;            ///< Signal-to-noise ratio
    int channelId;        ///< ID del canale di readout
};

/// @brief Tabella per gestire collezioni di hit TPC
/// Implementazione Structure-of-Arrays (SOA) per ottimizzazioni performance
class HitsTable {
private:
    std::vector<int64_t> _globalIndex;
    std::vector<int64_t> _eventIndex;
    std::vector<int> _padX;
    std::vector<int> _padY;
    std::vector<float> _time;
    std::vector<float> _amplitude;
    std::vector<float> _charge;
    std::vector<float> _timeOverThreshold;
    std::vector<HitStatus> _status;
    std::vector<float> _snr;
    std::vector<int> _channelId;

public:
    /// @brief Costruttore default
    HitsTable() = default;

    /// @brief Aggiunge un hit alla tabella
    /// @param hit Dati del hit da aggiungere
    void addHit(const HitData& hit);

    /// @brief Rimuove tutti gli hit dalla tabella
    void clear();

    /// @brief Ritorna il numero di hit nella tabella
    /// @return Numero di hit
    size_t size() const { return _globalIndex.size(); }

    /// @brief Verifica se la tabella è vuota
    /// @return true se vuota, false altrimenti
    bool empty() const { return _globalIndex.empty(); }

    /// @brief Riserva memoria per un numero specificato di hit
    /// @param capacity Numero di hit per cui riservare memoria
    void reserve(size_t capacity);

    // Accessors per i dati (const e non-const)
    const std::vector<int64_t>& globalIndex() const { return _globalIndex; }
    const std::vector<int64_t>& eventIndex() const { return _eventIndex; }
    const std::vector<int>& padX() const { return _padX; }
    const std::vector<int>& padY() const { return _padY; }
    const std::vector<float>& time() const { return _time; }
    const std::vector<float>& amplitude() const { return _amplitude; }
    const std::vector<float>& charge() const { return _charge; }
    const std::vector<float>& timeOverThreshold() const { return _timeOverThreshold; }
    const std::vector<HitStatus>& status() const { return _status; }
    const std::vector<float>& snr() const { return _snr; }
    const std::vector<int>& channelId() const { return _channelId; }

    // Accessors non-const per modifiche
    std::vector<int64_t>& globalIndex() { return _globalIndex; }
    std::vector<int64_t>& eventIndex() { return _eventIndex; }
    std::vector<int>& padX() { return _padX; }
    std::vector<int>& padY() { return _padY; }
    std::vector<float>& time() { return _time; }
    std::vector<float>& amplitude() { return _amplitude; }
    std::vector<float>& charge() { return _charge; }
    std::vector<float>& timeOverThreshold() { return _timeOverThreshold; }
    std::vector<HitStatus>& status() { return _status; }
    std::vector<float>& snr() { return _snr; }
    std::vector<int>& channelId() { return _channelId; }

    /// @brief Ottiene i dati di un hit specifico per index
    /// @param index Indice del hit (0-based)
    /// @return Struttura HitData con i dati del hit
    HitData getHit(size_t index) const;

    /// @brief Trova hit per evento
    /// @param eventIdx Indice dell'evento
    /// @return Vettore di indici dei hit nell'evento specificato
    std::vector<size_t> findByEvent(int64_t eventIdx) const;

    /// @brief Trova hit per soglia di ampiezza
    /// @param minAmplitude Soglia minima di ampiezza
    /// @return Vettore di indici dei hit sopra soglia
    std::vector<size_t> findByAmplitudeThreshold(float minAmplitude) const;

    /// @brief Trova hit per stato
    /// @param hitStatus Stato del hit da cercare
    /// @return Vettore di indici dei hit con lo stato specificato
    std::vector<size_t> findByStatus(HitStatus hitStatus) const;

    /// @brief Trova hit in una regione spaziale
    /// @param minX Coordinata X minima
    /// @param maxX Coordinata X massima
    /// @param minY Coordinata Y minima
    /// @param maxY Coordinata Y massima
    /// @return Vettore di indici dei hit nella regione
    std::vector<size_t> findInRegion(int minX, int maxX, int minY, int maxY) const;

    /// @brief Trova hit in una finestra temporale
    /// @param minTime Tempo minimo [ns]
    /// @param maxTime Tempo massimo [ns]
    /// @return Vettore di indici dei hit nella finestra temporale
    std::vector<size_t> findInTimeWindow(float minTime, float maxTime) const;

    /// @brief Applica filtro di soglia su ampiezza
    /// @param threshold Soglia di ampiezza
    /// @param belowThresholdStatus Stato da assegnare agli hit sotto soglia
    void applyAmplitudeFilter(float threshold, HitStatus belowThresholdStatus = HitStatus::NOISE);

    /// @brief Applica filtro SNR
    /// @param minSNR SNR minimo
    /// @param belowSNRStatus Stato da assegnare agli hit sotto soglia SNR
    void applySNRFilter(float minSNR, HitStatus belowSNRStatus = HitStatus::NOISE);

    /// @brief Calcola statistiche sulla tabella
    /// @return Struttura con statistiche aggregate
    struct Statistics {
        size_t totalHits;
        size_t validHits;
        float avgAmplitude;
        float avgCharge;
        float avgTime;
        float amplitudeRMS;
        float chargeRMS;
        std::map<HitStatus, size_t> statusCounts;
        std::pair<int, int> spatialRange; // min/max per X e Y
        std::pair<float, float> timeRange; // min/max tempo
    };
    Statistics calculateStatistics() const;

    /// @brief Ottimizzazione SIMD per operazioni vectoriali
    /// @param threshold Soglia per operazione
    void vectorizedAmplitudeThreshold(float threshold);

    /// @brief Calcola densità spaziale degli hit
    /// @param binSizeX Dimensione bin in X
    /// @param binSizeY Dimensione bin in Y
    /// @return Mappa 2D delle densità
    std::vector<std::vector<float>> calculateSpatialDensity(int binSizeX = 1, int binSizeY = 1) const;

    /// @brief Esporta la tabella in formato ROOT TTree
    /// @param filename Nome del file ROOT di output
    /// @param treeName Nome del TTree
    void exportToROOT(const std::string& filename, const std::string& treeName = "Hits") const;

    /// @brief Importa dati da ROOT TTree
    /// @param filename Nome del file ROOT
    /// @param treeName Nome del TTree
    void importFromROOT(const std::string& filename, const std::string& treeName = "Hits");

    /// @brief Combina due tabelle di hit
    /// @param other Altra tabella da combinare
    /// @param indexOffset Offset da applicare agli indici globali
    void merge(const HitsTable& other, int64_t indexOffset = 0);
};

/// @brief Converte HitStatus in stringa per debug/output
/// @param status Stato hit da convertire
/// @return Stringa rappresentante lo stato
std::string hitStatusToString(HitStatus status);

/// @brief Converte stringa in HitStatus
/// @param statusStr Stringa dello stato hit
/// @return HitStatus corrispondente
HitStatus stringToHitStatus(const std::string& statusStr);

#endif // HITS_TABLE_HH
