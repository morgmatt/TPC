#ifndef CONSTANTS_TPC
#define CONSTANTS_TPC

#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

#define	   HEADER 	"\033[95m"
#define    OKBLUE 	"\033[94m"
#define    OKBLUE2 	"\033[1;34m"
#define    OKCYAN 	"\033[96m"
#define    OKGREEN 	"\033[92m"
#define    OKGREEN2 	"\033[1;32m"
#define    WARNING 	"\033[93m"
#define    FAIL 		"\033[91m"
#define    FAIL2 		"\033[1;31m"
#define    ENDC 		"\033[0m"
#define    BOLD 		"\033[1m"
#define    DARK 		"\033[1;30m"
#define    UNDERLINE "\033[4m"

using namespace std;

// ------------------------------------------------------------------------------------ //
//CONSTANTS OF THE CHAMBER
constexpr int NPAD_X = 36;
constexpr int NPAD_Y = 32;
constexpr int SAMPLES = 510;
constexpr int PADS = NPAD_X * NPAD_Y;

constexpr double PAD_WIDTH = 1.0; //cm
constexpr double PAD_HEIGHT = 1.0; //cm
constexpr double SAMPLING_TIME = 1.0; //ns
constexpr double V_DRIFT = 1.0; //cm/ns


//STRUCTURES FOR THE DATA ANALYSIS
struct Pulse
{
    int xpad;
    int ypad;
    double time;
    double amplitude;
    double integral;
    double baseline;
    int flag;
    int clusterID = -1;
    bool visited = false;
};

enum class EventType {
    NoiseOnly = 0,
    AlphaOnly = 1,
    TrackSimple = 2,
    TrackMultiple = 3,
    AlphaPlusTrack = 4,
    AlphaPlusMultipleTrack = 5
};

// ------------------------------------------------------------------------------------ //
//USEFUL FUNCTIONS FOR PAD NUMBERS AND ARRAY CONVERSION
int padNum(int i, int j)
{
    return(j * NPAD_X + i);
}

int XFrompad(int padnum)
{
    return(padnum % NPAD_X);
}

int YFrompad(int padnum)
{
    return(padnum / NPAD_X);
}

double XCoord(int Xpad)
{
    return(Xpad * PAD_WIDTH + PAD_WIDTH / 2);
}

double YCoord(int Ypad)
{
    return(Ypad * PAD_HEIGHT + PAD_HEIGHT / 2);
}

double ZCoord(double time)
{
    return(time * V_DRIFT);
}

double TimeFromSample(double sample)
{
    return(sample * SAMPLING_TIME);
}
string EvTypeToString(EventType type) {
    switch (type) {
        case EventType::NoiseOnly:                  return "NoiseOnly";
        case EventType::AlphaOnly:                  return "AlphaOnly";
        case EventType::TrackSimple:                return "TrackSingle";
        case EventType::TrackMultiple:              return "TrackMultiple";
        case EventType::AlphaPlusTrack:             return "AlphaPlusTrack";
        case EventType::AlphaPlusMultipleTrack:     return "AlphaPlusMultipleTrack";
        default:                                    return "Unknown";
    }
}

// ------------------------------------------------------------------------------------ //
//FUNCTIONS FOR ROOT FITTING
//Bigaussian plus linear background
Double_t BiGaus(Double_t* x, Double_t* par)
{
    Double_t xx = x[0];
    Double_t A = par[0];
    Double_t mu = par[1];
    Double_t sigma_rise = par[2];
    Double_t sigma_fall = par[3];
    Double_t sigma = xx < mu ? sigma_rise : sigma_fall;

    Double_t signal = A * exp(-(xx - mu)*(xx - mu)/(2 * sigma * sigma));;
    Double_t offset = par[4];
    Double_t slope = par[5];
    Double_t background = offset + slope * xx;
    return signal + background;
}


#endif // CONSTANTS_TPC