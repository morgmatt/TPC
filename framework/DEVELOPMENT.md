# TPC Framework - Setup e Sviluppo

## 📁 Struttura del Framework

```
framework/
├── include/           # Header files (.hh)
│   ├── TPCObjects.hh     # Classi oggetti TPC
│   ├── TPCTasks.hh       # Task modulari
│   ├── TPCWorkflow.hh    # Workflow manager
│   ├── ConstantsTPC.hh   # Costanti TPC
│   ├── Log.hh           # Sistema logging
│   ├── DataReader.hh    # Lettore dati (legacy)
│   └── GlobalFunctions.hh # Funzioni globali
├── src/              # Implementation files (.cxx)
│   ├── TPCObjects.cxx
│   ├── TPCTasks.cxx
│   └── TPCWorkflow.cxx
├── examples/         # Esempi di utilizzo
│   └── TPCAnalysisExample.cxx
├── config/          # File di configurazione
│   └── config_example.json
├── docs/            # Documentazione
│   └── FRAMEWORK_COMPARISON.md
├── bin/             # Eseguibili compilati
├── obj/             # File oggetto
├── Makefile         # Build system
└── README.md        # Questo file
```

## 🚀 Quick Start

### 1. Compilazione

```bash
cd framework
make all
```

### 2. Test Veloce

```bash
# Test con dati di esempio (sostituire con il tuo file)
./bin/TPCAnalysis drift ../root_data/your_analyzed_data.root
```

### 3. Tutti i tipi di analisi disponibili

```bash
./bin/TPCAnalysis drift data.root      # Drift velocity
./bin/TPCAnalysis charge data.root     # Charge analysis
./bin/TPCAnalysis tracks data.root     # Track analysis
./bin/TPCAnalysis laser data.root      # Laser analysis
./bin/TPCAnalysis visualize data.root  # Event visualization
./bin/TPCAnalysis full data.root       # Full analysis
```

## 🔧 Sviluppo

### Workflow di Sviluppo

1. **Branching**: Lavoriamo sul branch `new-org`
2. **Testing**: Ogni modifica deve essere testata
3. **Commit**: Commit atomici con messaggi chiari
4. **Documentation**: Aggiornare docs per nuove feature

### Struttura Commit

```
git add framework/
git commit -m "feat: add TPC analysis framework

- Add object-oriented TPC classes (Hit, Cluster, Track, Event)
- Implement modular task system (HitFinder, Clustering, etc.)
- Create workflow manager for orchestrating analysis
- Support for multiple analysis types (drift, charge, tracks, laser)
- Configuration via JSON files
- Backward compatibility with existing DataReader

Refs: #issue-number"
```

### Prossimi Passi

#### Fase 1: Base Implementation (Settimane 1-2)

- [ ] **Completare implementazioni stub**
  - [ ] Implementare algoritmi clustering (DBSCAN, KMeans)
  - [ ] Implementare fitting tracce (RANSAC, Kalman)
  - [ ] Migliorare conversione DataReader → TPCEvent

- [ ] **Testing Framework**
  - [ ] Unit tests per ogni classe
  - [ ] Integration tests per workflow completi
  - [ ] Performance benchmarks

- [ ] **Compatibilità Legacy**
  - [ ] Wrapper per funzioni esistenti (DriftVelocity, DLCgain)
  - [ ] Script migrazione automatica
  - [ ] Validazione risultati vs. codice esistente

#### Fase 2: Advanced Features (Settimane 3-4)

- [ ] **Configurazione JSON**
  - [ ] Parser completo per config files
  - [ ] Validazione configurazioni
  - [ ] Template per diversi tipi di analisi

- [ ] **Algoritmi Avanzati**
  - [ ] Machine Learning per event classification
  - [ ] Algoritmi di pattern recognition per kink
  - [ ] Calibrazione automatica

- [ ] **Performance**
  - [ ] Parallel processing
  - [ ] Memory optimization
  - [ ] I/O optimization

#### Fase 3: Production Ready (Settimane 5-6)

- [ ] **Production Features**
  - [ ] Batch processing per molti file
  - [ ] Error handling robusto
  - [ ] Progress monitoring
  - [ ] Resource management

- [ ] **Documentation**
  - [ ] Doxygen documentation
  - [ ] Tutorial completi
  - [ ] Best practices guide

### File Chiave da Implementare

#### 1. Algoritmi Clustering (Priorità Alta)

```cpp
// In TPCTasks.cxx - ClusteringTask::process()
// Implementare DBSCAN 3D per clustering spazio-temporale
```

#### 2. Track Fitting (Priorità Alta)

```cpp
// In TPCTasks.cxx - TrackReconstructionTask::process()
// Implementare RANSAC per fitting robusto delle tracce
```

#### 3. Event Classification (Priorità Media)

```cpp
// In TPCTasks.cxx - EventClassificationTask::process()
// Migliorare logica di classificazione automatica
```

#### 4. Configurazione JSON (Priorità Media)

```cpp
// In TPCWorkflow.cxx - loadWorkflowFromConfig()
// Parser JSON per configurazioni dinamiche
```

### Testing Strategy

#### Unit Tests

```cpp
// Esempio: test/TestTPCObjects.cxx
TEST(TPCHit, BasicConstruction) {
    TPCHit hit(5, 10, 150.0, 25.5);
    EXPECT_EQ(hit.getPadX(), 5);
    EXPECT_EQ(hit.getPadY(), 10);
    EXPECT_DOUBLE_EQ(hit.getTime(), 150.0);
    EXPECT_DOUBLE_EQ(hit.getAmplitude(), 25.5);
}

TEST(TPCCluster, PropertyCalculation) {
    TPCCluster cluster;
    auto hit1 = std::make_shared<TPCHit>(0, 0, 100.0, 10.0);
    auto hit2 = std::make_shared<TPCHit>(1, 1, 105.0, 15.0);
    
    cluster.addHit(hit1);
    cluster.addHit(hit2);
    cluster.calculateProperties();
    
    EXPECT_GT(cluster.getTotalCharge(), 0);
    EXPECT_GT(cluster.getTimeSpread(), 0);
}
```

#### Integration Tests

```bash
# test/integration_test.sh
#!/bin/bash

# Test drift velocity analysis
echo "Testing drift velocity analysis..."
./bin/TPCAnalysis drift test_data/cosmic_sample.root
if [ $? -eq 0 ]; then
    echo "✅ Drift velocity test passed"
else
    echo "❌ Drift velocity test failed"
    exit 1
fi

# Test charge analysis
echo "Testing charge analysis..."
./bin/TPCAnalysis charge test_data/alpha_sample.root
if [ $? -eq 0 ]; then
    echo "✅ Charge analysis test passed"
else
    echo "❌ Charge analysis test failed"
    exit 1
fi
```

### Debug e Troubleshooting

#### Logging Levels

```cpp
// Per debug dettagliato
workflow.setLogLevel(LogLevel::DEBUG);

// Per performance
workflow.setLogLevel(LogLevel::WARNING);
```

#### Common Issues

1. **Compilation Errors**

   ```bash
   # Se ROOT non è trovato
   export ROOTSYS=/path/to/root
   source $ROOTSYS/bin/thisroot.sh
   
   # Se mancano dipendenze
   make clean && make all
   ```

2. **Runtime Errors**

   ```bash
   # Memory issues
   valgrind --leak-check=full ./bin/TPCAnalysis drift data.root
   
   # Performance profiling
   gprof ./bin/TPCAnalysis gmon.out > profile.txt
   ```

3. **Data Issues**

   ```cpp
   // Validazione input
   if (event->getNHits() == 0) {
       logger.warning("Empty event, skipping");
       continue;
   }
   ```

## 📋 Checklist Pre-Commit

- [ ] Codice compila senza warning
- [ ] Tests passano
- [ ] Documentation aggiornata
- [ ] Memoria gestita correttamente (no leaks)
- [ ] Performance accettabile
- [ ] Compatibilità con codice esistente

## 🤝 Contributing Guidelines

1. **Code Style**
   - Nomi classi: `PascalCase` (es. `TPCEvent`)
   - Nomi metodi: `camelCase` (es. `getAmplitude()`)
   - Membri privati: `_underscorePrefix` (es. `_amplitude`)

2. **Commit Messages**
   - `feat:` per nuove feature
   - `fix:` per bug fixes
   - `refactor:` per refactoring
   - `docs:` per documentazione
   - `test:` per test

3. **Pull Requests**
   - Descrizione chiara delle modifiche
   - Tests inclusi
   - Riferimenti a issues

## 📞 Support

Per domande o problemi:

1. Controllare questo README
2. Vedere `docs/FRAMEWORK_COMPARISON.md`
3. Controllare existing issues
4. Aprire nuovo issue con dettagli completi
