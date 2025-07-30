#ifndef TABLE_MANAGER_HH
#define TABLE_MANAGER_HH

#include <memory>
#include <unordered_map>
#include <string>
#include <vector>
#include <functional>

// Forward declarations delle tabelle
class EventsTable;
class HitsTable;
class ClustersTable;
class TracksTable;
class HitClusterTable;
class ClusterTrackTable;
class EventTrackTable;

/// @brief Gestisce tutte le tabelle TPC e fornisce un'interfaccia unificata
/// Ispirato al sistema di tabelle di O2Physics
class TableManager {
private:
    // Tabelle principali
    std::shared_ptr<EventsTable> _eventsTable;
    std::shared_ptr<HitsTable> _hitsTable;
    std::shared_ptr<ClustersTable> _clustersTable;
    std::shared_ptr<TracksTable> _tracksTable;
    
    // Tabelle di relazione
    std::shared_ptr<HitClusterTable> _hitClusterTable;
    std::shared_ptr<ClusterTrackTable> _clusterTrackTable;
    std::shared_ptr<EventTrackTable> _eventTrackTable;
    
    // Registry delle tabelle per accesso generico
    std::unordered_map<std::string, void*> _tableRegistry;

public:
    /// @brief Costruttore - inizializza tutte le tabelle
    TableManager();

    /// @brief Distruttore
    ~TableManager() = default;

    // Accessors per le tabelle principali
    std::shared_ptr<EventsTable> getEventsTable() { return _eventsTable; }
    std::shared_ptr<HitsTable> getHitsTable() { return _hitsTable; }
    std::shared_ptr<ClustersTable> getClustersTable() { return _clustersTable; }
    std::shared_ptr<TracksTable> getTracksTable() { return _tracksTable; }
    
    // Accessors per le tabelle di relazione
    std::shared_ptr<HitClusterTable> getHitClusterTable() { return _hitClusterTable; }
    std::shared_ptr<ClusterTrackTable> getClusterTrackTable() { return _clusterTrackTable; }
    std::shared_ptr<EventTrackTable> getEventTrackTable() { return _eventTrackTable; }

    /// @brief Resetta tutte le tabelle (rimuove tutti i dati)
    void clearAllTables();

    /// @brief Ottiene statistiche generali su tutte le tabelle
    struct GlobalStatistics {
        size_t totalEvents;
        size_t totalHits;
        size_t totalClusters;
        size_t totalTracks;
        size_t totalHitClusterRelations;
        size_t totalClusterTrackRelations;
        size_t totalEventTrackRelations;
        float memoryUsageMB;
    };
    GlobalStatistics getGlobalStatistics() const;

    /// @brief Esporta tutte le tabelle in un file ROOT
    /// @param filename Nome del file ROOT di output
    /// @param includeRelations Se includere anche le tabelle di relazione
    void exportAllToROOT(const std::string& filename, bool includeRelations = true) const;

    /// @brief Importa tutte le tabelle da un file ROOT
    /// @param filename Nome del file ROOT di input
    /// @param includeRelations Se importare anche le tabelle di relazione
    void importAllFromROOT(const std::string& filename, bool includeRelations = true);

    /// @brief Valida la consistenza delle relazioni tra tabelle
    /// @return true se tutte le relazioni sono consistenti
    bool validateTableConsistency() const;

    /// @brief Ottimizza la memoria delle tabelle (compattazione)
    void optimizeMemory();

    /// @brief Fornisce informazioni di debug su tutte le tabelle
    void printDebugInfo() const;

    // Forward declaration per DataQuery
    class DataQuery;
    
    /// @brief Crea una query fluent per interrogare le tabelle
    /// @return Oggetto DataQuery per costruire query complesse
    DataQuery query();

    /// @brief Applica una funzione a tutti gli eventi
    /// @param func Funzione da applicare (riceve indice evento)
    template<typename Func>
    void forEachEvent(Func&& func);

    /// @brief Applica una funzione a tutti gli hit di un evento
    /// @param eventIdx Indice dell'evento
    /// @param func Funzione da applicare (riceve indice hit)
    template<typename Func>
    void forEachHitInEvent(int64_t eventIdx, Func&& func);

    /// @brief Applica una funzione a tutte le tracce di un evento
    /// @param eventIdx Indice dell'evento
    /// @param func Funzione da applicare (riceve indice traccia)
    template<typename Func>
    void forEachTrackInEvent(int64_t eventIdx, Func&& func);
};

/// @brief Classe per costruire query complesse sulle tabelle
/// Implementa pattern fluent interface come in O2Physics
class TableManager::DataQuery {
private:
    TableManager* _manager;
    std::string _primaryTable;
    std::vector<std::string> _joinedTables;
    std::vector<std::string> _whereConditions;
    std::vector<std::string> _selectedColumns;
    std::string _groupByColumn;
    std::string _orderByColumn;
    bool _ascending = true;
    int _limitCount = -1;

public:
    /// @brief Costruttore interno
    /// @param manager Riferimento al TableManager
    DataQuery(TableManager* manager);

    /// @brief Specifica la tabella principale della query
    /// @param tableName Nome della tabella ("Events", "Hits", "Clusters", "Tracks")
    /// @return Riferimento per chaining
    DataQuery& from(const std::string& tableName);

    /// @brief Aggiunge un join con un'altra tabella
    /// @param tableName Nome della tabella da joinare
    /// @param joinKey Chiave di join (es. "eventIndex")
    /// @return Riferimento per chaining
    DataQuery& join(const std::string& tableName, const std::string& joinKey);

    /// @brief Aggiunge una condizione WHERE
    /// @param condition Condizione SQL-like (es. "amplitude > 10.0")
    /// @return Riferimento per chaining
    DataQuery& where(const std::string& condition);

    /// @brief Specifica le colonne da selezionare
    /// @param columns Vettore di nomi colonne
    /// @return Riferimento per chaining
    DataQuery& select(const std::vector<std::string>& columns);

    /// @brief Raggruppa per una colonna
    /// @param column Nome della colonna per GROUP BY
    /// @return Riferimento per chaining
    DataQuery& groupBy(const std::string& column);

    /// @brief Ordina per una colonna
    /// @param column Nome della colonna per ORDER BY
    /// @param ascending Se ordinamento crescente (default) o decrescente
    /// @return Riferimento per chaining
    DataQuery& orderBy(const std::string& column, bool ascending = true);

    /// @brief Limita il numero di risultati
    /// @param count Numero massimo di risultati
    /// @return Riferimento per chaining
    DataQuery& limit(int count);

    /// @brief Esegue la query e ritorna i risultati
    /// @return Struttura con i risultati della query
    struct QueryResult {
        std::vector<std::vector<float>> data;  // Dati numerici
        std::vector<std::string> columnNames;  // Nomi delle colonne
        size_t rowCount;                       // Numero di righe
        std::string executionTime;             // Tempo di esecuzione
    };
    QueryResult execute();

    /// @brief Esegue la query e ritorna solo gli indici dei record matching
    /// @return Vettore di indici che soddisfano la query
    std::vector<size_t> getMatchingIndices();

    /// @brief Conta il numero di record che soddisfano la query
    /// @return Numero di record matching
    size_t count();
};

/// @brief Classe helper per slicing e filtering ottimizzati
/// Fornisce operazioni vectorizzate sulle tabelle
class TableSlicer {
private:
    TableManager* _manager;

public:
    /// @brief Costruttore
    /// @param manager Riferimento al TableManager
    TableSlicer(TableManager* manager);

    /// @brief Slice temporale degli hit
    /// @param minTime Tempo minimo [ns]
    /// @param maxTime Tempo massimo [ns]
    /// @return Indici degli hit nella finestra temporale
    std::vector<size_t> sliceHitsByTime(float minTime, float maxTime);

    /// @brief Slice spaziale degli hit
    /// @param minX Coordinata X minima
    /// @param maxX Coordinata X massima
    /// @param minY Coordinata Y minima
    /// @param maxY Coordinata Y massima
    /// @return Indici degli hit nella regione spaziale
    std::vector<size_t> sliceHitsByRegion(int minX, int maxX, int minY, int maxY);

    /// @brief Filter per ampiezza degli hit (operazione SIMD)
    /// @param threshold Soglia di ampiezza
    /// @return Indici degli hit sopra soglia
    std::vector<size_t> filterHitsByAmplitude(float threshold);

    /// @brief Slice delle tracce per tipo
    /// @param trackType Tipo di traccia
    /// @return Indici delle tracce del tipo specificato
    std::vector<size_t> sliceTracksByType(const std::string& trackType);

    /// @brief Slice degli eventi per tipo
    /// @param eventType Tipo di evento
    /// @return Indici degli eventi del tipo specificato
    std::vector<size_t> sliceEventsByType(const std::string& eventType);

    /// @brief Combina più slice con operazioni logiche
    /// @param slice1 Primo slice
    /// @param slice2 Secondo slice
    /// @param operation Operazione ("AND", "OR", "XOR")
    /// @return Slice risultante
    std::vector<size_t> combineSlices(const std::vector<size_t>& slice1,
                                     const std::vector<size_t>& slice2,
                                     const std::string& operation);

    /// @brief Applica slice temporale a cascata (hit → cluster → track)
    /// @param minTime Tempo minimo [ns]
    /// @param maxTime Tempo massimo [ns]
    /// @return Struct con slice di hit, cluster e tracce
    struct CascadedSlice {
        std::vector<size_t> hitIndices;
        std::vector<size_t> clusterIndices;
        std::vector<size_t> trackIndices;
    };
    CascadedSlice cascadedTimeSlice(float minTime, float maxTime);
};

// Template implementations
template<typename Func>
void TableManager::forEachEvent(Func&& func) {
    if (!_eventsTable) return;
    for (size_t i = 0; i < _eventsTable->size(); ++i) {
        func(i);
    }
}

template<typename Func>
void TableManager::forEachHitInEvent(int64_t eventIdx, Func&& func) {
    if (!_hitsTable) return;
    auto hitIndices = _hitsTable->findByEvent(eventIdx);
    for (auto hitIdx : hitIndices) {
        func(hitIdx);
    }
}

template<typename Func>
void TableManager::forEachTrackInEvent(int64_t eventIdx, Func&& func) {
    if (!_tracksTable || !_eventTrackTable) return;
    auto trackIndices = _eventTrackTable->getTracksForEvent(eventIdx);
    for (auto trackIdx : trackIndices) {
        func(trackIdx);
    }
}

#endif // TABLE_MANAGER_HH
