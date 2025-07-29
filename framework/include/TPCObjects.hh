#ifndef TPCOBJECTS_HH
#define TPCOBJECTS_HH

#include <vector>
#include <memory>
#include <TObject.h>
#include "ConstantsTPC.hh"

// Forward declarations
class TPCEvent;
class TPCTrack;
class TPCCluster;
class TPCHit;

// ===================================================================
// Base TPC Object - all TPC objects inherit from this
// ===================================================================
class TPCObject : public TObject {
protected:
    int _id;
    double _quality;
    
public:
    TPCObject(int id = -1) : _id(id), _quality(0.0) {}
    virtual ~TPCObject() = default;
    
    int getId() const { return _id; }
    void setId(int id) { _id = id; }
    double getQuality() const { return _quality; }
    void setQuality(double q) { _quality = q; }
    
    ClassDef(TPCObject, 1)
};

// ===================================================================
// TPC Hit - represents a single pad signal
// ===================================================================
class TPCHit : public TPCObject {
private:
    int _padX, _padY;
    double _time, _amplitude, _integral, _baseline;
    int _status;
    
public:
    TPCHit() : TPCObject(), _padX(-1), _padY(-1), _time(0), _amplitude(0), 
               _integral(0), _baseline(0), _status(0) {}
    
    TPCHit(int padX, int padY, double time, double amplitude) 
        : TPCObject(), _padX(padX), _padY(padY), _time(time), _amplitude(amplitude),
          _integral(0), _baseline(0), _status(1) {}
    
    // Getters
    int getPadX() const { return _padX; }
    int getPadY() const { return _padY; }
    int getPadNumber() const { return padNum(_padX, _padY); }
    double getTime() const { return _time; }
    double getAmplitude() const { return _amplitude; }
    double getIntegral() const { return _integral; }
    double getBaseline() const { return _baseline; }
    int getStatus() const { return _status; }
    
    // Position in physical coordinates
    double getX() const { return _padX * PAD_WIDTH; }
    double getY() const { return _padY * PAD_HEIGHT; }
    double getZ() const { return _time * V_DRIFT * SAMPLING_TIME; }
    
    // Setters
    void setPad(int x, int y) { _padX = x; _padY = y; }
    void setTime(double t) { _time = t; }
    void setAmplitude(double a) { _amplitude = a; }
    void setIntegral(double i) { _integral = i; }
    void setBaseline(double b) { _baseline = b; }
    void setStatus(int s) { _status = s; }
    
    ClassDef(TPCHit, 1)
};

// ===================================================================
// TPC Cluster - collection of hits
// ===================================================================
class TPCCluster : public TPCObject {
public:
    enum ClusterType {
        Unknown = 0,
        Alpha = 1,
        TrackSegment = 2,
        Noise = 3,
        Delta = 4,
        Kink = 5
    };
    
private:
    std::vector<std::shared_ptr<TPCHit>> _hits;
    ClusterType _type;
    double _centerX, _centerY, _centerZ;
    double _totalCharge;
    double _timeSpread, _spatialSpread;
    
public:
    TPCCluster() : TPCObject(), _type(Unknown), _centerX(0), _centerY(0), 
                   _centerZ(0), _totalCharge(0), _timeSpread(0), _spatialSpread(0) {}
    
    // Hit management
    void addHit(std::shared_ptr<TPCHit> hit) { _hits.push_back(hit); }
    const std::vector<std::shared_ptr<TPCHit>>& getHits() const { return _hits; }
    size_t getNHits() const { return _hits.size(); }
    
    // Properties
    ClusterType getType() const { return _type; }
    void setType(ClusterType type) { _type = type; }
    
    double getCenterX() const { return _centerX; }
    double getCenterY() const { return _centerY; }
    double getCenterZ() const { return _centerZ; }
    
    double getTotalCharge() const { return _totalCharge; }
    double getTimeSpread() const { return _timeSpread; }
    double getSpatialSpread() const { return _spatialSpread; }
    
    // Calculate cluster properties
    void calculateProperties();
    
    ClassDef(TPCCluster, 1)
};

// ===================================================================
// TPC Track - reconstructed particle trajectory
// ===================================================================
class TPCTrack : public TPCObject {
public:
    enum TrackType {
        Unknown = 0,
        Muon = 1,
        LaserHorizontal = 2,
        Alpha = 3,
        KinkParent = 4,
        KinkDaughter = 5
    };
    
private:
    std::vector<std::shared_ptr<TPCCluster>> _clusters;
    TrackType _type;
    
    // Track parameters
    double _startX, _startY, _startZ;
    double _endX, _endY, _endZ;
    double _dirX, _dirY, _dirZ;
    double _length;
    double _chi2;
    int _ndf;
    
    // Physics quantities
    double _driftTime;
    double _totalCharge;
    double _dEdx;
    
public:
    TPCTrack() : TPCObject(), _type(Unknown), _startX(0), _startY(0), _startZ(0),
                 _endX(0), _endY(0), _endZ(0), _dirX(0), _dirY(0), _dirZ(0),
                 _length(0), _chi2(0), _ndf(0), _driftTime(0), _totalCharge(0), _dEdx(0) {}
    
    // Cluster management
    void addCluster(std::shared_ptr<TPCCluster> cluster) { _clusters.push_back(cluster); }
    const std::vector<std::shared_ptr<TPCCluster>>& getClusters() const { return _clusters; }
    size_t getNClusters() const { return _clusters.size(); }
    
    // Track type
    TrackType getType() const { return _type; }
    void setType(TrackType type) { _type = type; }
    
    // Geometry
    double getStartX() const { return _startX; }
    double getStartY() const { return _startY; }
    double getStartZ() const { return _startZ; }
    double getEndX() const { return _endX; }
    double getEndY() const { return _endY; }
    double getEndZ() const { return _endZ; }
    
    double getDirectionX() const { return _dirX; }
    double getDirectionY() const { return _dirY; }
    double getDirectionZ() const { return _dirZ; }
    
    double getLength() const { return _length; }
    double getChi2() const { return _chi2; }
    int getNDF() const { return _ndf; }
    
    // Physics
    double getDriftTime() const { return _driftTime; }
    double getTotalCharge() const { return _totalCharge; }
    double getdEdx() const { return _dEdx; }
    
    // Setters
    void setStartPoint(double x, double y, double z) { _startX = x; _startY = y; _startZ = z; }
    void setEndPoint(double x, double y, double z) { _endX = x; _endY = y; _endZ = z; }
    void setDirection(double x, double y, double z) { _dirX = x; _dirY = y; _dirZ = z; }
    void setLength(double l) { _length = l; }
    void setFitQuality(double chi2, int ndf) { _chi2 = chi2; _ndf = ndf; }
    void setDriftTime(double dt) { _driftTime = dt; }
    void setTotalCharge(double q) { _totalCharge = q; }
    void setdEdx(double dedx) { _dEdx = dedx; }
    
    // Analysis methods
    void calculateTrackParameters();
    bool isGoodTrack() const;
    
    ClassDef(TPCTrack, 1)
};

// ===================================================================
// TPC Event - complete event information
// ===================================================================
class TPCEvent : public TPCObject {
private:
    int _eventNumber;
    int _runNumber;
    EventType _eventType;
    
    std::vector<std::shared_ptr<TPCHit>> _hits;
    std::vector<std::shared_ptr<TPCCluster>> _clusters;
    std::vector<std::shared_ptr<TPCTrack>> _tracks;
    
    // Event-level quantities
    double _totalCharge;
    int _multiplicity;
    double _eventTime;
    
public:
    TPCEvent() : TPCObject(), _eventNumber(-1), _runNumber(-1), _eventType(EventType::NoiseOnly),
                 _totalCharge(0), _multiplicity(0), _eventTime(0) {}
    
    TPCEvent(int eventNum, int runNum) : TPCObject(), _eventNumber(eventNum), _runNumber(runNum),
                                         _eventType(EventType::NoiseOnly), _totalCharge(0), 
                                         _multiplicity(0), _eventTime(0) {}
    
    // Event identification
    int getEventNumber() const { return _eventNumber; }
    int getRunNumber() const { return _runNumber; }
    EventType getEventType() const { return _eventType; }
    void setEventType(EventType type) { _eventType = type; }
    
    // Object collections
    void addHit(std::shared_ptr<TPCHit> hit) { _hits.push_back(hit); }
    void addCluster(std::shared_ptr<TPCCluster> cluster) { _clusters.push_back(cluster); }
    void addTrack(std::shared_ptr<TPCTrack> track) { _tracks.push_back(track); }
    
    const std::vector<std::shared_ptr<TPCHit>>& getHits() const { return _hits; }
    const std::vector<std::shared_ptr<TPCCluster>>& getClusters() const { return _clusters; }
    const std::vector<std::shared_ptr<TPCTrack>>& getTracks() const { return _tracks; }
    
    size_t getNHits() const { return _hits.size(); }
    size_t getNClusters() const { return _clusters.size(); }
    size_t getNTracks() const { return _tracks.size(); }
    
    // Event properties
    double getTotalCharge() const { return _totalCharge; }
    int getMultiplicity() const { return _multiplicity; }
    double getEventTime() const { return _eventTime; }
    
    void setTotalCharge(double q) { _totalCharge = q; }
    void setMultiplicity(int m) { _multiplicity = m; }
    void setEventTime(double t) { _eventTime = t; }
    
    // Analysis methods
    void calculateEventProperties();
    void clear();
    
    ClassDef(TPCEvent, 1)
};

#endif // TPCOBJECTS_HH
