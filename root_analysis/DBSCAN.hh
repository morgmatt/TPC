
#include "ConstantsTPC.hh"
#include "GlobalFunctions.hh"
#include <iostream>
#include <vector>
#include <cmath>
#include <random>

using namespace std;

class DBSCAN
{
private:
    double _eps;
    int _minPts;
    double distanceXY(const Pulse& a, const Pulse& b) const
    {
        return sqrt((a.xpad - b.xpad)*(a.xpad - b.xpad) + (a.ypad - b.ypad)*(a.ypad - b.ypad));
    }

public:
    DBSCAN(double eps, int minPts) : _eps(eps), _minPts(minPts) {}
    ~DBSCAN() {}
    
    vector<int> findNeighbors(const vector<Pulse>& points, int idx);
    void expandCluster(vector<Pulse>& points, int idx, int clusterID);
    int Scan(vector<Pulse>& points);
};

vector<int> DBSCAN::findNeighbors(const vector<Pulse>& points, int idx) 
{
    std::vector<int> neighbors;
    for (size_t i = 0; i < points.size(); ++i) {
        if (distanceXY(points[idx], points[i]) <= _eps)
            neighbors.push_back(i);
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
        if (points[nIdx].clusterID == -1 || points[nIdx].clusterID == -2) {
            points[nIdx].clusterID = clusterID;
        }
    }
}

int DBSCAN::Scan(vector<Pulse>& points) 
{
    int clusterID = 0;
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
    return clusterID;
}