# TPC Framework - Architettura Table-Based

## 🏗️ Panoramica Architettura

Seguendo l'esempio di O2Physics, organizziamo i dati TPC in **tabelle collegate** anziché oggetti monolitici.

### Vantaggi Chiave:
- 🚀 **Performance**: Accesso ottimizzato ai dati (SOA vs AOS)
- 🔗 **Relazioni**: Linking tramite indices tra tabelle
- 🎯 **Queries**: Slicing e filtering efficienti
- 📊 **Scalabilità**: Gestione naturale di big data
- 🔄 **Modularity**: Ogni tabella/task in file separato

## 📋 Struttura Tabelle Proposte

### 1. **Events Table** (EventsTable.hh)
```cpp
// Informazioni generali per evento
struct EventData {
    int64_t globalIndex;           // ID univoco evento
    float electricField;           // Campo elettrico [V/cm]
    float driftVoltage;           // Voltaggio drift [V]
    int timestamp;                // Timestamp acquisizione
    EventType type;               // COSMIC, LASER, ALPHA, CALIBRATION
    int nHits;                    // Numero hit nell'evento
    int nTracks;                  // Numero track ricostruite
    float eventEnergy;            // Energia totale depositata
};
```

### 2. **Hits Table** (HitsTable.hh)
```cpp
// Un hit per riga - dati grezzi detector
struct HitData {
    int64_t globalIndex;          // ID univoco hit
    int64_t eventIndex;           // Link a Events table
    int padX, padY;               // Coordinate pad
    float time;                   // Tempo drift [ns]
    float amplitude;              // Ampiezza segnale [ADC]
    float charge;                 // Carica depositata [fC]
    HitStatus status;             // VALID, NOISE, SATURATED
};
```

### 3. **Clusters Table** (ClustersTable.hh)
```cpp
// Cluster di hit spazio-temporalmente correlati
struct ClusterData {
    int64_t globalIndex;          // ID univoco cluster
    int64_t eventIndex;           // Link a Events table
    float centerX, centerY;       // Centro massa [mm]
    float centerTime;             // Tempo medio [ns]
    float totalCharge;            // Carica totale cluster
    float rms;                    // RMS spaziale
    float timeSpread;             // Spread temporale
    int nHits;                    // Numero hit nel cluster
    ClusterType type;             // TRACK_LIKE, BLOB_LIKE, NOISE
};
```

### 4. **Tracks Table** (TracksTable.hh)
```cpp
// Tracce ricostruite da clustering + fitting
struct TrackData {
    int64_t globalIndex;          // ID univoco track
    int64_t eventIndex;           // Link a Events table
    float startX, startY, startZ; // Punto inizio [mm]
    float endX, endY, endZ;       // Punto fine [mm]
    float theta, phi;             // Angoli direzione [rad]
    float length;                 // Lunghezza traccia [mm]
    float totalCharge;            // Carica totale traccia
    float driftTime;              // Tempo drift medio
    int nClusters;                // Numero cluster nella traccia
    TrackType type;               // MUON, ALPHA, ELECTRON
    float chi2;                   // Qualità fit
};
```

### 5. **Hit-Cluster Relations** (HitClusterTable.hh)
```cpp
// Tabella di relazione many-to-many
struct HitClusterRelation {
    int64_t hitIndex;             // Riferimento a Hits table
    int64_t clusterIndex;         // Riferimento a Clusters table
    float weight;                 // Peso hit nel cluster [0,1]
};
```

### 6. **Cluster-Track Relations** (ClusterTrackTable.hh)
```cpp
// Tabella di relazione many-to-many
struct ClusterTrackRelation {
    int64_t clusterIndex;         // Riferimento a Clusters table
    int64_t trackIndex;           // Riferimento a Tracks table
    float residual;               // Residuo dal fit [mm]
    int positionOnTrack;          // Posizione lungo la traccia
};
```

## 🏗️ Struttura File Modulare

### Organizzazione Proposta:
```
framework/
├── include/
│   ├── tables/                    # 📋 Definizioni tabelle
│   │   ├── EventsTable.hh
│   │   ├── HitsTable.hh
│   │   ├── ClustersTable.hh
│   │   ├── TracksTable.hh
│   │   ├── HitClusterTable.hh
│   │   └── ClusterTrackTable.hh
│   ├── objects/                   # 🎯 Oggetti specifici (se necessari)
│   │   ├── TPCEvent.hh
│   │   ├── TPCHit.hh
│   │   └── TPCTrack.hh
│   ├── tasks/                     # 🔄 Task modulari
│   │   ├── HitFinderTask.hh
│   │   ├── ClusteringTask.hh
│   │   ├── TrackingTask.hh
│   │   ├── DriftVelocityTask.hh
│   │   ├── ChargeAnalysisTask.hh
│   │   └── VisualizationTask.hh
│   ├── core/                      # 🏛️ Framework core
│   │   ├── TableManager.hh        # Gestione tabelle
│   │   ├── TaskManager.hh         # Orchestrazione task
│   │   ├── DataQuery.hh           # Sistema query/slicing
│   │   └── WorkflowEngine.hh      # Engine workflow
│   └── utils/                     # 🔧 Utilities
│       ├── Logger.hh
│       ├── Config.hh
│       └── Constants.hh
├── src/
│   ├── tables/                    # Implementazioni tabelle
│   ├── tasks/                     # Implementazioni task
│   ├── core/                      # Core framework
│   └── utils/                     # Utilities
```

## 🔗 Sistema di Linking e Query

### Esempio 1: Query Cross-Table
```cpp
// Trova tutti gli hit di tracce muoniche in un evento
auto eventHits = tableManager.query()
    .from("Events")
    .join("Tracks", "eventIndex")
    .join("ClusterTrack", "trackIndex")  
    .join("HitCluster", "clusterIndex")
    .join("Hits", "hitIndex")
    .where("Events.type == COSMIC && Tracks.type == MUON")
    .select({"Hits.padX", "Hits.padY", "Hits.time", "Hits.amplitude"});
```

### Esempio 2: Slicing Temporale
```cpp
// Analizza solo hit in finestra temporale specifica
auto driftHits = tableManager.slice("Hits")
    .timeRange(100.0, 400.0)  // ns
    .amplitudeThreshold(5.0)   // ADC
    .status(HitStatus::VALID)
    .get();
```

### Esempio 3: Aggregazioni
```cpp
// Statistiche per evento
auto eventStats = tableManager.aggregate("Tracks")
    .groupBy("eventIndex")
    .count("nTracks")
    .sum("totalCharge")
    .mean("length")
    .get();
```

## 🎯 Workflow di Analisi

### Pipeline Tipica:
```cpp
// 1. Caricamento dati grezzi
HitFinderTask hitFinder;
hitFinder.processFile("raw_data.root");
// Output: Hits Table

// 2. Clustering spazio-temporale  
ClusteringTask clustering;
clustering.setInput(hitFinder.getHitsTable());
clustering.run();
// Output: Clusters Table + HitCluster Relations

// 3. Ricostruzione tracce
TrackingTask tracking;
tracking.setInput(clustering.getClustersTable());
tracking.run();
// Output: Tracks Table + ClusterTrack Relations

// 4. Analisi specifica (es. drift velocity)
DriftVelocityTask driftAnalysis;
driftAnalysis.setInput({
    tableManager.getTable("Events"),
    tableManager.getTable("Tracks"),
    tableManager.getTable("Hits")
});
driftAnalysis.run();
// Output: Risultati analisi + istogrammi
```

## 💾 Persistenza e I/O

### ROOT Integration:
```cpp
// Salvataggio tabelle in ROOT file
tableManager.saveToROOT("analysis_output.root", {
    "Events",     // TTree con EventData
    "Hits",       // TTree con HitData  
    "Clusters",   // TTree con ClusterData
    "Tracks"      // TTree con TrackData
});

// Caricamento da ROOT file
tableManager.loadFromROOT("analysis_output.root");
```

### Formati Supportati:
- 🌳 **ROOT TTrees**: Compatibilità con codice esistente
- 📊 **Arrow/Parquet**: Performance e interoperabilità
- 💾 **HDF5**: Big data e parallel I/O
- 🗄️ **SQLite**: Query SQL native

## ⚡ Performance Optimizations

### Memory Layout (SOA):
```cpp
// PRIMA (AOS - Array of Structures)
struct Hit { int x, y; float time, amp; };
std::vector<Hit> hits;  // Poor cache locality

// DOPO (SOA - Structure of Arrays)  
struct HitsTable {
    std::vector<int> padX, padY;
    std::vector<float> time, amplitude;
    // Excellent cache locality per operazioni vectorized
};
```

### SIMD Optimizations:
```cpp
// Operazioni vectorized su colonne
void applyAmplitudeThreshold(HitsTable& hits, float threshold) {
    auto& amps = hits.amplitude;
    auto& status = hits.status;
    
    #pragma omp simd
    for (size_t i = 0; i < amps.size(); ++i) {
        if (amps[i] < threshold) {
            status[i] = HitStatus::NOISE;
        }
    }
}
```

## 🧪 Testing Strategy

### Unit Tests per Tabelle:
```cpp
TEST(HitsTable, BasicOperations) {
    HitsTable hits;
    hits.addHit({0, 5, 10, 150.0, 25.5, 0, 0, HitStatus::VALID});
    
    EXPECT_EQ(hits.size(), 1);
    EXPECT_EQ(hits.padX[0], 5);
    EXPECT_DOUBLE_EQ(hits.time[0], 150.0);
}

TEST(TableManager, CrossTableQuery) {
    TableManager tm;
    // Setup test data...
    
    auto result = tm.query()
        .from("Hits")
        .join("Clusters", "eventIndex")
        .where("amplitude > 10.0")
        .get();
        
    EXPECT_GT(result.size(), 0);
}
```

## 🔄 Migration Strategy

### Fase 1: Creazione Tabelle Base
- [ ] Implementare strutture dati SOA
- [ ] TableManager con operazioni CRUD
- [ ] Conversione da DataReader legacy

### Fase 2: Query Engine  
- [ ] Sistema query fluent API
- [ ] Join operations tra tabelle
- [ ] Slicing e filtering ottimizzati

### Fase 3: Task Integration
- [ ] Refactor task per usare tabelle
- [ ] Pipeline di analisi table-based
- [ ] Performance benchmarking

### Fase 4: Advanced Features
- [ ] Parallel processing
- [ ] Distributed computing
- [ ] Machine learning integration

Questa architettura ti darà la flessibilità e performance di O2Physics adattata ai dati TPC! 🚀
