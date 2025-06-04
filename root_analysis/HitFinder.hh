#ifndef HIT_FINDER
#define HIT_FINDER
#include "ConstantsTPC.hh"
#include "GlobalFunctions.hh"
#include "DataReader.hh"
#include "Log.hh"

using namespace std;

struct Hit          //Collection of pulses along same axis, orthogonal to track direction
{
    pair<double,double> x;      //position in cm
    pair<double,double> y;
    pair<double,double> z;
    pair<double,double> time;   //time in ns
    double charge;              //charge in a.u.
    //int clusterID;
};

class HitFinder
{
private:
    int _xGapAllowed;
    int _yGapAllowed;
    double _timeWindow;
    Logger _logger;

public:
    HitFinder(int xGap, int yGap, double timeGap) : _xGapAllowed(xGap), _yGapAllowed(yGap), _timeWindow(timeGap) {
        Logger l(LogLevel::WARNING);
        _logger = l;
    };
    HitFinder() : _xGapAllowed(1), _yGapAllowed(1), _timeWindow(10) {
        Logger l(LogLevel::DEBUG);
        _logger = l;
    };
    ~HitFinder() {};


    int maxChargeElement(vector<Pulse>& pulses) //In a set of pulses, finds the one with maximum charge (amplitude)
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
    };
    void FindAdiacentPulses(vector<Pulse>& pulses, int startingX, int startingT, int direction, int coord);
    vector<Hit> FindHitsAlongX(vector<Pulse>& pulses); // FOR VERTICAL TRACKS
    vector<Hit> FindHitsAlongY(vector<Pulse>& pulses); // FOR HORIZONTAL TRACKS
    
    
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


//This should be used for VERTICAL TRACKS (a.k.a. cosmic muons)
vector<Hit> HitFinder::FindHitsAlongX(vector<Pulse>& pulses)
{
    vector<Hit> hits;
    vector<Pulse> pulses_y;

    //We basically want to group the pulses by their pad row number here
    //If two or more pulses share the same y coordinate, and are adiacent in both x and z (time) coords, we group them into one hit
    for(int y = 0; y < NPAD_Y; ++y){

        //Select the pulses with a certain y coord
        pulses_y.clear();
        for(auto& pulse : pulses){
            if(pulse.ypad == y){
                pulses_y.push_back(pulse);
            }
        }
        if(pulses_y.size() == 0){
            _logger.info("No hit with y pad coordinate " + to_string(y) + " found");
            continue;
        } 

        //Reset some values in the ypulse for the classification into hits
        Hit hit;
        for(auto& ypulse : pulses_y){
            ypulse.clusterID = 0;
            ypulse.flag = 0;
            hit.charge += ypulse.amplitude;     //Total charge of the hit includes all charges in y_pulses
        }
        
        //Sort the pulses into groups and select the one with most pulses to define hit coordinates
        int usedPulses = 0;
        int cluster = 0;
        while(usedPulses < pulses_y.size()){

            cluster++;

            //Find the pulse with the maximum charge
            int maxIndex = maxChargeElement(pulses_y);
            pulses_y[maxIndex].flag = 100;          //flag the pulse as included in this cluster
            int startingX = pulses_y[maxIndex].xpad;
            double startingT = pulses_y[maxIndex].time;

            //Find the pulses that are adiacent in x and z (time)
            //Left propagation
            FindAdiacentPulses(pulses_y, startingX, startingT, -1, 0);
            //Right propagation            
            FindAdiacentPulses(pulses_y, startingX, startingT, 1, 0);
            
            //Insert the pulses in the subclust and flag them as used
            for(size_t i = 0; i < pulses_y.size(); ++i){
                if(pulses_y[i].flag == 100){
                    pulses_y[i].flag = -1; //flag the pulses as used
                    pulses_y[i].clusterID = cluster;
                    ++usedPulses;
                }
            }
            
        }

        //Now the pulses have been sorted into subgroups:
        // we take the group with the highest collected charge to compute the coordinates of the hit
        map<int, vector<int>> cl_to_indices;
        double max_charge = 0;
        int the_cluster = 0;
        for (size_t i = 0; i < pulses_y.size(); ++i) {
            int cl = pulses_y[i].clusterID;
            cl_to_indices[cl].push_back(i);       
        }

        for (const auto& [cl, indices] : cl_to_indices) {
            double group_charge = 0;
            for (int idx : indices) {
                group_charge += pulses_y[idx].amplitude;
            }
            if(group_charge > max_charge) the_cluster = cl;
        }

        //Evaluate hit coordinates with COG method (log of pulse amplitudes as weights)
        double weight_sum = 0, x_coord = 0, t_coord = 0, error_factor = 0;
        for(int idx : cl_to_indices[the_cluster]){
            weight_sum += TMath::Log(pulses_y[idx].amplitude);
            error_factor += TMath::Log(pulses_y[idx].amplitude) * TMath::Log(pulses_y[idx].amplitude);
            x_coord += XCoord(pulses_y[idx].xpad) * TMath::Log(pulses_y[idx].amplitude);
            t_coord += TimeFromSample(pulses_y[idx].time) * TMath::Log(pulses_y[idx].amplitude);
        }

        hit.x.first = x_coord / weight_sum;
        hit.x.second = ERR_XCOORD * sqrt(error_factor) / weight_sum;

        hit.y.first = YCoord(y);
        hit.y.second = ERR_YCOORD;

        hit.time.first = t_coord / weight_sum;
        hit.time.second = ERR_TIME * sqrt(error_factor) / weight_sum;

        hit.z.first = ZCoord(hit.time.first);
        hit.z.second = hit.z.first * sqrt((hit.time.second / hit.time.first) * (hit.time.second / hit.time.first) + (ERR_VDRIFT / V_DRIFT) * (ERR_VDRIFT / V_DRIFT));
        
        _logger.debug(string("Found hit with following coordinates:\n") 
            + "X (cm) = \t" + to_string(hit.x.first) + "\t+-\t" + to_string(hit.x.second) + "\n"
            + "Y (cm) = \t" + to_string(hit.y.first) + "\t+-\t" + to_string(hit.y.second) + "\n"
            + "T (ns) = \t" + to_string(hit.time.first) + "\t+-\t" + to_string(hit.time.second) + "\n"
            + "total charge = \t" + to_string(hit.charge)
        );
        
        //insert the hit into the returned vector
        hits.push_back(hit);

    }

    return hits;
}


// This should be used for HORIZONTAL TRACKS (a.k.a. laser tracks)
vector<Hit> HitFinder::FindHitsAlongY(vector<Pulse>& pulses)
{
    vector<Hit> hits;
    vector<Pulse> pulses_x;

    //We basically want to group the pulses by their pad column number here
    //If two or more pulses share the same x coordinate, and are adiacent in both y and z (time) coords, we group them into one hit
    for(int x = 0; x < NPAD_X; ++x){

        //Select the pulses with a certain x coord
        pulses_x.clear();
        for(auto& pulse : pulses){
            if(pulse.xpad == x){
                pulses_x.push_back(pulse);
            }
        }
        if(pulses_x.size() == 0){
            _logger.info("No hit with x pad coordinate " + to_string(x) + " found");
            continue;
        } 

        //Reset some values in the xpulse for the classification into hits
        Hit hit;
        for(auto& xpulse : pulses_x){
            xpulse.clusterID = 0;
            xpulse.flag = 0;
            hit.charge += xpulse.amplitude;     //Total charge of the hit includes all charges in x_pulses
        }
        
        //Sort the pulses into groups and select the one with most pulses to define hit coordinates
        int usedPulses = 0;
        int cluster = 0;
        while(usedPulses < pulses_x.size()){

            cluster++;

            //Find the pulse with the maximum charge
            int maxIndex = maxChargeElement(pulses_x);
            pulses_x[maxIndex].flag = 100;          //flag the pulse as included in this cluster
            int startingY = pulses_x[maxIndex].ypad;
            double startingT = pulses_x[maxIndex].time;

            //Find the pulses that are adiacent in y and z (time)
            //Down propagation
            FindAdiacentPulses(pulses_x, startingY, startingT, -1, 1);
            //Up propagation            
            FindAdiacentPulses(pulses_x, startingY, startingT, 1, 1);
            
            //Insert the pulses in the subclust and flag them as used
            for(size_t i = 0; i < pulses_x.size(); ++i){
                if(pulses_x[i].flag == 100){
                    pulses_x[i].flag = -1; //flag the pulses as used
                    pulses_x[i].clusterID = cluster;
                    ++usedPulses;
                }
            }
            
        }

        //Now the pulses have been sorted into subgroups:
        // we take the group with the highest collected charge to compute the coordinates of the hit
        map<int, vector<int>> cl_to_indices;
        double max_charge = 0;
        int the_cluster = 0;
        for (size_t i = 0; i < pulses_x.size(); ++i) {
            int cl = pulses_x[i].clusterID;
            cl_to_indices[cl].push_back(i);       
        }

        for (const auto& [cl, indices] : cl_to_indices) {
            double group_charge = 0;
            for (int idx : indices) {
                group_charge += pulses_x[idx].amplitude;
            }
            if(group_charge > max_charge) the_cluster = cl;
        }

        //Evaluate hit coordinates with COG method (log of pulse amplitudes as weights)
        double weight_sum = 0, y_coord = 0, t_coord = 0, error_factor = 0;
        for(int idx : cl_to_indices[the_cluster]){
            weight_sum += TMath::Log(pulses_x[idx].amplitude);
            error_factor += TMath::Log(pulses_x[idx].amplitude) * TMath::Log(pulses_x[idx].amplitude);
            y_coord += YCoord(pulses_x[idx].ypad) * TMath::Log(pulses_x[idx].amplitude);
            t_coord += TimeFromSample(pulses_x[idx].time) * TMath::Log(pulses_x[idx].amplitude);
        }

        hit.y.first = y_coord / weight_sum;
        hit.y.second = ERR_YCOORD * sqrt(error_factor) / weight_sum;

        hit.x.first = XCoord(x);
        hit.x.second = ERR_XCOORD;

        hit.time.first = t_coord / weight_sum;
        hit.time.second = ERR_TIME * sqrt(error_factor) / weight_sum;

        hit.z.first = ZCoord(hit.time.first);
        hit.z.second = hit.z.first * sqrt((hit.time.second / hit.time.first) * (hit.time.second / hit.time.first) + (ERR_VDRIFT / V_DRIFT) * (ERR_VDRIFT / V_DRIFT));
        
        _logger.debug(string("Found hit with following coordinates:\n") 
            + "X (cm) = \t" + to_string(hit.x.first) + "\t+-\t" + to_string(hit.x.second) + "\n"
            + "Y (cm) = \t" + to_string(hit.y.first) + "\t+-\t" + to_string(hit.y.second) + "\n"
            + "T (ns) = \t" + to_string(hit.time.first) + "\t+-\t" + to_string(hit.time.second) + "\n"
            + "total charge = \t" + to_string(hit.charge)
        );

        //insert the hit into the returned vector
        hits.push_back(hit);

    }

    return hits;
}



#endif //HIT_FINDER