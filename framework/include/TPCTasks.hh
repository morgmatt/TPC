#ifndef TPCTASKS_HH
#define TPCTASKS_HH

#include "TPCObjects.hh"
#include "Log.hh"
#include <memory>
#include <string>
#include <TH1D.h>
#include <TH2D.h>
#include <TFile.h>
#include <TCanvas.h>
#include <TLatex.h>

// ===================================================================
// Base Task Interface
// ===================================================================
class TPCTaskBase {
protected:
    std::string _name;
    Logger _logger;
    bool _isConfigured;
    
public:
    TPCTaskBase(const std::string& name) : _name(name), _logger(LogLevel::INFO), _isConfigured(false) {}
    virtual ~TPCTaskBase() = default;
    
    virtual void configure() = 0;
    virtual void process(std::shared_ptr<TPCEvent> event) = 0;
    virtual void finalize() = 0;
    
    const std::string& getName() const { return _name; }
    bool isConfigured() const { return _isConfigured; }
    
    void setLogLevel(LogLevel level) { _logger.setLevel(level); }
};

// ===================================================================
// Hit Finder Task - converts raw data to hits
// ===================================================================
class HitFinderTask : public TPCTaskBase {
private:
    double _amplitudeThreshold;
    double _timeWindowMin, _timeWindowMax;
    bool _subtractBaseline;
    
public:
    HitFinderTask() : TPCTaskBase("HitFinder"), _amplitudeThreshold(10.0),
                      _timeWindowMin(0.0), _timeWindowMax(500.0), _subtractBaseline(true) {}
    
    void configure() override;
    void process(std::shared_ptr<TPCEvent> event) override;
    void finalize() override {}
    
    // Configuration setters
    void setAmplitudeThreshold(double threshold) { _amplitudeThreshold = threshold; }
    void setTimeWindow(double min, double max) { _timeWindowMin = min; _timeWindowMax = max; }
    void setBaselineSubtraction(bool subtract) { _subtractBaseline = subtract; }
};

// ===================================================================
// Clustering Task - groups hits into clusters
// ===================================================================
class ClusteringTask : public TPCTaskBase {
public:
    enum Algorithm {
        DBSCAN_2D = 0,
        DBSCAN_3D = 1,
        SimpleNeighbor = 2
    };
    
private:
    Algorithm _algorithm;
    double _eps;  // DBSCAN parameter
    int _minPts;  // DBSCAN parameter
    
public:
    ClusteringTask() : TPCTaskBase("Clustering"), _algorithm(DBSCAN_3D), _eps(1.5), _minPts(3) {}
    
    void configure() override;
    void process(std::shared_ptr<TPCEvent> event) override;
    void finalize() override {}
    
    void setAlgorithm(Algorithm algo) { _algorithm = algo; }
    void setDBSCANParameters(double eps, int minPts) { _eps = eps; _minPts = minPts; }
};

// ===================================================================
// Track Reconstruction Task
// ===================================================================
class TrackReconstructionTask : public TPCTaskBase {
public:
    enum FittingAlgorithm {
        RANSAC = 0,
        LinearLeastSquares = 1,
        KalmanFilter = 2
    };
    
private:
    FittingAlgorithm _algorithm;
    double _maxResidual;
    int _minClusters;
    
public:
    TrackReconstructionTask() : TPCTaskBase("TrackReconstruction"), 
                                _algorithm(RANSAC), _maxResidual(2.0), _minClusters(5) {}
    
    void configure() override;
    void process(std::shared_ptr<TPCEvent> event) override;
    void finalize() override {}
    
    void setFittingAlgorithm(FittingAlgorithm algo) { _algorithm = algo; }
    void setMaxResidual(double residual) { _maxResidual = residual; }
    void setMinClusters(int min) { _minClusters = min; }
};

// ===================================================================
// Event Classification Task
// ===================================================================
class EventClassificationTask : public TPCTaskBase {
private:
    // Classification criteria
    struct ClassificationCriteria {
        int minTracksForMuon;
        double minTrackLengthForMuon;
        double maxAlphaClusterSize;
        double kinkAngleThreshold;
        
        ClassificationCriteria() : minTracksForMuon(1), minTrackLengthForMuon(20.0),
                                   maxAlphaClusterSize(5.0), kinkAngleThreshold(0.3) {}
    } _criteria;
    
public:
    EventClassificationTask() : TPCTaskBase("EventClassification") {}
    
    void configure() override;
    void process(std::shared_ptr<TPCEvent> event) override;
    void finalize() override {}
    
    void setCriteria(const ClassificationCriteria& criteria) { _criteria = criteria; }
};

// ===================================================================
// Drift Velocity Analysis Task
// ===================================================================
class DriftVelocityTask : public TPCTaskBase {
private:
    TH1D* _hDriftTime;
    TH1D* _hAnodeTime;
    TH1D* _hCathodeTime;
    std::string _outputFile;
    
public:
    DriftVelocityTask(const std::string& outputFile = "drift_velocity_analysis.root") 
        : TPCTaskBase("DriftVelocity"), _hDriftTime(nullptr), _hAnodeTime(nullptr), 
          _hCathodeTime(nullptr), _outputFile(outputFile) {}
    
    void configure() override;
    void process(std::shared_ptr<TPCEvent> event) override;
    void finalize() override;
    
    void setOutputFile(const std::string& filename) { _outputFile = filename; }
};

// ===================================================================
// Charge Analysis Task (DLC Gain)
// ===================================================================
class ChargeAnalysisTask : public TPCTaskBase {
private:
    TH1D* _hCharge;
    TH1D* _hPrimaryCharge;
    std::string _outputFile;
    bool _onlyPrimaryHits;
    
public:
    ChargeAnalysisTask(const std::string& outputFile = "charge_analysis.root") 
        : TPCTaskBase("ChargeAnalysis"), _hCharge(nullptr), _hPrimaryCharge(nullptr),
          _outputFile(outputFile), _onlyPrimaryHits(false) {}
    
    void configure() override;
    void process(std::shared_ptr<TPCEvent> event) override;
    void finalize() override;
    
    void setOutputFile(const std::string& filename) { _outputFile = filename; }
    void setOnlyPrimaryHits(bool only) { _onlyPrimaryHits = only; }
};

// ===================================================================
// Laser Analysis Task
// ===================================================================
class LaserAnalysisTask : public TPCTaskBase {
private:
    TH1D* _hLaserCharge;
    TH1D* _hLaserTime;
    TH2D* _hLaserPattern;
    std::string _outputFile;
    
    // Laser-specific parameters
    double _expectedLaserTime;
    double _timeWindow;
    
public:
    LaserAnalysisTask(const std::string& outputFile = "laser_analysis.root") 
        : TPCTaskBase("LaserAnalysis"), _hLaserCharge(nullptr), _hLaserTime(nullptr),
          _hLaserPattern(nullptr), _outputFile(outputFile), 
          _expectedLaserTime(150.0), _timeWindow(50.0) {}
    
    void configure() override;
    void process(std::shared_ptr<TPCEvent> event) override;
    void finalize() override;
    
    void setOutputFile(const std::string& filename) { _outputFile = filename; }
    void setLaserParameters(double expectedTime, double window) {
        _expectedLaserTime = expectedTime;
        _timeWindow = window;
    }
};

// ===================================================================
// Track Analysis Task - detailed track studies
// ===================================================================
class TrackAnalysisTask : public TPCTaskBase {
private:
    TH1D* _hTrackLength;
    TH1D* _hTrackCharge;
    TH1D* _hdEdx;
    TH2D* _hTrackMap;
    std::string _outputFile;
    
    TPCTrack::TrackType _targetTrackType;
    
public:
    TrackAnalysisTask(const std::string& outputFile = "track_analysis.root") 
        : TPCTaskBase("TrackAnalysis"), _hTrackLength(nullptr), _hTrackCharge(nullptr),
          _hdEdx(nullptr), _hTrackMap(nullptr), _outputFile(outputFile),
          _targetTrackType(TPCTrack::TrackType::Unknown) {}
    
    void configure() override;
    void process(std::shared_ptr<TPCEvent> event) override;
    void finalize() override;
    
    void setOutputFile(const std::string& filename) { _outputFile = filename; }
    void setTargetTrackType(TPCTrack::TrackType type) { _targetTrackType = type; }
};

// ===================================================================
// Visualization Task
// ===================================================================
class VisualizationTask : public TPCTaskBase {
private:
    bool _saveImages;
    std::string _outputDir;
    int _maxEventsToVisualize;
    int _eventCounter;
    
public:
    VisualizationTask(const std::string& outputDir = "event_displays") 
        : TPCTaskBase("Visualization"), _saveImages(false), _outputDir(outputDir),
          _maxEventsToVisualize(-1), _eventCounter(0) {}
    
    void configure() override;
    void process(std::shared_ptr<TPCEvent> event) override;
    void finalize() override {}
    
    void setSaveImages(bool save) { _saveImages = save; }
    void setOutputDirectory(const std::string& dir) { _outputDir = dir; }
    void setMaxEvents(int max) { _maxEventsToVisualize = max; }
    
private:
    void drawEventDisplay(std::shared_ptr<TPCEvent> event);
    void drawXYView(std::shared_ptr<TPCEvent> event);
    void drawXZView(std::shared_ptr<TPCEvent> event);
    void drawYZView(std::shared_ptr<TPCEvent> event);
};

#endif // TPCTASKS_HH
