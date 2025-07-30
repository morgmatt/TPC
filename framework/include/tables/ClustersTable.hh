#ifndef CLUSTERS_TABLE_HH
#define CLUSTERS_TABLE_HH

#include <vector>
#include <cstdint>

/// @brief Enum per il tipo di cluster TPC
enum class ClusterType {
    TRACK_LIKE = 0,   ///< Cluster allungato, tipico di tracce
    BLOB_LIKE = 1,    ///< Cluster compatto, tipico di fine traccia
    ALPHA_LIKE = 2,   ///< Cluster da particella alpha
    NOISE = 3,        ///< Cluster identificato come rumore
    MUON_LIKE = 4,    ///< Cluster da muone (ionizzazione minima)
    ELECTRON_LIKE = 5, ///< Cluster da elettrone (alta ionizzazione)
    UNKNOWN = 6       ///< Tipo non classificato
};

/// @brief Struttura dati per un singolo cluster TPC
struct ClusterData {
    int64_t globalIndex;      ///< ID univoco del cluster
    int64_t eventIndex;       ///< Link all'evento (Events table)
    float centerX;           ///< Centro di massa X [mm]
    float centerY;           ///< Centro di massa Y [mm] 
    float centerTime;        ///< Tempo medio del cluster [ns]
    float totalCharge;       ///< Carica totale del cluster [fC]
    float rmsX;             ///< RMS spaziale in X [mm]
    float rmsY;             ///< RMS spaziale in Y [mm]
    float timeSpread;       ///< Spread temporale [ns]
    int nHits;              ///< Numero di hit nel cluster
    ClusterType type;       ///< Tipo di cluster
    float maxAmplitude;     ///< Ampiezza massima nel cluster [ADC]
    float aspect_ratio;     ///< Rapporto assi maggiore/minore
    float energy;           ///< Energia depositata stimata [keV]
    float compactness;      ///< Misura di compattezza [0-1]
};

/// @brief Tabella per gestire collezioni di cluster TPC
/// Implementazione Structure-of-Arrays (SOA) per ottimizzazioni performance
class ClustersTable {
private:
    std::vector<int64_t> _globalIndex;
    std::vector<int64_t> _eventIndex;
    std::vector<float> _centerX;
    std::vector<float> _centerY;
    std::vector<float> _centerTime;
    std::vector<float> _totalCharge;
    std::vector<float> _rmsX;
    std::vector<float> _rmsY;
    std::vector<float> _timeSpread;
    std::vector<int> _nHits;
    std::vector<ClusterType> _type;
    std::vector<float> _maxAmplitude;
    std::vector<float> _aspectRatio;
    std::vector<float> _energy;
    std::vector<float> _compactness;

public:
    /// @brief Costruttore default
    ClustersTable() = default;

    /// @brief Aggiunge un cluster alla tabella
    /// @param cluster Dati del cluster da aggiungere
    void addCluster(const ClusterData& cluster);

    /// @brief Rimuove tutti i cluster dalla tabella
    void clear();

    /// @brief Ritorna il numero di cluster nella tabella
    /// @return Numero di cluster
    size_t size() const { return _globalIndex.size(); }

    /// @brief Verifica se la tabella è vuota
    /// @return true se vuota, false altrimenti
    bool empty() const { return _globalIndex.empty(); }

    /// @brief Riserva memoria per un numero specificato di cluster
    /// @param capacity Numero di cluster per cui riservare memoria
    void reserve(size_t capacity);

    // Accessors per i dati (const e non-const)
    const std::vector<int64_t>& globalIndex() const { return _globalIndex; }
    const std::vector<int64_t>& eventIndex() const { return _eventIndex; }
    const std::vector<float>& centerX() const { return _centerX; }
    const std::vector<float>& centerY() const { return _centerY; }
    const std::vector<float>& centerTime() const { return _centerTime; }
    const std::vector<float>& totalCharge() const { return _totalCharge; }
    const std::vector<float>& rmsX() const { return _rmsX; }
    const std::vector<float>& rmsY() const { return _rmsY; }
    const std::vector<float>& timeSpread() const { return _timeSpread; }
    const std::vector<int>& nHits() const { return _nHits; }
    const std::vector<ClusterType>& type() const { return _type; }
    const std::vector<float>& maxAmplitude() const { return _maxAmplitude; }
    const std::vector<float>& aspectRatio() const { return _aspectRatio; }
    const std::vector<float>& energy() const { return _energy; }
    const std::vector<float>& compactness() const { return _compactness; }

    // Accessors non-const per modifiche
    std::vector<int64_t>& globalIndex() { return _globalIndex; }
    std::vector<int64_t>& eventIndex() { return _eventIndex; }
    std::vector<float>& centerX() { return _centerX; }
    std::vector<float>& centerY() { return _centerY; }
    std::vector<float>& centerTime() { return _centerTime; }
    std::vector<float>& totalCharge() { return _totalCharge; }
    std::vector<float>& rmsX() { return _rmsX; }
    std::vector<float>& rmsY() { return _rmsY; }
    std::vector<float>& timeSpread() { return _timeSpread; }
    std::vector<int>& nHits() { return _nHits; }
    std::vector<ClusterType>& type() { return _type; }
    std::vector<float>& maxAmplitude() { return _maxAmplitude; }
    std::vector<float>& aspectRatio() { return _aspectRatio; }
    std::vector<float>& energy() { return _energy; }
    std::vector<float>& compactness() { return _compactness; }

    /// @brief Ottiene i dati di un cluster specifico per index
    /// @param index Indice del cluster (0-based)
    /// @return Struttura ClusterData con i dati del cluster
    ClusterData getCluster(size_t index) const;

    /// @brief Trova cluster per evento
    /// @param eventIdx Indice dell'evento
    /// @return Vettore di indici dei cluster nell'evento specificato
    std::vector<size_t> findByEvent(int64_t eventIdx) const;

    /// @brief Trova cluster per tipo
    /// @param clusterType Tipo di cluster da cercare
    /// @return Vettore di indici dei cluster del tipo specificato
    std::vector<size_t> findByType(ClusterType clusterType) const;

    /// @brief Trova cluster per soglia di carica
    /// @param minCharge Carica minima [fC]
    /// @return Vettore di indici dei cluster sopra soglia
    std::vector<size_t> findByChargeThreshold(float minCharge) const;

    /// @brief Trova cluster per soglia di energia
    /// @param minEnergy Energia minima [keV]
    /// @return Vettore di indici dei cluster sopra soglia energia
    std::vector<size_t> findByEnergyThreshold(float minEnergy) const;

    /// @brief Trova cluster in una regione spaziale
    /// @param minX Coordinata X minima [mm]
    /// @param maxX Coordinata X massima [mm]
    /// @param minY Coordinata Y minima [mm]
    /// @param maxY Coordinata Y massima [mm]
    /// @return Vettore di indici dei cluster nella regione
    std::vector<size_t> findInSpatialRegion(float minX, float maxX, float minY, float maxY) const;

    /// @brief Trova cluster in una finestra temporale
    /// @param minTime Tempo minimo [ns]
    /// @param maxTime Tempo massimo [ns]
    /// @return Vettore di indici dei cluster nella finestra temporale
    std::vector<size_t> findInTimeWindow(float minTime, float maxTime) const;

    /// @brief Trova cluster per aspect ratio (forma)
    /// @param minRatio Rapporto minimo assi
    /// @param maxRatio Rapporto massimo assi
    /// @return Vettore di indici dei cluster nel range di forma
    std::vector<size_t> findByAspectRatio(float minRatio, float maxRatio) const;

    /// @brief Classifica automaticamente i cluster in base alle proprietà
    void classifyClusters();

    /// @brief Calcola proprietà derivate per tutti i cluster
    void calculateDerivedProperties();

    /// @brief Applica cut di qualità sui cluster
    /// @param minHits Numero minimo di hit
    /// @param minCharge Carica minima [fC]
    /// @param maxTimeSpread Spread temporale massimo [ns]
    std::vector<size_t> applyQualityCuts(int minHits = 3, float minCharge = 1.0, float maxTimeSpread = 100.0) const;

    /// @brief Calcola distanza tra due cluster
    /// @param idx1 Indice primo cluster
    /// @param idx2 Indice secondo cluster
    /// @return Distanza spaziale [mm]
    float calculateDistance(size_t idx1, size_t idx2) const;

    /// @brief Trova cluster vicini entro una distanza
    /// @param clusterIdx Indice del cluster di riferimento
    /// @param maxDistance Distanza massima [mm]
    /// @return Vettore di indici dei cluster vicini
    std::vector<size_t> findNeighbors(size_t clusterIdx, float maxDistance) const;

    /// @brief Calcola statistiche sulla tabella
    /// @return Struttura con statistiche aggregate
    struct Statistics {
        size_t totalClusters;
        float avgCharge;
        float avgEnergy;
        float avgNHits;
        float chargeRMS;
        std::map<ClusterType, size_t> typeCounts;
        std::pair<float, float> spatialRangeX; // min/max X
        std::pair<float, float> spatialRangeY; // min/max Y
        std::pair<float, float> timeRange;     // min/max tempo
        std::pair<float, float> energyRange;   // min/max energia
    };
    Statistics calculateStatistics() const;

    /// @brief Esporta la tabella in formato ROOT TTree
    /// @param filename Nome del file ROOT di output
    /// @param treeName Nome del TTree
    void exportToROOT(const std::string& filename, const std::string& treeName = "Clusters") const;

    /// @brief Importa dati da ROOT TTree
    /// @param filename Nome del file ROOT
    /// @param treeName Nome del TTree
    void importFromROOT(const std::string& filename, const std::string& treeName = "Clusters");

    /// @brief Combina due tabelle di cluster
    /// @param other Altra tabella da combinare
    /// @param indexOffset Offset da applicare agli indici globali
    void merge(const ClustersTable& other, int64_t indexOffset = 0);
};

/// @brief Converte ClusterType in stringa per debug/output
/// @param type Tipo cluster da convertire
/// @return Stringa rappresentante il tipo
std::string clusterTypeToString(ClusterType type);

/// @brief Converte stringa in ClusterType
/// @param typeStr Stringa del tipo cluster
/// @return ClusterType corrispondente
ClusterType stringToClusterType(const std::string& typeStr);

#endif // CLUSTERS_TABLE_HH
