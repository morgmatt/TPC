#ifndef HIT_FINDER
#define HIT_FINDER
#include "ConstantsTPC.hh"
#include "GlobalFunctions.hh"
#include "DataReader.hh"

using namespace std;

struct Hit
{
    double x;
    double y;
    double z;
    double time;
    double charge;
    int clusterID;
};

struct Track
{
    vector<Hit> hits;
    double intercept;
    double slope;
    double chi2;
};


int maxChargeElement(vector<Pulse>& pulses)
{
    double maxCharge = 0;
    int maxIndex = -1;
    for(size_t i = 0; i < pulses.size(); ++i){
        if(pulses[i].amplitude > maxCharge){
            maxCharge = pulses[i].amplitude;
            maxIndex = i;
        }
    }
    return maxIndex;
}


class HitFinder
{
private:
    int _xGapAllowed;
    int _yGapAllowed;
    double _timeWindow;


public:
    HitFinder(int xGap, int yGap, double timeGap) : _xGapAllowed(xGap), _yGapAllowed(yGap), _timeWindow(timeGap) {};
    HitFinder() : _xGapAllowed(1), _yGapAllowed(1), _timeWindow(10) {};
    ~HitFinder() {};

    void FindAdiacentPulses(vector<Pulse>& pulses, int startingX, int startingT, int direction, int coord);
    vector<Hit> FindHitsAlongX(vector<Pulse>& pulses);
    //vector<Hit> FindHitsAlongY(vector<Pulse>& pulses);
    
    
};

void HitFinder::FindAdiacentPulses(vector<Pulse>& pulses, int startingX, int startingT, int direction, int coord)
{
    //Find the adiacent pulses in the given direction
    //direction = 1 for left / down, -1 for right / up
    //coord = 0 for x, 1 for y
    int missingPad = 0;
    while (true) {
        int nextX = startingX + direction;
        bool found = false;

        for (auto& p : pulses) {
            if (p.flag == -1) continue; //skip the used pulses
            if (coord == 0) {
                if (p.xpad == nextX && abs(p.time - startingT) <= _timeWindow) {
                    p.flag = 100;
                    startingX = nextX;
                    found = true;
                    break;
                }
            } else {
                if (p.ypad == nextX && abs(p.time - startingT) <= _timeWindow) {
                    p.flag = 100;
                    startingX = nextX;
                    found = true;
                    break;
                }
            }
        }

        if (!found) {
            ++missingPad;
            if (coord == 0 && missingPad > _xGapAllowed) break;
            if (coord == 1 && missingPad > _yGapAllowed) break;
            startingX = nextX; 
        } else {
            missingPad = 0;
        }
    }
}



vector<Hit> HitFinder::FindHitsAlongX(vector<Pulse>& pulses)
{
    vector<Hit> hits;
    vector<Pulse> pulses_y;
    //We basically want to group the pulses by their pad row number here
    //If two or more pulses share the same y coordinate, and are adiacent in both x and z (time) coords, we group them into one hit
    for(int y = 0; y < NPAD_Y; ++y){

        pulses_y.clear();
        for(auto& pulse : pulses){
            if(pulse.ypad == y){
                pulses_y.push_back(pulse);
            }
        }
        
        int usedPulses = 0;
        //Sort the pulses into groups
        while(usedPulses < pulses_y.size()){

            if(pulses_y.size() == 0) break;

            Hit hit;
            //Find the pulse with the maximum charge
            int maxIndex = maxChargeElement(pulses_y);
            pulses_y[maxIndex].flag = 100; //flag the pulse as used
            int startingX = pulses_y[maxIndex].xpad;
            double startingT = pulses_y[maxIndex].time;

            //Find the pulses that are adiacent in x and z (time)
            //Left propagation
            FindAdiacentPulses(pulses_y, startingX, startingT, -1, 0);
            //Right propagation            
            FindAdiacentPulses(pulses_y, startingX, startingT, 1, 0);
            

            //Fill the hit with the selected pulses (flag == 100)
            int pulseCount = 0;
            for(size_t i = 0; i < pulses_y.size(); ++i){
                if(pulses_y[i].flag != 100) continue;
                pulseCount++;
                hit.charge += pulses_y[i].amplitude;
                hit.x += XCoord(pulses_y[i].xpad); // * pulses_y[i].amplitude;
                hit.time += TimeFromSample(pulses_y[i].time); // * pulses_y[i].amplitude;
            }
            hit.x /= pulseCount; //hit.charge;
            hit.y = YCoord(y);
            hit.time /= pulseCount;
            hit.z = ZCoord(hit.time);
            hit.clusterID = -1;
            hits.push_back(hit);

            //Remove the pulses that have been used to populate the hit
            for(size_t i = 0; i < pulses_y.size(); ++i){
                if(pulses_y[i].flag == 100) pulses_y[i].flag = -1; //flag the pulses as used
                ++usedPulses;
            }
            
            if(hits.size() > 100) break; //safety check
            
        }
    }



    return hits;
}
















#endif //HIT_FINDER