# 🏗️ Build Systems

Il TPC Pragmatic Framework supporta **due sistemi di build** per massima flessibilità:

## 🚀 CMake (Raccomandato)

Sistema di build moderno e cross-platform.

### Quick Start
```bash
mkdir build && cd build
cmake ..
make -j$(nproc)
ctest  # Esegue tutti i test
```

### Vantaggi
- ✅ **Cross-platform**: Windows, Linux, macOS
- ✅ **Modern C++**: Gestione automatica dipendenze
- ✅ **IDE Support**: Genera progetti per VS Code, CLion, etc.
- ✅ **Testing**: Integrazione CTest automatica
- ✅ **Scalabile**: Facile aggiungere nuove librerie

### Target Disponibili
```bash
make test_workflow      # Solo test workflow base
make test_multi_task    # Solo test multi-task  
make test_framework     # Solo test completo
make                    # Tutti i target

# Testing
ctest                   # Esegue tutti i test
ctest --verbose         # Test con output dettagliato
```

## 🔧 Makefile (Tradizionale)

Sistema semplice e immediato per sviluppo rapido.

### Quick Start
```bash
make test              # Compila e esegue tutto
```

### Vantaggi
- ✅ **Veloce**: Setup immediato, zero configurazione
- ✅ **Semplice**: Un comando e funziona
- ✅ **Compatibile**: Funziona ovunque ci sia make
- ✅ **Trasparente**: Vedi esattamente cosa viene eseguito

### Target Disponibili
```bash
make all               # Compila tutti gli esempi
make test_workflow     # Compila test workflow base
make test_multi_task   # Compila test multi-task
make test_framework    # Compila test completo
make test              # Compila ed esegue tutti i test
make clean             # Pulisce file compilati
make info              # Mostra informazioni framework
make structure         # Mostra struttura file
```

## 🎯 Quale Scegliere?

### Usa **CMake** se:
- 🔬 Sviluppi in team
- 🏗️ Vuoi integrazione IDE  
- 🧪 Usi testing automatico
- 📦 Pianifichi distribuzione
- 🔄 Lavori su più piattaforme

### Usa **Makefile** se:
- ⚡ Vuoi semplicità immediata
- 🔧 Fai sviluppo rapido/prototipazione
- 🎯 Lavori solo su Linux
- 📝 Stai imparando il framework

## 📁 Struttura Build

```
📦 Framework Build Structure
├── 🏗️ CMake Build
│   └── build/
│       ├── bin/                # Eseguibili
│       ├── CMakeCache.txt      # Cache CMake
│       └── CTestTestfile.cmake # Test configuration
│
└── 🔧 Makefile Build  
    ├── test_workflow          # Eseguibili diretti
    ├── test_multi_task        # nella root
    └── test_framework
```

## 🔄 Workflow Sviluppo

### Sviluppo Normale
```bash
# Cambio rapido e test
make test

# Oppure
cd build && make && ctest
```

### Pulizia Completa
```bash
# Makefile
make clean

# CMake  
rm -rf build && mkdir build && cd build && cmake ..
```

## 🎛️ Configurazione Avanzata

### CMake Build Types
```bash
# Debug build
cmake -DCMAKE_BUILD_TYPE=Debug ..

# Release build (default)
cmake -DCMAKE_BUILD_TYPE=Release ..
```

### Makefile Customization
Modifica direttamente il `Makefile` per:
- Flags del compilatore
- Path di ROOT personalizzati
- Target aggiuntivi

## 📊 Performance Comparison

| Feature | CMake | Makefile |
|---------|-------|----------|
| Setup time | 🟡 ~2s | 🟢 ~0s |
| Build time | 🟢 Parallel | 🟡 Sequential |
| IDE support | 🟢 Excellent | 🟡 Basic |
| Cross-platform | 🟢 Yes | 🔴 Linux only |
| Learning curve | 🟡 Medium | 🟢 Easy |

## 🎯 Raccomandazione

**Per iniziare**: Usa il Makefile  
**Per produzione**: Passa a CMake

Entrambi i sistemi sono completamente funzionali e mantengono la stessa struttura del framework!
