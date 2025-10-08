#ifndef DBSCAN_HH
#define DBSCAN_HH

#include "ConstantsTPC.hh"

#include <iostream>
#include <vector>
#include <cmath>
#include <random>

using namespace std;

class DBSCAN // Density-Based Spatial Clustering of Applications with Noise
{
private:
    double _eps;
    int _minPts;
    int _planeID; // 0 = XY, 1 = YZ, 2 = XZ
    double distanceXY(const Pulse& a, const Pulse& b) const
    {
        double dx = (double)a.xpad - (double)b.xpad;
        double dy = (double)a.ypad - (double)b.ypad;
        return sqrt(dx * dx + dy * dy);
    }
    double distanceYZ(const Pulse& a, const Pulse& b) const
    {
        double dz = (double)a.time - (double)b.time;
        double dy = (double)a.ypad - (double)b.ypad;
        return sqrt(dz * dz + dy * dy);
    }
    double distanceXZ(const Pulse& a, const Pulse& b) const
    {
        double dx = (double)a.xpad - (double)b.xpad;
        double dz = (double)a.time - (double)b.time;
        return sqrt(dx * dx + dz * dz);
    }

public:
    DBSCAN(double eps, int minPts, int planeID) : _eps(eps), _minPts(minPts), _planeID(planeID) {}
    ~DBSCAN() {}
    
    void changeParameters(double newEps, int newMinPts, int newPlane);
    vector<int> findNeighbors(const vector<Pulse>& points, int idx);
    void expandCluster(vector<Pulse>& points, int idx, int clusterID);
    int Scan(vector<Pulse>& points);
};

void DBSCAN::changeParameters(double newEps, int newMinPts, int newPlane)
{
    _eps = newEps;
    _minPts = newMinPts;
    _planeID = newPlane;
}


vector<int> DBSCAN::findNeighbors(const vector<Pulse>& points, int idx) 
{
    std::vector<int> neighbors;
    for (size_t i = 0; i < points.size(); ++i) {
        switch (_planeID) {
            case 0: // XY
                if (distanceXY(points[idx], points[i]) <= _eps)
                    neighbors.push_back(i);
                break;
            case 1: // YZ
                if (distanceYZ(points[idx], points[i]) <= _eps)
                    neighbors.push_back(i);
                break;
            case 2: // XZ
                if (distanceXZ(points[idx], points[i]) <= _eps)
                    neighbors.push_back(i);
                break;
            default: 
                throw invalid_argument("Invalid planeID");
        } 
    }
    return neighbors;
}

void DBSCAN::expandCluster(vector<Pulse>& points, int idx, int clusterID) 
{
    auto neighbors = findNeighbors(points, idx);
    if (neighbors.size() < _minPts) {
        points[idx].clusterID = -2; // noise
        return;
    }

    points[idx].clusterID = clusterID;
    for (size_t i = 0; i < neighbors.size(); ++i) {
        int nIdx = neighbors[i];
        if (!points[nIdx].visited) {
            points[nIdx].visited = true;
            auto newNeighbors = findNeighbors(points, nIdx);
            if (newNeighbors.size() >= _minPts)
                neighbors.insert(neighbors.end(), newNeighbors.begin(), newNeighbors.end());
        }
        if (points[nIdx].clusterID == -1 || points[nIdx].clusterID == -2 || points[nIdx].clusterID == 0) {
            points[nIdx].clusterID = clusterID;
        }
    }
}

int DBSCAN::Scan(vector<Pulse>& points) 
{
    int clusterID = 1;
    for (size_t i = 0; i < points.size(); ++i) {
        if (points[i].visited) continue;
        points[i].visited = true;
        auto neighbors = findNeighbors(points, i);
        if (neighbors.size() < _minPts) {
            points[i].clusterID = -2; // noise
        } else {
            expandCluster(points, i, clusterID);
            clusterID++;
        }
    }
    return clusterID - 1;
}


#endif // DBSCAN_HH