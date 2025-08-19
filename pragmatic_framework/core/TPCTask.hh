#ifndef TPC_TASK_HH
#define TPC_TASK_HH

#include <string>
#include <iostream>
#include <map>
#include "../utils/Log.hh"

// Forward declarations
class DataManager;
class Config;

/// @brief Classe base per tutti i task TPC
/// Ogni task è un "vagone" che può essere attaccato al workflow
/// Ora con supporto logging avanzato
class TPCTask {
protected:
    /// @brief Logger specifico del task
    mutable TPCLogging::Logger _logger;
    
public:
    TPCTask() : _logger(TPCLogging::LogLevel::INFO, "") {}
    
    virtual ~TPCTask() = default;

    /// @brief Nome del task (per debug e logging)
    virtual std::string getName() const = 0;

    /// @brief Configurazione del task (opzionale)
    /// @param config Oggetto configurazione (da file JSON o parametri)
    virtual void configure(const Config& config) {
        // Configura il logger con il nome del task
        _logger.setName(getName());
        _logger.info("Task configurato");
    }

    /// @brief Inizializzazione del task (opzionale)
    /// Chiamato una volta prima di processare i dati
    virtual void initialize() {
        _logger.debug("Task inizializzato");
    }

    /// @brief Elaborazione dati - METODO PRINCIPALE
    /// Ogni task implementa la sua logica qui
    /// @param data Manager che contiene tutte le tabelle (hits, clusters, tracks, etc.)
    virtual void process(DataManager& data) = 0;

    /// @brief Finalizzazione del task (opzionale)
    /// Chiamato una volta dopo aver processato tutti i dati
    /// Utile per salvare risultati, chiudere file, etc.
    virtual void finalize() {
        _logger.success("Task finalizzato");
    }

    /// @brief Metodo di convenienza per stampare info del task
    virtual void printInfo() const {
        _logger.info("Task: " + getName());
    }

    // ===== LOGGING CONVENIENCE METHODS =====
    
    /// @brief Accesso al logger del task
    TPCLogging::Logger& getLogger() { return _logger; }
    const TPCLogging::Logger& getLogger() const { return _logger; }
    
    /// @brief Metodi di logging rapidi
    void logError(const std::string& msg) const { _logger.error(msg); }
    void logWarning(const std::string& msg) const { _logger.warning(msg); }
    void logInfo(const std::string& msg) const { _logger.info(msg); }
    void logDebug(const std::string& msg) const { _logger.debug(msg); }
    void logSuccess(const std::string& msg) const { _logger.success(msg); }
    void logProgress(const std::string& task, int current, int total) const { 
        _logger.progress(task, current, total); 
    }
};

/// @brief Configurazione semplice per i task
/// Per ora solo parametri base, estendibile in futuro
class Config {
private:
    std::map<std::string, float> _floatParams;
    std::map<std::string, int> _intParams;
    std::map<std::string, std::string> _stringParams;

public:
    /// @brief Imposta parametro float
    void setFloat(const std::string& name, float value) { _floatParams[name] = value; }
    
    /// @brief Ottiene parametro float
    float getFloat(const std::string& name, float defaultValue = 0.0f) const {
        auto it = _floatParams.find(name);
        return (it != _floatParams.end()) ? it->second : defaultValue;
    }

    /// @brief Imposta parametro int
    void setInt(const std::string& name, int value) { _intParams[name] = value; }
    
    /// @brief Ottiene parametro int
    int getInt(const std::string& name, int defaultValue = 0) const {
        auto it = _intParams.find(name);
        return (it != _intParams.end()) ? it->second : defaultValue;
    }

    /// @brief Imposta parametro string
    void setString(const std::string& name, const std::string& value) { _stringParams[name] = value; }
    
    /// @brief Ottiene parametro string
    std::string getString(const std::string& name, const std::string& defaultValue = "") const {
        auto it = _stringParams.find(name);
        return (it != _stringParams.end()) ? it->second : defaultValue;
    }
    
    // Metodi convenienti per tipi comuni
    void set(const std::string& name, double value) { setFloat(name, static_cast<float>(value)); }
    void set(const std::string& name, float value) { setFloat(name, value); }
    void set(const std::string& name, int value) { setInt(name, value); }
    void set(const std::string& name, const std::string& value) { setString(name, value); }
    
    double get(const std::string& name, double defaultValue = 0.0) const { 
        return static_cast<double>(getFloat(name, static_cast<float>(defaultValue))); 
    }
};

#endif // TPC_TASK_HH
