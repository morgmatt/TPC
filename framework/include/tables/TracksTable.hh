#ifndef TRACKS_TABLE_HH
#define TRACKS_TABLE_HH

#include <vector>
#include <cstdint>

/// @brief Enum per il tipo di traccia TPC
enum class TrackType {
    MUON = 0,         ///< Traccia di muone (MIP)
    ALPHA = 1,        ///< Traccia di particella alpha
    ELECTRON = 2,     ///< Traccia di elettrone
    PION = 3,         ///< Traccia di pione
    PROTON = 4,       ///< Traccia di protone
    KINK = 5,         ///< Traccia con kink (decadimento)
    FRAGMENT = 6,     ///< Frammento di traccia
    NOISE = 7,        ///< Traccia spuria/rumore
    UNKNOWN = 8       ///< Tipo non classificato
};

/// @brief Enum per la qualità del fit della traccia
enum class TrackQuality {
    EXCELLENT = 0,    ///< Fit eccellente (chi2/ndf < 1)
    GOOD = 1,         ///< Fit buono (chi2/ndf < 2)
    FAIR = 2,         ///< Fit accettabile (chi2/ndf < 5)
    POOR = 3,         ///< Fit povero (chi2/ndf >= 5)
    FAILED = 4        ///< Fit fallito
};

/// @brief Struttura dati per una singola traccia TPC
struct TrackData {
    int64_t globalIndex;      ///< ID univoco della traccia
    int64_t eventIndex;       ///< Link all'evento (Events table)
    float startX, startY, startZ; ///< Punto di inizio [mm]
    float endX, endY, endZ;   ///< Punto di fine [mm]
    float theta;             ///< Angolo polare [rad]
    float phi;               ///< Angolo azimutale [rad]
    float length;            ///< Lunghezza traccia [mm]
    float totalCharge;       ///< Carica totale traccia [fC]
    float driftTime;         ///< Tempo di drift medio [ns]
    int nClusters;           ///< Numero di cluster nella traccia
    TrackType type;          ///< Tipo di traccia
    float chi2;              ///< Chi-quadro del fit
    int ndf;                 ///< Gradi di libertà del fit
    TrackQuality quality;    ///< Qualità del fit
    float energy;            ///< Energia depositata [keV]
    float dEdx;              ///< Perdita di energia specifica [keV/mm]
    float straightness;      ///< Misura di rettilineità [0-1]
    float momentum;          ///< Momento stimato [MeV/c]
};

/// @brief Tabella per gestire collezioni di tracce TPC
/// Implementazione Structure-of-Arrays (SOA) per ottimizzazioni performance
class TracksTable {
private:
    std::vector<int64_t> _globalIndex;
    std::vector<int64_t> _eventIndex;
    std::vector<float> _startX, _startY, _startZ;
    std::vector<float> _endX, _endY, _endZ;
    std::vector<float> _theta;
    std::vector<float> _phi;
    std::vector<float> _length;
    std::vector<float> _totalCharge;
    std::vector<float> _driftTime;
    std::vector<int> _nClusters;
    std::vector<TrackType> _type;
    std::vector<float> _chi2;
    std::vector<int> _ndf;
    std::vector<TrackQuality> _quality;
    std::vector<float> _energy;
    std::vector<float> _dEdx;
    std::vector<float> _straightness;
    std::vector<float> _momentum;

public:
    /// @brief Costruttore default
    TracksTable() = default;

    /// @brief Aggiunge una traccia alla tabella
    /// @param track Dati della traccia da aggiungere
    void addTrack(const TrackData& track);

    /// @brief Rimuove tutte le tracce dalla tabella
    void clear();

    /// @brief Ritorna il numero di tracce nella tabella
    /// @return Numero di tracce
    size_t size() const { return _globalIndex.size(); }

    /// @brief Verifica se la tabella è vuota
    /// @return true se vuota, false altrimenti
    bool empty() const { return _globalIndex.empty(); }

    /// @brief Riserva memoria per un numero specificato di tracce
    /// @param capacity Numero di tracce per cui riservare memoria
    void reserve(size_t capacity);

    // Accessors per i dati (const e non-const)
    const std::vector<int64_t>& globalIndex() const { return _globalIndex; }
    const std::vector<int64_t>& eventIndex() const { return _eventIndex; }
    const std::vector<float>& startX() const { return _startX; }
    const std::vector<float>& startY() const { return _startY; }
    const std::vector<float>& startZ() const { return _startZ; }
    const std::vector<float>& endX() const { return _endX; }
    const std::vector<float>& endY() const { return _endY; }
    const std::vector<float>& endZ() const { return _endZ; }
    const std::vector<float>& theta() const { return _theta; }
    const std::vector<float>& phi() const { return _phi; }
    const std::vector<float>& length() const { return _length; }
    const std::vector<float>& totalCharge() const { return _totalCharge; }
    const std::vector<float>& driftTime() const { return _driftTime; }
    const std::vector<int>& nClusters() const { return _nClusters; }
    const std::vector<TrackType>& type() const { return _type; }
    const std::vector<float>& chi2() const { return _chi2; }
    const std::vector<int>& ndf() const { return _ndf; }
    const std::vector<TrackQuality>& quality() const { return _quality; }
    const std::vector<float>& energy() const { return _energy; }
    const std::vector<float>& dEdx() const { return _dEdx; }
    const std::vector<float>& straightness() const { return _straightness; }
    const std::vector<float>& momentum() const { return _momentum; }

    // Accessors non-const per modifiche
    std::vector<int64_t>& globalIndex() { return _globalIndex; }
    std::vector<int64_t>& eventIndex() { return _eventIndex; }
    std::vector<float>& startX() { return _startX; }
    std::vector<float>& startY() { return _startY; }
    std::vector<float>& startZ() { return _startZ; }
    std::vector<float>& endX() { return _endX; }
    std::vector<float>& endY() { return _endY; }
    std::vector<float>& endZ() { return _endZ; }
    std::vector<float>& theta() { return _theta; }
    std::vector<float>& phi() { return _phi; }
    std::vector<float>& length() { return _length; }
    std::vector<float>& totalCharge() { return _totalCharge; }
    std::vector<float>& driftTime() { return _driftTime; }
    std::vector<int>& nClusters() { return _nClusters; }
    std::vector<TrackType>& type() { return _type; }
    std::vector<float>& chi2() { return _chi2; }
    std::vector<int>& ndf() { return _ndf; }
    std::vector<TrackQuality>& quality() { return _quality; }
    std::vector<float>& energy() { return _energy; }
    std::vector<float>& dEdx() { return _dEdx; }
    std::vector<float>& straightness() { return _straightness; }
    std::vector<float>& momentum() { return _momentum; }

    /// @brief Ottiene i dati di una traccia specifica per index
    /// @param index Indice della traccia (0-based)
    /// @return Struttura TrackData con i dati della traccia
    TrackData getTrack(size_t index) const;

    /// @brief Trova tracce per evento
    /// @param eventIdx Indice dell'evento
    /// @return Vettore di indici delle tracce nell'evento specificato
    std::vector<size_t> findByEvent(int64_t eventIdx) const;

    /// @brief Trova tracce per tipo
    /// @param trackType Tipo di traccia da cercare
    /// @return Vettore di indici delle tracce del tipo specificato
    std::vector<size_t> findByType(TrackType trackType) const;

    /// @brief Trova tracce per qualità del fit
    /// @param trackQuality Qualità del fit da cercare
    /// @return Vettore di indici delle tracce con la qualità specificata
    std::vector<size_t> findByQuality(TrackQuality trackQuality) const;

    /// @brief Trova tracce per soglia di lunghezza
    /// @param minLength Lunghezza minima [mm]
    /// @return Vettore di indici delle tracce sopra soglia lunghezza
    std::vector<size_t> findByLengthThreshold(float minLength) const;

    /// @brief Trova tracce per soglia di energia
    /// @param minEnergy Energia minima [keV]
    /// @return Vettore di indici delle tracce sopra soglia energia
    std::vector<size_t> findByEnergyThreshold(float minEnergy) const;

    /// @brief Trova tracce per range angolare
    /// @param minTheta Angolo theta minimo [rad]
    /// @param maxTheta Angolo theta massimo [rad]
    /// @param minPhi Angolo phi minimo [rad]
    /// @param maxPhi Angolo phi massimo [rad]
    /// @return Vettore di indici delle tracce nel range angolare
    std::vector<size_t> findByAngularRange(float minTheta, float maxTheta, float minPhi, float maxPhi) const;

    /// @brief Trova tracce per range di dE/dx
    /// @param minDEdx dE/dx minimo [keV/mm]
    /// @param maxDEdx dE/dx massimo [keV/mm]
    /// @return Vettore di indici delle tracce nel range dE/dx
    std::vector<size_t> findByDEdxRange(float minDEdx, float maxDEdx) const;

    /// @brief Classifica automaticamente le tracce in base alle proprietà
    void classifyTracks();

    /// @brief Calcola proprietà derivate per tutte le tracce
    void calculateDerivedProperties();

    /// @brief Applica cut di qualità sulle tracce
    /// @param minLength Lunghezza minima [mm]
    /// @param maxChi2NDF Chi2/ndf massimo
    /// @param minClusters Numero minimo di cluster
    /// @return Vettore di indici delle tracce che passano i cut
    std::vector<size_t> applyQualityCuts(float minLength = 10.0, float maxChi2NDF = 5.0, int minClusters = 3) const;

    /// @brief Calcola angolo tra due tracce
    /// @param idx1 Indice prima traccia
    /// @param idx2 Indice seconda traccia
    /// @return Angolo tra le tracce [rad]
    float calculateAngleBetweenTracks(size_t idx1, size_t idx2) const;

    /// @brief Trova tracce intersecanti
    /// @param trackIdx Indice della traccia di riferimento
    /// @param maxDistance Distanza massima di intersezione [mm]
    /// @return Vettore di indici delle tracce intersecanti
    std::vector<size_t> findIntersectingTracks(size_t trackIdx, float maxDistance) const;

    /// @brief Identifica possibili kink (cambi di direzione)
    /// @param maxAngleChange Massimo cambio di angolo per kink [rad]
    /// @return Vettore di indici delle tracce con possibili kink
    std::vector<size_t> identifyKinks(float maxAngleChange = 0.1) const;

    /// @brief Calcola velocità di drift media dalle tracce cosmiche
    /// @param trackType Tipo di tracce da usare (default: MUON)
    /// @return Velocità di drift [mm/ns]
    float calculateDriftVelocity(TrackType trackType = TrackType::MUON) const;

    /// @brief Calcola statistiche sulla tabella
    /// @return Struttura con statistiche aggregate
    struct Statistics {
        size_t totalTracks;
        float avgLength;
        float avgEnergy;
        float avgDEdx;
        float avgChi2NDF;
        std::map<TrackType, size_t> typeCounts;
        std::map<TrackQuality, size_t> qualityCounts;
        std::pair<float, float> lengthRange;   // min/max lunghezza
        std::pair<float, float> energyRange;   // min/max energia
        std::pair<float, float> angleRange;    // min/max theta
        float driftVelocity;                   // velocità drift calcolata
    };
    Statistics calculateStatistics() const;

    /// @brief Esporta la tabella in formato ROOT TTree
    /// @param filename Nome del file ROOT di output
    /// @param treeName Nome del TTree
    void exportToROOT(const std::string& filename, const std::string& treeName = "Tracks") const;

    /// @brief Importa dati da ROOT TTree
    /// @param filename Nome del file ROOT
    /// @param treeName Nome del TTree
    void importFromROOT(const std::string& filename, const std::string& treeName = "Tracks");

    /// @brief Combina due tabelle di tracce
    /// @param other Altra tabella da combinare
    /// @param indexOffset Offset da applicare agli indici globali
    void merge(const TracksTable& other, int64_t indexOffset = 0);
};

/// @brief Converte TrackType in stringa per debug/output
/// @param type Tipo traccia da convertire
/// @return Stringa rappresentante il tipo
std::string trackTypeToString(TrackType type);

/// @brief Converte stringa in TrackType
/// @param typeStr Stringa del tipo traccia
/// @return TrackType corrispondente
TrackType stringToTrackType(const std::string& typeStr);

/// @brief Converte TrackQuality in stringa per debug/output
/// @param quality Qualità traccia da convertire
/// @return Stringa rappresentante la qualità
std::string trackQualityToString(TrackQuality quality);

/// @brief Converte stringa in TrackQuality
/// @param qualityStr Stringa della qualità traccia
/// @return TrackQuality corrispondente
TrackQuality stringToTrackQuality(const std::string& qualityStr);

#endif // TRACKS_TABLE_HH
