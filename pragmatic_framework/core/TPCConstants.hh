#ifndef TPC_CONSTANTS_HH
#define TPC_CONSTANTS_HH

namespace TPCConstants {
    
    // ===== TPC GEOMETRY =====
    constexpr int NPAD_X = 36;          // X pad number
    constexpr int NPAD_Y = 32;          // Y pad number
    constexpr int SAMPLES = 510;        // Max samples per waveform
    constexpr int PADS = NPAD_X * NPAD_Y;  // total pads
    
    constexpr double PAD_WIDTH = 1.0;   // Width pad [cm]
    constexpr double PAD_HEIGHT = 1.0;  // Height pad [cm]

    // ===== ELECTRONICS UTILS =====
    constexpr double SAMPLING_TIME = 40.0;     // sampling time [ns]
    constexpr double V_DRIFT = 6.931 / 1000.0; // drift velocity [cm/ns] @ 5kV
    constexpr double T_ANODEOFFSET = 4105.0;    // anode offset [ns]

    constexpr int MAX_ADC_VALUE = 4095;         // max ADC value
    constexpr double DEFAULT_NOISE_THRESHOLD = 5.0;  // noise default

    // ===== RESOLUTION UNCERTAINTIES =====
    constexpr double SQRT3 = 1.7320508075688772;
    constexpr double ERR_XCOORD = PAD_WIDTH / (2 * SQRT3);   // [cm]
    constexpr double ERR_YCOORD = PAD_HEIGHT / (2 * SQRT3);  // [cm] 
    constexpr double ERR_TIME = SAMPLING_TIME / (2 * SQRT3); // [ns]
    constexpr double ERR_VDRIFT = 0.041 / 1000.0;            // [cm/ns] @ 5kV
    
    // ===== PAD STATUS LEGACY =====
    constexpr int PAD_STATUS_DISABLED = 0;     // Pad non active
    constexpr int PAD_STATUS_SATURATED = 2;     // Pad saturated
    constexpr int PAD_STATUS_NORMAL = 1;       // Pad normal
    constexpr int PAD_STATUS_NOISY = 4;        // Pad noisy

    // ===== UTILITY FUNCTIONS =====
    inline std::pair<int,int> padIdToCoords(int padId) {
        int x = padId % NPAD_X;
        int y = padId / NPAD_X;
        return {x, y};
    }

    inline int coordsToPadId(int x, int y) {
        return y * NPAD_X + x;
    }

    inline bool isValidPadId(int padId) {
        return (padId >= 0 && padId < PADS);
    }
    
    inline bool isValidCoords(int x, int y) {
        return (x >= 0 && x < NPAD_X && y >= 0 && y < NPAD_Y);
    }
    
    inline std::pair<double,double> padCoordsToPosition(int x, int y) {
        double posX = (x + 0.5) * PAD_WIDTH;   // pad center
        double posY = (y + 0.5) * PAD_HEIGHT;
        return {posX, posY};
    }
    
    
    inline double sampleToTime(int sampleIndex) {
        return sampleIndex * SAMPLING_TIME;
    }
    
    inline int timeToSample(double time) {
        return static_cast<int>(time / SAMPLING_TIME + 0.5);
    }
}

#endif // TPC_CONSTANTS_HH
