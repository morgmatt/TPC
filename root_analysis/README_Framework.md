# TPC Analysis Framework

Un framework moderno e modulare per l'analisi dei dati di una Time Projection Chamber (TPC), ispirato all'architettura di O2Physics di ALICE.

## 🎯 Caratteristiche Principali

### Architettura Object-Oriented

- **TPCObject**: Classe base per tutti gli oggetti TPC
- **TPCHit**: Rappresenta un singolo segnale su un pad
- **TPCCluster**: Collezione di hit raggruppati
- **TPCTrack**: Traccia ricostruita con parametri fisici
- **TPCEvent**: Evento completo con tutte le informazioni

### Sistema di Task Modulari

- **HitFinderTask**: Conversione da dati grezzi a hit
- **ClusteringTask**: Raggruppamento di hit in cluster (DBSCAN, neighbors)
- **TrackReconstructionTask**: Ricostruzione di tracce (RANSAC, Kalman)
- **EventClassificationTask**: Classificazione automatica degli eventi
- **DriftVelocityTask**: Analisi della velocità di drift
- **ChargeAnalysisTask**: Analisi del guadagno DLC
- **LaserAnalysisTask**: Analisi dei dati laser
- **TrackAnalysisTask**: Analisi dettagliata delle tracce
- **VisualizationTask**: Visualizzazione degli eventi

### Workflow Manager

- Orchestrazione automatica dei task
- Configurazione tramite file JSON
- Workflow predefiniti per analisi comuni
- Supporto per analisi personalizzate

## 🚀 Quick Start

### Compilazione

```bash
cd root_analysis
make -f Makefile_new all
```

### Utilizzo Base

#### 1. Analisi della Velocità di Drift

```bash
./bin/TPCAnalysis drift your_data.root
```

#### 2. Analisi del Guadagno (DLC)

```bash
./bin/TPCAnalysis charge your_data.root
```

#### 3. Analisi delle Tracce

```bash
./bin/TPCAnalysis tracks your_data.root
```

#### 4. Visualizzazione Eventi

```bash
./bin/TPCAnalysis visualize your_data.root 10
```

#### 5. Analisi Completa

```bash
./bin/TPCAnalysis full your_data.root
```

### Utilizzo Avanzato con Configurazione

#### 1. Creare un workflow personalizzato

```cpp
#include "TPCWorkflow.hh"

int main() {
    TPCWorkflow workflow;
    workflow.setInputFile("data.root");
    
    // Aggiungi task specifici
    workflow.addTask(std::make_shared<HitFinderTask>());
    workflow.addTask(std::make_shared<ClusteringTask>());
    
    // Configura task per muoni
    auto trackTask = std::make_shared<TrackAnalysisTask>();
    trackTask->setTargetTrackType(TPCTrack::TrackType::Muon);
    workflow.addTask(trackTask);
    
    workflow.configure();
    workflow.run();
    workflow.finalize();
    
    return 0;
}
```

#### 2. Configurazione tramite JSON

```json
{
  "workflow": {
    "input": {
      "file": "analyzed_data.root",
      "tree": "analyzed"
    }
  },
  "tasks": [
    {
      "name": "HitFinder",
      "type": "HitFinderTask",
      "parameters": {
        "amplitudeThreshold": 10.0,
        "timeWindowMin": 0.0,
        "timeWindowMax": 500.0
      }
    }
  ]
}
```

## 📊 Tipi di Analisi Supportate

### 1. Analisi per Tipo di Oggetto Fisico

#### Muoni Cosmici

```cpp
auto workflow = TPCWorkflow::createTrackAnalysisWorkflow("cosmic_data.root");
auto trackTask = std::static_pointer_cast<TrackAnalysisTask>(
    workflow.getTask("TrackAnalysis"));
trackTask->setTargetTrackType(TPCTrack::TrackType::Muon);
```

#### Particelle Alpha

```cpp
auto workflow = TPCWorkflow::createChargeAnalysisWorkflow("alpha_data.root");
// Configurazione automatica per alpha
```

#### Tracce Laser Orizzontali

```cpp
auto workflow = TPCWorkflow::createLaserAnalysisWorkflow("laser_data.root");
auto laserTask = std::static_pointer_cast<LaserAnalysisTask>(
    workflow.getTask("LaserAnalysis"));
laserTask->setLaserParameters(150.0, 30.0);
```

#### Decadimenti Kink

```cpp
// Workflow specifico per kink in sviluppo
auto workflow = TPCWorkflowUtils::createKinkAnalysisChain();
```

### 2. Workflow Predefiniti

#### Calibrazione Velocità di Drift

- Analizza eventi con tracce singole
- Separa tempi di anodo e catodo
- Produce istogrammi di distribuzione dei tempi
- Output: `drift_velocity_results.root`

#### Analisi Guadagno DLC

- Analizza distribuzioni di carica
- Supporta hit primari e totali
- Sottrazione background automatica
- Output: `charge_analysis_results.root`

#### Analisi Tracce Complete

- Ricostruzione automatica delle tracce
- Analisi dE/dx
- Distribuzione lunghezze e angoli
- Output: `track_analysis_results.root`

## 🔧 Configurazione Avanzata

### Task Configuration

#### HitFinder

```cpp
auto hitFinder = std::make_shared<HitFinderTask>();
hitFinder->setAmplitudeThreshold(15.0);  // Soglia in ADC counts
hitFinder->setTimeWindow(0.0, 400.0);    // Finestra temporale
hitFinder->setBaselineSubtraction(true); // Sottrazione baseline
```

#### Clustering

```cpp
auto clustering = std::make_shared<ClusteringTask>();
clustering->setAlgorithm(ClusteringTask::DBSCAN_3D);
clustering->setDBSCANParameters(1.5, 3);  // eps, minPts
```

#### Track Reconstruction

```cpp
auto trackReco = std::make_shared<TrackReconstructionTask>();
trackReco->setFittingAlgorithm(TrackReconstructionTask::RANSAC);
trackReco->setMaxResidual(2.0);
trackReco->setMinClusters(5);
```

### Logging

```cpp
workflow.setLogLevel(LogLevel::DEBUG);  // Per debug dettagliato
workflow.setLogLevel(LogLevel::INFO);   // Per informazioni generali
workflow.setLogLevel(LogLevel::WARNING); // Solo warning ed errori
```

## 📈 Output e Risultati

### Struttura File di Output

```
results/
├── drift_velocity_results.root     # Analisi velocità drift
├── charge_analysis_results.root    # Analisi guadagno DLC
├── track_analysis_results.root     # Analisi tracce
├── laser_analysis_results.root     # Analisi laser
└── event_displays/                 # Immagini eventi (se abilitato)
    ├── event_001.png
    ├── event_002.png
    └── ...
```

### Istogrammi Tipici

#### Drift Velocity Analysis

- `ht_1_5kV`: Distribuzione tempi di drift
- `h_anode_1_5kV`: Tempi all'anodo
- `h_cathode_1_5kV`: Tempi al catodo

#### Charge Analysis

- `hq_340V`: Distribuzione cariche totali
- `hq_prim_340V`: Cariche primarie per cluster

#### Track Analysis

- `hTrackLength`: Distribuzione lunghezze tracce
- `hdEdx`: Distribuzione energia persa
- `hTrackMap`: Mappa spaziale delle tracce

## 🔄 Migrazione dal Codice Esistente

### Script di Migrazione

```bash
make migrate-old  # Crea script helper
./migrate_analysis.sh
```

### Mapping delle Funzioni

| Vecchio Codice | Nuovo Framework |
|----------------|-----------------|
| `DriftVelocity()` | `DriftVelocityTask` |
| `DLCgain()` | `ChargeAnalysisTask` |
| `LampDLCgain()` | `LaserAnalysisTask` |
| `AnalyzeFile()` | `TPCWorkflow` con task multipli |
| `ShowEventWithClusters()` | `VisualizationTask` |

### Conversione Esempio

```cpp
// VECCHIO
int DriftVelocity(const string& filename) {
    DataReader reader(filename, "analyzed");
    TH1D* ht = new TH1D("ht", "Drift Time", SAMPLES, 0, SAMPLES);
    // ... logica analisi ...
}

// NUOVO
auto workflow = TPCWorkflow::createDriftVelocityWorkflow(filename);
workflow.run();
```

## 🧪 Testing

### Test Automatici

```bash
make test-drift     # Test analisi drift
make test-charge    # Test analisi carica
make test-tracks    # Test analisi tracce
make test-visualize # Test visualizzazione
make test-full      # Test completo
```

### Debug

```bash
make debug         # Compilazione con simboli debug
gdb ./bin/TPCAnalysis
```

## 📚 Esempi Pratici

### 1. Analisi Dati Cosmici

```cpp
// Workflow per muoni cosmici
auto workflow = TPCWorkflow::createTrackAnalysisWorkflow("cosmic_run.root");
auto trackTask = std::static_pointer_cast<TrackAnalysisTask>(
    workflow.getTask("TrackAnalysis"));

// Configurazione specifica per muoni
trackTask->setTargetTrackType(TPCTrack::TrackType::Muon);
trackTask->setOutputFile("cosmic_muons.root");

workflow.setLogLevel(LogLevel::INFO);
workflow.run();
```

### 2. Calibrazione con Laser

```cpp
// Workflow per dati laser
auto workflow = TPCWorkflow::createLaserAnalysisWorkflow("laser_calibration.root");
auto laserTask = std::static_pointer_cast<LaserAnalysisTask>(
    workflow.getTask("LaserAnalysis"));

// Parametri laser
laserTask->setLaserParameters(150.0, 30.0);  // tempo atteso, finestra
laserTask->setOutputFile("laser_calibration_results.root");

workflow.run();
```

### 3. Studio Particelle Alpha

```cpp
// Workflow per alpha
auto workflow = TPCWorkflow::createChargeAnalysisWorkflow("alpha_source.root");
auto chargeTask = std::static_pointer_cast<ChargeAnalysisTask>(
    workflow.getTask("ChargeAnalysis"));

chargeTask->setOnlyPrimaryHits(true);  // Solo hit primari
chargeTask->setOutputFile("alpha_energy_spectrum.root");

workflow.run();
```

## 🛠️ Estensioni Future

### Task Personalizzati

```cpp
class MyCustomTask : public TPCTaskBase {
public:
    MyCustomTask() : TPCTaskBase("MyAnalysis") {}
    
    void configure() override {
        // Inizializzazione
    }
    
    void process(std::shared_ptr<TPCEvent> event) override {
        // Logica di analisi personalizzata
    }
    
    void finalize() override {
        // Salvataggio risultati
    }
};
```

### Nuovi Algoritmi

- Implementazione di nuovi algoritmi di clustering
- Algoritmi di fitting avanzati (Kalman Filter)
- Machine Learning per classificazione eventi
- Algoritmi di riconoscimento pattern per kink

## 🤝 Contribuire

1. Fork del repository
2. Creazione branch feature (`git checkout -b feature/AmazingFeature`)
3. Commit delle modifiche (`git commit -m 'Add AmazingFeature'`)
4. Push del branch (`git push origin feature/AmazingFeature`)
5. Apertura Pull Request

## 📄 Licenza

Distribuito sotto licenza MIT. Vedi `LICENSE` per maggiori informazioni.

## 📞 Contatti

Per domande o supporto, contattare il team di sviluppo TPC.
