// #include required here
#ifndef T2KConstants_h
#define T2KConstants_h

#include <cmath>
#include "math.h"
#include <string>

using namespace std;

// To access constant PI
#define _USE_MATH_DEFINES

// Numbers of #
namespace n
{
    static const int pads = 1152; //from i = 0 to 36 and j = 0 to 32
    static const int cards = 4;
    static const int chips = 4;
    static const int bins = 82; // +1 because connectors and arc starts at 1 not 0 so dim [81] to go until index 80 and useless 0
    static const int samples = 510;
    static const int tmin = 200;
    static const int tmax = 450;
}

// Geometry
namespace geom
{
    static const int nPadx = 36;
    static const int nPady = 32;
    static const float dx = 0.011; //[m]
    static const float dy = 0.010; //[m]
    static const int padOnchipx = geom::nPadx/n::cards ;
    static const int padOnchipy = geom::nPady/n::chips ;

    // To represent geometry on canvas
    static const int wx = 420; // width of canvas in pix
    static const int wy = 340; // height of canvas in pix
    static const int times = 1;
    static const float convx = 1.;//0.85*float(wx)/(nPadx*dx); // conversion factor
    static const float convy = convx; // conversion factor
}



// Files location
namespace loc
{
//  static const string t2k = "/home/collazuo/wa/TCR2019_CERN/T2KMonitoring/";
    static const string t2k = "../";
    static const string mapping = t2k + "src/Mapping/";
    static const string daq = t2k + "src/DAQ/";
    static const string outputs = t2k + "outputs/";
    static const string aqs = t2k + "data/";
}

#endif
