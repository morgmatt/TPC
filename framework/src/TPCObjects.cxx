#include "TPCObjects.hh"
#include <iostream>
#include <cmath>

ClassImp(TPCObject)
ClassImp(TPCHit)
ClassImp(TPCCluster)
ClassImp(TPCTrack)
ClassImp(TPCEvent)

// ===================================================================
// TPCCluster implementation
// ===================================================================

void TPCCluster::calculateProperties() {
    if (_hits.empty()) return;
    
    // Calculate center of mass
    double sumX = 0, sumY = 0, sumZ = 0;
    double sumCharge = 0;
    double minTime = 1e6, maxTime = -1e6;
    double minX = 1e6, maxX = -1e6;
    double minY = 1e6, maxY = -1e6;
    
    for (const auto& hit : _hits) {
        double charge = hit->getAmplitude();
        sumX += hit->getX() * charge;
        sumY += hit->getY() * charge;
        sumZ += hit->getZ() * charge;
        sumCharge += charge;
        
        // Time spread
        if (hit->getTime() < minTime) minTime = hit->getTime();
        if (hit->getTime() > maxTime) maxTime = hit->getTime();
        
        // Spatial spread
        if (hit->getX() < minX) minX = hit->getX();
        if (hit->getX() > maxX) maxX = hit->getX();
        if (hit->getY() < minY) minY = hit->getY();
        if (hit->getY() > maxY) maxY = hit->getY();
    }
    
    if (sumCharge > 0) {
        _centerX = sumX / sumCharge;
        _centerY = sumY / sumCharge;
        _centerZ = sumZ / sumCharge;
    }
    
    _totalCharge = sumCharge;
    _timeSpread = maxTime - minTime;
    _spatialSpread = std::sqrt((maxX - minX) * (maxX - minX) + (maxY - minY) * (maxY - minY));
    
    // Set quality based on properties
    _quality = (_hits.size() > 3 && _spatialSpread > 0.5) ? 1.0 : 0.5;
}

// ===================================================================
// TPCTrack implementation
// ===================================================================

void TPCTrack::calculateTrackParameters() {
    if (_clusters.empty()) return;
    
    // Calculate track endpoints and direction
    double sumX = 0, sumY = 0, sumZ = 0;
    double sumCharge = 0;
    
    for (const auto& cluster : _clusters) {
        double charge = cluster->getTotalCharge();
        sumX += cluster->getCenterX() * charge;
        sumY += cluster->getCenterY() * charge;
        sumZ += cluster->getCenterZ() * charge;
        sumCharge += charge;
        
        // Update total charge
        _totalCharge += charge;
    }
    
    if (_clusters.size() >= 2) {
        // Simple linear fit for start/end points
        auto firstCluster = _clusters.front();
        auto lastCluster = _clusters.back();
        
        _startX = firstCluster->getCenterX();
        _startY = firstCluster->getCenterY();
        _startZ = firstCluster->getCenterZ();
        
        _endX = lastCluster->getCenterX();
        _endY = lastCluster->getCenterY();
        _endZ = lastCluster->getCenterZ();
        
        // Calculate direction
        double dx = _endX - _startX;
        double dy = _endY - _startY;
        double dz = _endZ - _startZ;
        _length = std::sqrt(dx*dx + dy*dy + dz*dz);
        
        if (_length > 0) {
            _dirX = dx / _length;
            _dirY = dy / _length;
            _dirZ = dz / _length;
        }
        
        // Calculate dE/dx
        if (_length > 0) {
            _dEdx = _totalCharge / _length;
        }
    }
    
    // Set quality based on fit
    _quality = (_clusters.size() > 5 && _length > 10.0) ? 1.0 : 0.5;
}

bool TPCTrack::isGoodTrack() const {
    return (_clusters.size() >= 5 && 
            _length > 10.0 && 
            _chi2 / _ndf < 5.0 && 
            _quality > 0.5);
}

// ===================================================================
// TPCEvent implementation
// ===================================================================

void TPCEvent::calculateEventProperties() {
    _totalCharge = 0;
    _multiplicity = 0;
    
    // Calculate total charge from all hits
    for (const auto& hit : _hits) {
        _totalCharge += hit->getAmplitude();
        if (hit->getAmplitude() > 10.0) { // Threshold for multiplicity
            _multiplicity++;
        }
    }
    
    // Set quality based on event properties
    if (_tracks.size() == 1 && _tracks[0]->isGoodTrack()) {
        _quality = 1.0; // Good single track event
    } else if (_tracks.size() > 1) {
        _quality = 0.8; // Multiple track event
    } else {
        _quality = 0.3; // No good tracks
    }
}

void TPCEvent::clear() {
    _hits.clear();
    _clusters.clear();
    _tracks.clear();
    _totalCharge = 0;
    _multiplicity = 0;
    _eventTime = 0;
    _quality = 0;
}
