# 🚂 Pragmatic TPC Framework

Un framework **semplice e modulare** per l'analisi dei dati TPC, progettato con l'approccio "vagoni del treno" dove ogni task è un modulo indipendente che può essere facilmente aggiunto al workflow.

## ✨ Caratteristiche Principali

- ✅ **Semplice da usare**: Basta includere i header e compilare
- 🔧 **Modulare**: Ogni analisi è un task separato
- 🚂 **Workflow**: Componi i task come vagoni di un treno
- 📊 **Table-based**: Dati organizzati in tabelle efficienti
- 🎯 **Pragmatico**: Semplice per iniziare, potente quando serve
- 🔄 **Compatibile**: Facile transizione dal codice esistente

## 🏗️ Architettura

```
📦 TPC Pragmatic Framework
├── 🚂 TPCFramework.hh      # Header principale - include tutto
├── 🛤️  core/               # Componenti base del framework  
│   ├── TPCTask.hh          # Classe base per task + Config
│   ├── DataManager.hh      # Gestore centralizzato dati
│   └── Workflow.hh         # Sistema workflow modulare
├── 📊 tables/              # Tabelle dati (SOA design)
│   └── HitsTable.hh        # Tabella hit TPC
├── 🚂 tasks/               # Task di analisi modulari
│   ├── DriftVelocityTask.hh # Analisi drift velocity
│   └── HitFinderTask.hh     # Hit finding esempio
├── 📝 examples/            # Esempi e test
│   ├── test_workflow.cxx    # Test base workflow
│   └── test_multi_task.cxx  # Test multi-task
└── 🛠️  utils/              # Utilities (future)
```

## 🚀 Quick Start

### 1. Compilazione Rapida (Makefile)
```bash
cd pragmatic_framework
make test
```

### 2. Compilazione Moderna (CMake)
```bash
cd pragmatic_framework
mkdir build && cd build
cmake .. && make
ctest
```

Vedi [BUILD_SYSTEMS.md](BUILD_SYSTEMS.md) per dettagli completi sui sistemi di build.

### 2. Esempio Base
```cpp
#include "TPCFramework.hh"  // Header unificato - include tutto!

int main() {
    // 1. Stampa info framework
    TPCFramework::printInfo();
    
    // 2. Crea workflow
    Workflow workflow;
    
    // 3. Carica dati (TODO: da DataReader)
    // workflow.loadData("mydata.root");
    
    // 4. Aggiungi task
    auto driftTask = std::make_shared<DriftVelocityTask>();
    workflow.addTask(driftTask);
    
    // 5. Esegui tutto
    workflow.configure();
    workflow.run();
    workflow.finalize();
    
    return 0;
}
```

## 🔧 Come Creare un Nuovo Task

### Passo 1: Eredita da TPCTask
```cpp
#include "core/TPCTask.hh"

class MyNewTask : public TPCTask {
public:
    std::string getName() const override {
        return "MyNewTask";
    }
    
    void configure(const Config& config) override {
        // Setup parametri
    }
    
    void process(DataManager& data) override {
        auto hits = data.getHits();
        // La tua analisi qui
    }
};
```

### Passo 2: Aggiungi al Workflow
```cpp
workflow.addTask(std::make_shared<MyNewTask>());
```

## 📋 Task Disponibili

### DriftVelocityTask
Calcola la drift velocity dai dati TPC.

**Parametri configurabili:**
- `voltage_hv`: Tensione di drift [V]
- `pressure`: Pressione gas [bar]  
- `drift_length`: Lunghezza drift [cm]
- `amplitude_threshold`: Soglia ADC

**Esempio configurazione:**
```cpp
auto task = std::make_shared<DriftVelocityTask>();
auto& config = task->getConfig();
config.set("voltage_hv", 250.0);
config.set("amplitude_threshold", 100.0);
```

## 🎯 Vantaggi del Workflow

### 🚂 "Vagoni del Treno"
Ogni task è un vagone che:
- ✅ Ha una funzione specifica
- ✅ Può essere aggiunto/rimosso facilmente
- ✅ Riceve dati dal DataManager
- ✅ Può essere riutilizzato in workflow diversi

### 📊 DataManager Condiviso
- ✅ Un unico oggetto con tutti i dati
- ✅ Task comunicano tramite tabelle condivise
- ✅ Memory layout efficiente (SOA)
- ✅ Facile debugging e monitoraggio

### ⚙️ Configurazione Flessibile
- ✅ Ogni task ha parametri propri
- ✅ Configurazione runtime
- ✅ Valori di default sensati
- ✅ TODO: Caricamento da file JSON

## 🔄 Migrazione dal Codice Esistente

### Invece di:
```cpp
// Vecchio approccio monolitico
driftVelocity(data, voltage, pressure);
dlcAnalysis(data, threshold, window);
trackFinding(data, parameters);
```

### Usa:
```cpp
// Nuovo approccio modulare
Workflow workflow;
workflow.addTask(std::make_shared<DriftVelocityTask>());
workflow.addTask(std::make_shared<DLCAnalysisTask>());  
workflow.addTask(std::make_shared<TrackFindingTask>());
workflow.run();
```

## 📈 Prossimi Sviluppi

### Task da Implementare
- [ ] **HitFinderTask**: Trova hit dai raw data
- [ ] **ClusteringTask**: Raggruppa hit in cluster
- [ ] **TrackFindingTask**: Ricostruzione tracce
- [ ] **DLCAnalysisTask**: Analisi gain DLC
- [ ] **LaserAnalysisTask**: Analisi dati laser

### Funzionalità in Arrivo
- [ ] **DataReader Integration**: Caricamento automatico da ROOT
- [ ] **JSON Configuration**: File di configurazione esterni
- [ ] **Results Tables**: Tabelle per risultati intermedi
- [ ] **Parallel Execution**: Task paralleli quando possibile
- [ ] **Performance Monitoring**: Metriche di performance

## 🛠️ File del Framework

```
📦 pragmatic_framework/
├── 📄 TPCFramework.hh           # ⭐ Header principale (usa questo!)
├── 📄 Makefile                  # Build system avanzato
├── 📄 README.md                 # Documentazione principale
│
├── 🛤️  core/                    # Componenti base
│   ├── TPCTask.hh               # Classe base task + Config
│   ├── DataManager.hh           # Gestore dati centralizzato  
│   ├── Workflow.hh              # Sistema workflow
│   └── README.md                # Doc componenti core
│
├── � tables/                   # Tabelle dati (SOA)
│   ├── HitsTable.hh             # Tabella hit TPC
│   └── README.md                # Doc design tabelle
│
├── 🚂 tasks/                    # Task analisi modulari
│   ├── DriftVelocityTask.hh     # Sostituisce driftVelocity.cxx
│   ├── HitFinderTask.hh         # Esempio preprocessing
│   └── README.md                # Doc task e pattern
│
├── � examples/                 # Esempi e test
│   ├── test_workflow.cxx        # Test base
│   ├── test_multi_task.cxx      # Test pipeline
│   └── README.md                # Doc esempi
│
└── �️  utils/                   # Utilities (future)
    └── README.md                # Doc utilities
```

## 💡 Filosofia del Framework

> **"Semplice per iniziare, potente quando serve"**

1. **Start Small**: Inizia con il minimal necessario
2. **Grow Organically**: Aggiungi complessità solo quando serve
3. **Stay Practical**: Ogni feature deve risolvere un problema reale
4. **Keep Modular**: Ogni pezzo deve poter vivere da solo

## 🎯 Conclusioni

Questo framework è stato progettato per fisici, non per informatici. È:

- ✅ **Facile da capire**: Architecture chiara e ben documentata
- ✅ **Facile da estendere**: Basta creare un nuovo task
- ✅ **Facile da debuggare**: Ogni step è tracciabile
- ✅ **Facile da migrare**: Trasforma le funzioni esistenti in task

**Il risultato**: Un workflow TPC che funziona come un treno con vagoni modulari! 🚂✨
