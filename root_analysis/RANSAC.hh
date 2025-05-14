#ifndef RANSAC_HH
#define RANSAC_HH

#include "ConstantsTPC.hh"
#include "GlobalFunctions.hh"

using namespace std;

class RANSAC
{
private:
    double _distanceThreshold;
    int _iterations;
    int _minInliers;

    TVector3 PulseToTVector3(const Pulse& pulse)
    {
        double x = XCoord(pulse.xpad);
        double y = YCoord(pulse.ypad);
        double time = TimeFromSample(pulse.time);
        double z = ZCoord(time);
        return TVector3(x, y, z);
    }

    double distancePointLine(const TVector3& point, const TVector3& x0, const TVector3& dir)
    {
        TVector3 v = point - x0;
        double dist = v.Cross(dir).Mag() / dir.Mag();
        return dist;
    }

public:
    RANSAC(double distanceThreshold, int iterations, int minInliers)
        : _distanceThreshold(distanceThreshold), _iterations(iterations), _minInliers(minInliers) {};
    ~RANSAC() {};

    vector<int> FindTrack(const vector<Pulse>& pulses, vector<bool>& usedPulses);
    int MultipleTrackSearch(vector<Pulse>& pulses);

    //void SaveTracks(const vector<Track>& tracks, const vector<Pulse>& pulses, const string& filename);
};

vector<int> RANSAC::FindTrack(const vector<Pulse>& pulses, vector<bool>& usedPulses)
{
    
    // Randomly select two points to define a line
    TRandom3 rnd;
    rnd.SetSeed(0);
    
    vector<int> bestInliers;
    int maxInliers = 0;
    for(int i = 0; i < _iterations; ++i){
        // Randomly select two different points to initialize the search (avoid using used pulses)
        int idx1 = rnd.Integer(pulses.size());
        int idx2 = rnd.Integer(pulses.size());
        if (idx1 == idx2 || usedPulses[idx1] || usedPulses[idx2]) continue;
        TVector3 point1 = PulseToTVector3(pulses[idx1]);
        TVector3 point2 = PulseToTVector3(pulses[idx2]);
        if (point1 == point2) continue; // Avoid degenerate case
        TVector3 dir = (point2 - point1).Unit();

        // Check if the points are close enough to be considered inliers
        vector<int> inliers;
        for(size_t j = 0; j < pulses.size(); ++j){
            if (usedPulses[j]) continue;
            TVector3 p = PulseToTVector3(pulses[j]);
            double dist = distancePointLine(p, point1, dir);
            if (dist < _distanceThreshold){
                inliers.push_back(j);
            }
        }

        // Check if the number of inliers is greater than the current maximum (to find the best track direction)
        if((int)inliers.size() > maxInliers){
            maxInliers = inliers.size();
            bestInliers.clear();
            bestInliers.insert(bestInliers.end(), inliers.begin(), inliers.end());
        }

    }

    return bestInliers;
}

int RANSAC::MultipleTrackSearch(vector<Pulse>& pulses)
{
    vector<bool> used(pulses.size(), false);
    int clusterSubID = 0;
    while(true){
        vector<int> inlierIndices = FindTrack(pulses, used);
        if ((int)inlierIndices.size() < _minInliers) break;

        ++clusterSubID;
        for (int idx : inlierIndices){
            used[idx] = true;
            pulses[idx].clusterID = clusterSubID;
        } 
    }
    for(size_t i = 0; i < pulses.size(); ++i){
        if(!used[i]) pulses[i].clusterID = -3;
    }

    return clusterSubID;
}


#endif //RANSAC_HH