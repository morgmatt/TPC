#ifndef RELATIONS_TABLE_HH
#define RELATIONS_TABLE_HH

#include <vector>
#include <cstdint>

/// @brief Tabella di relazione Hit-Cluster (many-to-many)
/// Collega hit individuali ai cluster di appartenenza
struct HitClusterRelation {
    int64_t hitIndex;        ///< Riferimento globale al hit (HitsTable)
    int64_t clusterIndex;    ///< Riferimento globale al cluster (ClustersTable)
    float weight;           ///< Peso del hit nel cluster [0-1]
    float contribution;     ///< Contributo del hit alla carica totale [0-1]
    float distance;         ///< Distanza dal centro del cluster [mm]
};

/// @brief Gestisce relazioni tra Hit e Cluster
class HitClusterTable {
private:
    std::vector<int64_t> _hitIndex;
    std::vector<int64_t> _clusterIndex;
    std::vector<float> _weight;
    std::vector<float> _contribution;
    std::vector<float> _distance;

public:
    /// @brief Costruttore default
    HitClusterTable() = default;

    /// @brief Aggiunge una relazione Hit-Cluster
    /// @param relation Dati della relazione da aggiungere
    void addRelation(const HitClusterRelation& relation);

    /// @brief Rimuove tutte le relazioni
    void clear();

    /// @brief Ritorna il numero di relazioni
    /// @return Numero di relazioni
    size_t size() const { return _hitIndex.size(); }

    /// @brief Verifica se la tabella è vuota
    /// @return true se vuota, false altrimenti
    bool empty() const { return _hitIndex.empty(); }

    /// @brief Riserva memoria per un numero specificato di relazioni
    /// @param capacity Numero di relazioni per cui riservare memoria
    void reserve(size_t capacity);

    // Accessors per i dati
    const std::vector<int64_t>& hitIndex() const { return _hitIndex; }
    const std::vector<int64_t>& clusterIndex() const { return _clusterIndex; }
    const std::vector<float>& weight() const { return _weight; }
    const std::vector<float>& contribution() const { return _contribution; }
    const std::vector<float>& distance() const { return _distance; }

    /// @brief Trova tutti gli hit di un cluster
    /// @param clusterIdx Indice del cluster
    /// @return Vettore di indici degli hit nel cluster
    std::vector<int64_t> getHitsForCluster(int64_t clusterIdx) const;

    /// @brief Trova il cluster di appartenenza di un hit
    /// @param hitIdx Indice del hit
    /// @return Indice del cluster (-1 se non trovato)
    int64_t getClusterForHit(int64_t hitIdx) const;

    /// @brief Trova hit con peso sopra una soglia
    /// @param minWeight Peso minimo
    /// @return Vettore di indici delle relazioni sopra soglia
    std::vector<size_t> findByWeightThreshold(float minWeight) const;

    /// @brief Esporta in formato ROOT
    void exportToROOT(const std::string& filename, const std::string& treeName = "HitCluster") const;

    /// @brief Importa da ROOT
    void importFromROOT(const std::string& filename, const std::string& treeName = "HitCluster");
};

/// @brief Tabella di relazione Cluster-Track (many-to-many)
/// Collega cluster alle tracce ricostruite
struct ClusterTrackRelation {
    int64_t clusterIndex;    ///< Riferimento globale al cluster (ClustersTable)
    int64_t trackIndex;      ///< Riferimento globale alla traccia (TracksTable)
    float residual;         ///< Residuo dal fit della traccia [mm]
    int positionOnTrack;    ///< Posizione ordinale lungo la traccia [0,1,2,...]
    float localChi2;        ///< Chi2 locale per questo cluster
    float timeResidual;     ///< Residuo temporale [ns]
};

/// @brief Gestisce relazioni tra Cluster e Tracce
class ClusterTrackTable {
private:
    std::vector<int64_t> _clusterIndex;
    std::vector<int64_t> _trackIndex;
    std::vector<float> _residual;
    std::vector<int> _positionOnTrack;
    std::vector<float> _localChi2;
    std::vector<float> _timeResidual;

public:
    /// @brief Costruttore default
    ClusterTrackTable() = default;

    /// @brief Aggiunge una relazione Cluster-Track
    /// @param relation Dati della relazione da aggiungere
    void addRelation(const ClusterTrackRelation& relation);

    /// @brief Rimuove tutte le relazioni
    void clear();

    /// @brief Ritorna il numero di relazioni
    /// @return Numero di relazioni
    size_t size() const { return _clusterIndex.size(); }

    /// @brief Verifica se la tabella è vuota
    /// @return true se vuota, false altrimenti
    bool empty() const { return _clusterIndex.empty(); }

    /// @brief Riserva memoria per un numero specificato di relazioni
    /// @param capacity Numero di relazioni per cui riservare memoria
    void reserve(size_t capacity);

    // Accessors per i dati
    const std::vector<int64_t>& clusterIndex() const { return _clusterIndex; }
    const std::vector<int64_t>& trackIndex() const { return _trackIndex; }
    const std::vector<float>& residual() const { return _residual; }
    const std::vector<int>& positionOnTrack() const { return _positionOnTrack; }
    const std::vector<float>& localChi2() const { return _localChi2; }
    const std::vector<float>& timeResidual() const { return _timeResidual; }

    /// @brief Trova tutti i cluster di una traccia
    /// @param trackIdx Indice della traccia
    /// @return Vettore di indici dei cluster ordinati per posizione
    std::vector<int64_t> getClustersForTrack(int64_t trackIdx) const;

    /// @brief Trova la traccia di appartenenza di un cluster
    /// @param clusterIdx Indice del cluster
    /// @return Indice della traccia (-1 se non trovato)
    int64_t getTrackForCluster(int64_t clusterIdx) const;

    /// @brief Trova cluster con residuo sopra una soglia
    /// @param maxResidual Residuo massimo ammesso [mm]
    /// @return Vettore di indici delle relazioni sotto soglia
    std::vector<size_t> findByResidualThreshold(float maxResidual) const;

    /// @brief Trova cluster per posizione su traccia
    /// @param trackIdx Indice della traccia
    /// @param position Posizione sulla traccia
    /// @return Indice del cluster alla posizione (-1 se non trovato)
    int64_t getClusterAtPosition(int64_t trackIdx, int position) const;

    /// @brief Esporta in formato ROOT
    void exportToROOT(const std::string& filename, const std::string& treeName = "ClusterTrack") const;

    /// @brief Importa da ROOT
    void importFromROOT(const std::string& filename, const std::string& treeName = "ClusterTrack");
};

/// @brief Tabella di relazione Event-Track (one-to-many)
/// Collega eventi alle tracce contenute (per ottimizzazioni query)
struct EventTrackRelation {
    int64_t eventIndex;      ///< Riferimento globale all'evento
    int64_t trackIndex;      ///< Riferimento globale alla traccia
    bool isPrimary;         ///< Se è la traccia primaria dell'evento
    float energyFraction;   ///< Frazione dell'energia totale dell'evento
};

/// @brief Gestisce relazioni tra Eventi e Tracce
class EventTrackTable {
private:
    std::vector<int64_t> _eventIndex;
    std::vector<int64_t> _trackIndex;
    std::vector<bool> _isPrimary;
    std::vector<float> _energyFraction;

public:
    /// @brief Costruttore default
    EventTrackTable() = default;

    /// @brief Aggiunge una relazione Event-Track
    /// @param relation Dati della relazione da aggiungere
    void addRelation(const EventTrackRelation& relation);

    /// @brief Rimuove tutte le relazioni
    void clear();

    /// @brief Ritorna il numero di relazioni
    /// @return Numero di relazioni
    size_t size() const { return _eventIndex.size(); }

    /// @brief Verifica se la tabella è vuota
    /// @return true se vuota, false altrimenti
    bool empty() const { return _eventIndex.empty(); }

    /// @brief Riserva memoria per un numero specificato di relazioni
    /// @param capacity Numero di relazioni per cui riservare memoria
    void reserve(size_t capacity);

    // Accessors per i dati
    const std::vector<int64_t>& eventIndex() const { return _eventIndex; }
    const std::vector<int64_t>& trackIndex() const { return _trackIndex; }
    const std::vector<bool>& isPrimary() const { return _isPrimary; }
    const std::vector<float>& energyFraction() const { return _energyFraction; }

    /// @brief Trova tutte le tracce di un evento
    /// @param eventIdx Indice dell'evento
    /// @return Vettore di indici delle tracce nell'evento
    std::vector<int64_t> getTracksForEvent(int64_t eventIdx) const;

    /// @brief Trova la traccia primaria di un evento
    /// @param eventIdx Indice dell'evento
    /// @return Indice della traccia primaria (-1 se non trovata)
    int64_t getPrimaryTrackForEvent(int64_t eventIdx) const;

    /// @brief Trova l'evento di appartenenza di una traccia
    /// @param trackIdx Indice della traccia
    /// @return Indice dell'evento (-1 se non trovato)
    int64_t getEventForTrack(int64_t trackIdx) const;

    /// @brief Esporta in formato ROOT
    void exportToROOT(const std::string& filename, const std::string& treeName = "EventTrack") const;

    /// @brief Importa da ROOT
    void importFromROOT(const std::string& filename, const std::string& treeName = "EventTrack");
};

#endif // RELATIONS_TABLE_HH
