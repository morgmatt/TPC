// OLD CODE!!!!!
#ifndef TRACK_FINDER
#define TRACK_FINDER

#include "ConstantsTPC.hh"
#include "GlobalFunctions.hh"
#include "DataReader.hh"
using namespace std;
struct Track        //Collection of hits, includes results from linear fit on xy plane projection
{
    vector<Hit> hits;
    double intercept;
    double slope;
    double chi2;
    vector<double> residuals;
};
class TrackFinder
{
private:
    double _minPts;
    double _xWindow;
    double _yWindow;
    double _zWindow;
    double _yGapAllowed;

    TF1* _line_yx;
    TF1* _line_yz;
    vector<Hit> _track;
    vector<int> _hitID;

public:
    TrackFinder(double minPts, double xWindow, double yWindow, double zWindow, double yGapAllowed);
    ~TrackFinder();

    pair<int, int> TrackInitialization(vector<Hit>& hits);
    vector<Hit> NextHitSearch(vector<Hit>& hits, Hit& seed, int direction);
    double NextHitFitter(vector<Hit>& possibleHits);
    vector<Track> SimpleLinearTrack(vector<Hit>& hits);
    
};

TrackFinder::TrackFinder(double minPts, double xWindow, double yWindow, double zWindow, double yGapAllowed)
    : _minPts(minPts), _xWindow(xWindow), _yWindow(yWindow), _zWindow(zWindow), _yGapAllowed(yGapAllowed)
{
    _line_yx = new TF1("line1", "pol1", 0, (NPAD_Y + 1) * PAD_HEIGHT); // for xy plane fitting
    _line_yz = new TF1("line2", "pol1", 0, (NPAD_Y + 1) * PAD_HEIGHT); // for yz plane fitting
    _line_yx->SetParNames("slope_yx", "offset_yx");
    _line_yz->SetParNames("slope_yz", "offset_yz");
}


TrackFinder::~TrackFinder()
{
    delete _line_yx;
    delete _line_yz;
}


// to do: select the two starting hits, one at the top, the other at the bottom
pair<int, int> TrackFinder::TrackInitialization(vector<Hit>& hits)
{
    //Search only among unassigned / unused hits
    vector<int> unassigned_indices;
    for (size_t i = 0; i < hits.size(); ++i) {
        if (hits[i].clusterID == -1) { // Assuming -1 means unassigned
            unassigned_indices.push_back(i);
        }
    }

    if (unassigned_indices.size() < 2) {
        return {-1, -1}; // non abbastanza hit per inizializzare
    }

    // Ordina per y crescente
    sort(unassigned_indices.begin(), unassigned_indices.end(),
        [&](int i, int j) {
            return hits[i].y < hits[j].y;
        });

    const int N = 40; // Choose among distant hits: first and last N hits
    double max_dy = 0.0;
    int best_i1 = -1, best_i2 = -1;

    for (int a = 0; a < std::min(N, (int)unassigned_indices.size()); ++a) {
        for (int b = std::max((int)unassigned_indices.size() - N, 0); b < unassigned_indices.size(); ++b) {
            int i1 = unassigned_indices[a];
            int i2 = unassigned_indices[b];
            if (i1 == i2) continue;

            double dy = std::abs(hits[i2].y - hits[i1].y);
            if (dy > max_dy) {
                max_dy = dy;
                best_i1 = i1;
                best_i2 = i2;
            }
        }
    }

    // Optionally, check if the distance is large enough
    if (max_dy < 3.0 * PAD_HEIGHT) {
        return {-1, -1};
    }

    return {best_i1, best_i2};
}


//search for the next hit in the row above or below the seed hit
//direction = 1 for up, -1 for down
vector<Hit> TrackFinder::NextHitSearch(vector<Hit>& hits, Hit& seed, int direction)
{
    vector<Hit> hits_found;
    double y_start = seed.y;
    int missedRows = 0;

    while(true){
        
        double y_next = y_start + direction * PAD_HEIGHT;
        if(y_next < 0 || y_next >= NPAD_Y * PAD_HEIGHT) break;

        double x_next = _line_yx->Eval(y_next);
        double z_next = _line_yz->Eval(y_next);
        for(auto& hit : hits){
            if(abs(hit.y - y_next) <= _yWindow && 
               abs(hit.x - x_next) <= _xWindow && 
               abs(hit.z - z_next) <= _zWindow){
                hits_found.push_back(hit);
            }
        }
        if(hits_found.size() != 0) break;
        
        missedRows++;
        if(missedRows > _yGapAllowed) break;
        y_start = y_next;
    }
    return hits_found;
}

//selects the best hit among a set of possible ones by fitting a line through all selected points
//and the new one
double TrackFinder::NextHitFitter(vector<Hit>& possibleHits)
{
    if(possibleHits.size() == 0) return -1;
    if(possibleHits.size() == 1){
        _track.push_back(possibleHits[0]);
        return 0;
    }

    //Fit the hits in the track to a line
    //Between the hits in the possible candidate vector, we find the one which provides the best chi2

    double slope_yx  = _line_yx->GetParameter(0);
    double offset_yx = _line_yx->GetParameter(1);
    double slope_yz  = _line_yz->GetParameter(0);
    double offset_yz = _line_yz->GetParameter(1);

    TGraph* yx_gr = new TGraph();
    TGraph* yz_gr = new TGraph();
    for(size_t i = 0; i < _track.size(); ++i){
        yx_gr->SetPoint(i, _track[i].y, _track[i].x);
        yz_gr->SetPoint(i, _track[i].y, _track[i].z);
    }
    double best_chi2 = 1.e10;
    Hit bestHit;
    double best_params_yx[2];
    double best_params_yz[2];

    for(auto& hit : possibleHits){

        yx_gr->SetPoint(_track.size(), hit.y, hit.x);
        yz_gr->SetPoint(_track.size(), hit.y, hit.z);
        _line_yx->SetParameters(slope_yx, offset_yx);
        _line_yz->SetParameters(slope_yz, offset_yz);
        TFitResultPtr res_yx = yx_gr->Fit(_line_yx, "QS");
        TFitResultPtr res_yz = yz_gr->Fit(_line_yz, "QS");

        if(res_yx && res_yz && res_yx->IsValid() && res_yz->IsValid() && res_yx->Ndf() > 0 && res_yz->Ndf() > 0){
            double chi2 = res_yx->Chi2() / res_yx->Ndf() + res_yz->Chi2() / res_yz->Ndf(); //not statistically correct, but ok for now
            if(chi2 < best_chi2){
                best_chi2 = chi2;
                bestHit = hit;
                best_params_yx[0] = _line_yx->GetParameter(0);
                best_params_yx[1] = _line_yx->GetParameter(1);
                best_params_yz[0] = _line_yz->GetParameter(0);
                best_params_yz[1] = _line_yz->GetParameter(1);
            }
        }
    }
    if(best_chi2 >= 1.e10) return -1;

    _track.push_back(bestHit);
    _line_yx->SetParameters(best_params_yx[0], best_params_yx[1]);
    _line_yz->SetParameters(best_params_yz[0], best_params_yz[1]);
    delete yx_gr;
    delete yz_gr;

    return best_chi2;
}

//Find a collection of hits that resembles a good track
//by using simple linear fits
vector<Track> TrackFinder::SimpleLinearTrack(vector<Hit>& hits)
{
    //Initialize the track by choosing two random hits with different y coordinates (preferably starting from y=min and y=max)
    //Find straight line that connects these two hits
    //Search for hits that are close to the line in the row right under the first hit
    //If any are found, add them to the track and repeat the process
    //If no hits are found, check the next row using the previous line and repeat, if there aren't any, delete the track and start over

    if(hits.size() < _minPts) return vector<Track>();

    vector<Track> tracks;
    int trackID = 0;

    while(true){

        _track.clear();
        _hitID.clear();
        
        //Track initialization
        pair<int, int> seed_index = TrackInitialization(hits);
        if(seed_index.first == -1 || seed_index.second == -1) break; //Init problem: no more tracks to be found
        hits[seed_index.second].clusterID = -2; //flag the hit as used in initiation

        double slope_yx = (hits[seed_index.second].y - hits[seed_index.first].y) / (hits[seed_index.second].x - hits[seed_index.first].x);
        double slope_zy = (hits[seed_index.second].y - hits[seed_index.first].y) / (hits[seed_index.second].z - hits[seed_index.first].z);
        double offset_yx = hits[seed_index.first].x - slope_yx * hits[seed_index.first].y;
        double offset_zy = hits[seed_index.first].z - slope_zy * hits[seed_index.first].y;

        _line_yx->SetParameters(slope_yx, offset_yx);
        _line_yz->SetParameters(slope_zy, offset_zy);
        //Add the first two hits to the track
        _track.push_back(hits[seed_index.second]);
        _track.push_back(hits[seed_index.first]);
        
        //Search for the next hits
        double chi2 = 0;
        double prev_chi2 = 0;
        
        while(true){
            vector<Hit> possibleHits = NextHitSearch(hits, _track.back(), 1);
            prev_chi2 = chi2;
            chi2 = NextHitFitter(possibleHits);
            if(chi2 < 0) break; //no hits found, exit the loop
        }

        //Save the resulting track if it contains enough hits
        if(_track.size() >= _minPts){
            trackID++;
            Track track;
            track.hits = _track;
            track.intercept = _line_yx->GetParameter(0);
            track.slope = _line_yx->GetParameter(1);
            track.chi2 = prev_chi2;
            for(auto& id : _hitID){
                _track[id].clusterID = trackID;
                hits[id].clusterID = trackID;
            }
            tracks.push_back(track);

        } 

    }

    //Print the results
    cout << "TrackFinder: " << endl;
    cout << "Found " << tracks.size() << " tracks in this event" << endl;
    if(tracks.size() != 0){
        trackID = 0;
        for(auto& track : tracks){
            cout << "Track ID" << trackID << " with " << track.hits.size() << " hits" << endl;
            cout << "Intercept: " << track.intercept <<  "\t Slope: " << track.slope << "\t Chi2: " << track.chi2 << endl;
            ++trackID;
        }
    }
    return tracks;
}



#endif //TRACK_FINDER