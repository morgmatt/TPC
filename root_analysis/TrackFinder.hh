#ifndef TRACK_FINDER
#define TRACK_FINDER

#include "GlobalFunctions.hh"
#include "DataReader.hh"
using namespace std;

class TrackFinder
{
private:
    double _xWindow;
    double _yWindow;
    double _zWindow;
    double _yGapAllowed;
    TF1* _line_yx;
    TF1* _line_yz;
    vector<Hit> _track;

public:
    TrackFinder() {};
    ~TrackFinder() {};

    pair<int, int> TrackInitialization(vector<Hit>& hits);
    vector<Hit> NextHitSearch(vector<Hit>& hits, Hit& seed, int direction);
    double NextHitFitter(vector<Hit>& possibleHits);
    Track SimpleLinearTrack(vector<Hit>& hits);
    
}

// to do: select the two starting hits, one at the top, the other at the bottom
pair<int, int> TrackFinder::TrackInitialization(vector<Hit>& hits)
{
    pair<int, int> seed_index;

    return seed_index;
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
                found = true;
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
    //Fit the hits in the track to a line
    //Between the hits in the possible candidate vector, we find the one with provides the best chi2

    double params_yx[2] = _line_yx->GetParameters();
    double params_yz[2] = _line_yz->GetParameters();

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
        _line_yx->SetParameters(params_yx[0], params_yx[1]);
        _line_yz->SetParameters(params_yz[0], params_yz[1]);
        TFitResultPtr res_yx = yx_gr->Fit(_line_yx, "S");
        TFitResultPtr res_yz = yz_gr->Fit(_line_yz, "S");

        if(res_yx && res_yz && res_yx->IsValid() && res_yz->IsValid()){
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
Track TrackFinder::SimpleLinearTrack(vector<Hit>& hits)
{
    //Initialize the track by choosing two random hits with different y coordinates (preferably starting from y=min and y=max)
    //Find straight line that connects these two hits
    //Search for hits that are close to the line in the row right under the first hit
    //If any are found, add them to the track and repeat the process
    //If no hits are found, check the next row using the previous line and repeat, if there aren't any, delete the track and start over

    Track track;

    //to be put into initialization of trackfinder
    _line_yx = new TF1("line1", "pol1", 0, NPAD_Y); // for xy plane fitting
    _line_yz = new TF1("line2", "pol1", 0, NPAD_Y); // for yz plane fitting
    _line_yx->SetParNames("slope_yx", "offset_yx");
    _line_yz->SetParNames("slope_zy", "offset_zy");


    //All this should be put into a loop
    //Track initialization
    pair<int, int> seed_index = TrackInitialization(hits);
    if(seed_index.first == -1 || seed_index.second == -1) return track;
    double x0 = hits[seed_index.first].x;
    double y0 = hits[seed_index.first].y;
    double z0 = hits[seed_index.first].z;

    double slope_yx = (hits[seed_index.second].y - y0) / (hits[seed_index.second].x - x0);
    double slope_zy = (hits[seed_index.second].y - y0) / (hits[seed_index.second].z - z0);
    double offset_yx = x0 - slope_yx * y0;
    double offset_zy = z0 - slope_zy * y0;

    _line_yx->SetParameters(slope_yx, offset_yx);
    _line_yz->SetParameters(slope_zy, offset_zy);

    //Add the first two hits to the track
    _track.push_back(hits[seed_index.first]);
    _track.push_back(hits[seed_index.second]);
    //Search for the next hits
    vector<Hit> possibleHits = NextHitSearch(hits, _track.back(), 1);
    double chi2 = NextHitFitter(possibleHits);

    return track;
}



#endif //TRACK_FINDER