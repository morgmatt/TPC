
// Functions for the analysis of track properties
// FindResiduals: finds residuals of hit points from the main linear fit of the track
// FindDistances: the same, but taking one by one a point out of the fit (--> method to estimate the spatial resolution)
// ResolutionHistograms: creates histograms of the residuals with the two methods described above
//                       residues are collected into histograms as function of the z coord --> see trends in resolution

#include "ConstantsTPC.hh"
#include "GlobalFunctions.hh"
#include "Log.hh"
#include "DataReader.hh"
using namespace std;

Logger ana_log(LogLevel::INFO);

vector<double> FindResiduals(vector<double>& x, vector<double>& y, const double& slope, const double& intercept)
{
    double xmin = *std::min_element(x.begin(), x.end());
    double xmax = *std::max_element(x.begin(), x.end());
    TF1* f = new TF1("f", "[0]*x+[1]", xmin, xmax);
    f->SetParameters(slope, intercept);

    vector<double> res;
    for(size_t i = 0; i < x.size(); ++i){
        res.push_back(y[i] - f->Eval(x[i]));
    }

    delete f;
    return res;

}

vector<double> FindDistances(vector<double>& x, vector<double>& y, vector<double>& ex, vector<double>& ey)
{
    vector<double> dist;

    for(size_t i = 0; i < x.size(); ++i){
        // Create new TGraphErrors without point i
        vector<double> x_sub, y_sub, ex_sub, ey_sub;
        for (size_t j = 0; j < x.size(); ++j) {
            if (j == i) continue;
            x_sub.push_back(x[j]);
            y_sub.push_back(y[j]);
            ex_sub.push_back(ex[j]);
            ey_sub.push_back(ey[j]);
        }
        TGraphErrors* gr_sub = new TGraphErrors(x_sub.size(), &x_sub[0], &y_sub[0], &ex_sub[0], &ey_sub[0]);

        //Fit the sub graph with linear function
        TF1* fit = new TF1("fit", "[0]*x + [1]", *min_element(x.begin(), x.end()), *max_element(x.begin(), x.end()));
        gr_sub->Fit(fit, "Q");

        //Compute distance of point x[i] from the new fit
        double res = y[i] - (double)fit->Eval(x[i]);
        dist.push_back(res);

        delete gr_sub;
        delete fit;
    }

    return dist;
}

int ResolutionHistograms(const string& filename)
{
    // Open the file and the ttree
    TFile* file = TFile::Open(filename.c_str(), "READ");
    if(!file || file->IsZombie()) {
        ana_log.error("Error when opening file: " + filename);
        return -1;
    }
    TTree* tree = nullptr;
    file->GetObject("tracks", tree);
    if(!tree) {
        ana_log.error("Tree \"tracks\" not found.");
        file->Close();
        return -2;
    }

    // Variables for ttree reading
    vector<double>* x = nullptr;
    vector<double>* y = nullptr;
    vector<double>* z = nullptr;
    vector<double>* ex = nullptr;
    vector<double>* ey = nullptr;
    vector<double>* ez = nullptr;
    double charge = 0;
    double slope = 0, intercept = 0, chi2 = 0;
    double err_sl = 0, err_int = 0;
    int eventID = 0;

    // Set branch addresses
    tree->SetBranchAddress("x", &x);
    tree->SetBranchAddress("y", &y);
    tree->SetBranchAddress("z", &z);
    tree->SetBranchAddress("ex", &ex);
    tree->SetBranchAddress("ey", &ey);
    tree->SetBranchAddress("ez", &ez);
    tree->SetBranchAddress("charge", &charge);
    tree->SetBranchAddress("eventID", &eventID);
    tree->SetBranchAddress("slope", &slope);
    tree->SetBranchAddress("err_sl", &err_sl);
    tree->SetBranchAddress("intercept", &intercept);
    tree->SetBranchAddress("err_int", &err_int);
    tree->SetBranchAddress("chi2", &chi2);

    // Histogram residuals x vs z coord
    TH2D* hres = new TH2D("h2_resx_vs_z", "Residuals x Z hit;Residuals_x [mm];Z_{hit} [cm];Counts", 200, -10, 10, 44, 0, 22);
    TH2D* hdist = new TH2D("h2_distx_vs_z", "1-out residuals x Z hit;1-out residuals_x [mm];Z_{hit} [cm];Counts", 200, -10, 10, 44, 0, 22);
    hres->SetDirectory(gROOT);
    hdist->SetDirectory(gROOT);
    // Histogram residuals x vs y coord
    TH2D* hres2 = new TH2D("h2_resx_vs_y", "Residuals x Y hit;Residuals_x [mm];Y_{hit} [cm];Counts", 200, -10, 10, 32, 0, 32);
    TH2D* hdist2 = new TH2D("h2_distx_vs_y", "1-out residuals x Y hit;1-out residuals_x [mm];Y_{hit} [cm];Counts", 200, -10, 10, 32, 0, 32);
    hres2->SetDirectory(gROOT);
    hdist2->SetDirectory(gROOT);

    // Loop on all entries/tracks
    Long64_t nEntries = tree->GetEntries();
    cout << "Number of tree entries: " << nEntries << endl;

    for(Long64_t i = 0; i < nEntries; ++i) {
        if(i % 500 == 0){ 
            ana_log.warning("Analyzing Entry " + to_string(i));
        }

        tree->GetEntry(i);

        // Skip tracks with very bad fits
        if((chi2 / (x->size() - 2)) > 3) continue;
        
        //Skip tracks with azimuthal angle > 0.1 rad (5.7° degrees)
        if(abs(atan(slope)) > 0.524) continue;
        //if(abs(atan(slope)) > 0.0175) continue;

        //Find residuals (attention: now set for VERTICAL TRACKS)
        vector<double> residuals = FindResiduals(*y, *x, slope, intercept);
        vector<double> distances = FindDistances(*y, *x, *ey, *ex);

        for(size_t hit = 0; hit < x->size(); ++hit){
            hres->Fill(10*residuals[hit]/cos(atan(slope)), z->at(hit));
            hdist->Fill(10*distances[hit]/cos(atan(slope)), z->at(hit));
            hres2->Fill(10*residuals[hit]/cos(atan(slope)), y->at(hit));
            hdist2->Fill(10*distances[hit]/cos(atan(slope)), y->at(hit));
        }

        // ...
    }
    file->Close();

    TFile* outfile = new TFile("resolution.root", "RECREATE");
    hres->Write("",TObject::kOverwrite);
    hdist->Write("",TObject::kOverwrite);
    hres2->Write("",TObject::kOverwrite);
    hdist2->Write("",TObject::kOverwrite);

    outfile->Close();
    
    return 0;
}