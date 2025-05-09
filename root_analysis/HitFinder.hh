#ifndef HIT_FINDER
#define HIT_FINDER
#include "GlobalFunctions.hh"
#include "DataReader.hh"

using namespace std;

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
    double _vDrift;
    int _xGapAllowed;
    int _yGapAllowed;
    double _timeWindow;


public:
    HitFinder(double vDrift, int xGap, int yGap, double timeGap) : _vDrift(vDrift), _xGapAllowed(xGap), _yGapAllowed(yGap), _timeWindow(timeGap) {};
    HitFinder() : _vDrift(5), _xGapAllowed(1), _yGapAllowed(1), _timeWindow(10) {};
    ~HitFinder();

    void FindAdiacentPulses(vector<Pulse>& pulses, int startingX, int startingT, int direction, int coord);
    vector<Hit> FindHitsAlongX(vector<Pulse>& pulses);
    vector<Hit> FindHitsAlongY(vector<Pulse>& pulses);
    
    
}

void HitFinder::FindAdiacentPulses(vector<Pulse>& pulses, int startingX, int startingT, int direction, int coord)
{
    //Find the adiacent pulses in the given direction
    //direction = 1 for left / down, -1 for right / up
    //coord = 0 for x, 1 for y
    int missingPad = 0;
    while (true) {
        int nextX = startingX + direction;
        bool found = false;

        for (const auto& p : pulses) {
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

    //We basically want to group the pulses by their pad row number here
    //If two or more pulses share the same y coordinate, and are adiacent in both x and z (time) coords, we group them into one hit
    for(int y = 0; y < NPAD_Y; ++y){

        vector<Pulse> pulses_y;
        for(auto& pulse : pulses){
            if(YFrompad(pulse.pad) == y){
                pulses_y.push_back(pulse);
            }
        }
        if(pulses_y.size() == 0) break;

        //Sort the pulses into groups
        while(pulses_y.size() > 0){
            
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
            

            //Fill the hit with the selected pulses (flag == 0)
            for(size_t i = 0; i < pulses_y.size(); ++i){
                if(pulses_y[i].flag != 100) continue;
                hit.charge += pulses_y[i].amplitude;
                hit.x += pulses_y[i].xpad * pulses_y[i].amplitude;
                hit.time += pulses_y[i].time * pulses_y[i].amplitude;
            }
            hit.x /= hit.charge;
            hit.y = y;
            hit.time = pulses_y[maxIndex].time;
            hit.z = pulses_y[maxIndex].time * _vDrift / hit.charge;
            hits.push_back(hit);

            //Remove the pulses taht have been used to populate the hit
            for(size_t i = 0; i < pulses_y.size(); ++i){
                if(pulses_y[i].flag == 100) pulses_y.erase(pulses_y.begin() + i);
            }
        }
    }



    return hits;
}

vector<Hit> HitFinder::FindHitsAlongY(vector<Pulse>& pulses)
{
    vector<Hit> hits;

    //We basically want to group the pulses by their pad row number here
    //If two or more pulses share the same x coordinate, and are adiacent in both y and z (time) coords, we group them into one hit
    for(int x = 0; x < NPAD_X; ++x){

        vector<Pulse> pulses_x;
        for(auto& pulse : pulses){
            if(XFrompad(pulse.pad) == x){
                pulses_x.push_back(pulse);
            }
        }
        if(pulses_x.size() == 0) break;

        //Sort the pulses into groups
        while(pulses_x.size() > 0){
            
            Hit hit;
            //Find the pulse with the maximum charge
            int maxIndex = maxChargeElement(pulses_x);
            pulses_x[maxIndex].flag = 100; //flag the pulse as used
            int startingY = pulses_x[maxIndex].ypad;
            double startingT = pulses_x[maxIndex].time;

            //Find the pulses that are adiacent in y and z (time)
            //Left propagation
            FindAdiacentPulses(pulses_x, startingY, startingT, -1, 1);
            //Right propagation            
            FindAdiacentPulses(pulses_x, startingY, startingT, 1, 1);
            

            //Fill the hit with the selected pulses (flag == 0)
            for(size_t i = 0; i < pulses_x.size(); ++i){
                if(pulses_x[i].flag != 100) continue;
                hit.charge += pulses_x[i].amplitude;
                hit.x += pulses_x[i].xpad * pulses_x[i].amplitude;
                hit.time += pulses_x[i].time * pulses_x[i].amplitude;
            }
            hit.x /= hit.charge;
            hit.y = x;
            hit.time = pulses_x[maxIndex].time;
            hit.z = pulses_x[maxIndex].time * _vDrift / hit.charge;
            hits.push_back(hit);

            //Remove the pulses taht have been used to populate the hit
            for(size_t i = 0; i < pulses_x.size(); ++i){
                if(pulses_x[i].flag == 100) pulses_x.erase(pulses_x.begin() + i);
            }
        }
    }
    return hits;
}














#endif //HIT_FINDER