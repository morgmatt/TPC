# 📝 Examples & Tests

Questa cartella contiene esempi d'uso e test del framework.

## 📋 File Disponibili

### `test_workflow.cxx`
- **Scopo**: Test base del workflow con un singolo task
- **Features**: 
  - Dimostra uso base del framework
  - Configurazione parametri
  - Esecuzione singolo task

### `test_multi_task.cxx`
- **Scopo**: Test workflow con multiple task
- **Features**:
  - Pipeline con 2+ task in sequenza
  - Condivisione dati tra task
  - Timing e performance monitoring

### `../test_framework_main.cxx`
- **Scopo**: Test completo usando header unificato
- **Features**:
  - Usa `TPCFramework.hh` 
  - Test di integrazione completo
  - Esempio di best practices

## 🚀 Come Eseguire i Test

```bash
# Compila tutti i test
make all

# Esegui tutti i test
make test

# Solo compilazione
make check

# Test singoli
./test_workflow
./test_multi_task  
./test_framework
```

## 🎯 Progressione degli Esempi

1. **`test_workflow`**: Inizia qui per capire i concetti base
2. **`test_multi_task`**: Poi vedi come comporre task multipli
3. **`test_framework`**: Infine l'uso professionale completo

## 🔧 Template per Nuovi Esempi

Crea un nuovo esempio copiando un esistente:

```cpp
#include "TPCFramework.hh"

int main() {
    // 1. Crea workflow
    Workflow workflow;
    
    // 2. Carica dati
    // workflow.loadData("myfile.root");
    
    // 3. Configura task
    auto myTask = std::make_shared<MyTask>();
    workflow.addTask(myTask);
    
    // 4. Esegui
    workflow.configure();
    workflow.run();
    workflow.finalize();
    
    return 0;
}
```

## 📊 Output Attesi

I test producono output dettagliato che mostra:
- ✅ Configurazione task
- ✅ Timing di esecuzione  
- ✅ Risultati numerici
- ✅ Statistiche performance
- ✅ Status delle tabelle dati

## 🔮 Esempi Futuri

- **`benchmark_performance.cxx`**: Test di performance
- **`example_real_data.cxx`**: Esempio con dati reali
- **`tutorial_new_task.cxx`**: Tutorial creazione task
- **`integration_root.cxx`**: Integrazione con ROOT
