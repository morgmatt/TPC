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
        if(pulses[i].integral > maxCharge){
            maxCharge = pulses[i].integral;
            maxIndex = i;
        }
    }
    return maxIndex;
}



struct Hit
{
    double x;
    double y;
    double z;
    double time;
    double charge;
    //vector<Pulse> pulses;
};

class HitFinder
{
private:
    double _vDrift;
    double _xGap;
    double _timeGap;


public:
    HitFinder(double vDrift, double xGap, double timeGap) : _vDrift(vDrift), _xGap(xGap), _timeGap(timeGap) {};
    HitFinder() : _vDrift(5), _xGap(1), _timeGap(10) {};
    ~HitFinder();

    vector<Hit> FindHits(vector<Pulse>& pulses);
    void FindAdiacentPulses(vector<Pulse>& pulses, int startingX, int startingT, int direction);
    
}

void FindAdiacentPulses(vector<Pulse>& pulses, int startingX, int startingT, int direction)
{
    //Find the adiacent pulses in the given direction
    //direction = 1 for left, -1 for right
    int missingPad = 0;
    while (true) {
        int nextX = startingX + direction;
        bool found = false;

        for (const auto& p : pulses) {
            if (p.xpad == nextX && abs(p.time - startingT) <= _timeGap) {
                p.flag = 0;
                startingX = nextX;
                found = true;
                break;
            }
        }

        if (!found) {
            ++missingPad;
            if (missingPad > _xGap) break;
            startingX = nextX; 
        } else {
            missingPad = 0;
        }
    }
}



vector<Hit> HitFinder::FindHits(vector<Pulse>& pulses)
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
            pulses_y[maxIndex].flag = 0; //flag the pulse as used
            int startingX = pulses_y[maxIndex].xpad;
            double startingT = pulses_y[maxIndex].time;

            //Find the pulses that are adiacent in x and z (time)
            //Left propagation
            FindAdiacentPulses(pulses_y, startingX, startingT, -1);
            //Right propagation            
            FindAdiacentPulses(pulses_y, startingX, startingT, 1);
            

            //Fill the hit with the selected pulses (flag == 0)
            for(size_t i = 0; i < pulses_y.size(); ++i){
                if(pulses_y[i].flag != 0) continue;
                hit.charge += pulses_y[i].integral;
                hit.x += pulses_y[i].xpad * pulses_y[i].integral;
                hit.time += pulses_y[i].time * pulses_y[i].integral;
            }
            hit.x /= hit.charge;
            hit.y = y;
            hit.time = pulses_y[maxIndex].time;
            hit.z = pulses_y[maxIndex].time * _vDrift / hit.charge;
            hits.push_back(hit);

            //Remove the pulses taht have been used to populate the hit
            for(size_t i = 0; i < pulses_y.size(); ++i){
                if(pulses_y[i].flag == 0) pulses_y.erase(pulses_y.begin() + i);
            }
        }
    }



    return hits;
}
















#endif //HIT_FINDER