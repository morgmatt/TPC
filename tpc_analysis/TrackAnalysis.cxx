// Functions for the analysis of track properties
// FindResiduals: finds residuals of hit points from the main linear fit of the track
// FindDistances: the same, but taking one by one a point out of the fit (--> method to estimate the spatial resolution)
// ResolutionHistograms: creates histograms of the residuals with the two methods described above
//                       residues are collected into histograms as function of the z coord --> see trends in resolution

#include "HEADERS/service_headers.hh"
#include "HEADERS/plotting_headers.hh"
using namespace std;

double Variance(const std::vector<double>& data) {
    if (data.size() < 2) return 0.0;

    double mean = accumulate(data.begin(), data.end(), 0.0) / data.size();

    double squares_sum = 0.0;
    for (double x : data) {
        squares_sum += pow(x - mean, 2);
    }

    return squares_sum / (data.size() - 1);
}

vector<double> FindResiduals(vector<double>& x, vector<double>& y, const double& slope, const double& intercept) {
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

vector<double> FindDistances(vector<double>& x, vector<double>& y, vector<double>& ex, vector<double>& ey) {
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

int ResolutionHistograms(const string& filename) {

    // Open the file and the ttree
    TFile* file = TFile::Open(filename.c_str(), "READ");
    if(!file || file->IsZombie()) {
        return -1;
    }
    TTree* tree = nullptr;
    file->GetObject("tracks", tree);
    if(!tree) {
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
    TH2D* hres = new TH2D("h2_resx_vs_z", "Residuals vs X hit;Residuals_z [mm];X_{hit} [cm];Counts", 200, -10, 10, 40, 0, 22.1792);
    TH2D* hdist = new TH2D("h2_distx_vs_z", "1-out residuals vs X hit;1-out residuals_z [mm];X_{hit} [cm];Counts", 200, -10, 10, 40, 0, 22.1792);
    hres->SetDirectory(gROOT);
    hdist->SetDirectory(gROOT);
    // Histogram residuals x vs y coord
    TH2D* hres2 = new TH2D("h2_resx_vs_y", "Residuals vs Y hit;Residuals_z [mm];Y_{hit} [cm];Counts", 200, -10, 10, NPAD_Y, 0, NPAD_Y*PAD_HEIGHT);
    TH2D* hdist2 = new TH2D("h2_distx_vs_y", "1-out residuals vs Y hit;1-out residuals_z [mm];Y_{hit} [cm];Counts", 200, -10, 10, NPAD_Y, 0, NPAD_Y*PAD_HEIGHT);
    hres2->SetDirectory(gROOT);
    hdist2->SetDirectory(gROOT);

    // Histograms for direct sigma track vs mean z visualisation
    TH2D* hsigmatrack2 = new TH2D("h2_sigma_z", "#sigma_{track} vs drift distance x_{mean};Drift distance x_{mean} [cm];#sigma_{track} [mm];Counts", 40, 0, 22.1792, 100, 0, 10);
    
    hsigmatrack2->SetDirectory(gROOT);

    // Loop on all entries/tracks
    Long64_t nEntries = tree->GetEntries();
    LOG_WARNING("Number of tree entries: " + to_string(nEntries));

    for(Long64_t i = 0; i < nEntries; ++i) {
        if(i % 500 == 0){ 
            LOG_WARNING("Analyzing Entry " + to_string(i));
        }

        tree->GetEntry(i);

        // Skip tracks with very bad fits or with few points
        if((chi2 / (x->size() - 2)) > 3) continue;
        if(x->size() < 30) continue;
        
        //Skip tracks with azimuthal angle > 0.1 rad (5.7° degrees)
        if(abs(atan(slope)) > 0.09 && abs(atan(slope)) < 0.0002) continue;
        //if(abs(atan(slope)) > 0.524) continue;
        //if(abs(atan(slope)) > 0.0175) continue;

        //Find residuals (attention: now set for VERTICAL TRACKS)
        vector<double> residuals = FindResiduals(*y, *x, slope, intercept);
        vector<double> distances = FindDistances(*y, *x, *ey, *ex);
        //correction for track azimuthal angle + conversion to millimiters
        double mean_z = 0;
        for(size_t hit = 0; hit < x->size(); ++hit){
            residuals[hit] = residuals[hit] * 10.0 / cos(atan(slope));
            distances[hit] = distances[hit] * 10.0 / cos(atan(slope));
            mean_z += z->at(hit);
        }
        mean_z /= z->size();
        double stdev_res = sqrt(Variance(residuals));
        double stdev_dist = sqrt(Variance(distances));
        double sigma_track = sqrt(stdev_res * stdev_dist);

        

        if(sigma_track > 0.4) hsigmatrack2->Fill(mean_z, sigma_track);

        for(size_t hit = 0; hit < x->size(); ++hit){
            hres->Fill(residuals[hit], z->at(hit));
            hdist->Fill(distances[hit], z->at(hit));
            hres2->Fill(residuals[hit], y->at(hit));
            hdist2->Fill(distances[hit], y->at(hit));
        }


    }

    TProfile* hres2Mean = hres2->ProfileY("h_resx_mean_vs_y");
    hres2Mean->SetTitle("Mean residual vs Y;Y_{hit} [cm];<Residuals_z> [mm]");
    hres2Mean->SetDirectory(gROOT);

    TProfile* profileX = hsigmatrack2->ProfileX();
    profileX->Rebin(2);
    int nBins = profileX->GetNbinsX();
    double xMin = profileX->GetXaxis()->GetXmin();
    double xMax = profileX->GetXaxis()->GetXmax();

    TH1D* hsigmatrack = new TH1D("h_resolution", "#sigma^{2} vs x_{mean};Drift distance x_{mean} [cm];#sigma^{2}_{track} [mm^{2}]", nBins-2, 1.10896, 21.0702);
    hsigmatrack->SetDirectory(gROOT);
    for (int i = 2; i < nBins; ++i) {
        double value = profileX->GetBinContent(i);
        double error = profileX->GetBinError(i);
        hsigmatrack->SetBinContent(i-1, value);
        hsigmatrack->SetBinError(i-1, error); 
    }
    TF1* fitFunc = new TF1("fitFunc", "sqrt([0] + [1]*x)", 2.1, 21);
    fitFunc->SetParameters(0.5, 0.1);
    hsigmatrack->Fit(fitFunc, "R");



    // Plot
    PlotMaker plotter;
    plotter.SetCanvasSize(800, 600);
    plotter.SetLegendPosition(0.15, 0.55, 0.55, 0.9);
    plotter.SetLogScale(false, false);
    plotter.AddCustomLegendHeader("#bf{Resolution analysis}");
    plotter.AddCustomLegendHeader("#bf{Data:} cosmic muons");
    plotter.AddCustomLegendHeader("VHV = 5 kV");

    plotter.SetAxisLimits(2, 21, 1.9, 2.4);
    plotter.AddHistogram(hsigmatrack, "#sigma(|#phi|<5°)", kRed, 20, "E1P");
    plotter.AddFunction(fitFunc, "Fit:  #sqrt{#sigma_{0}^{2} + C^{2}z}", kBlue, 2);

    plotter.AddText(Form("#sigma_{0}^{2} (mm^{2})= %.4f#kern[0.4]{#pm} %.4f", fitFunc->GetParameter(0), fitFunc->GetParError(0)), 0.53, 0.3, 0.03);
    plotter.AddText(Form("C^{2} (mm^{2}/cm) = %.4f#kern[0.4]{#pm} %.4f", fitFunc->GetParameter(1), fitFunc->GetParError(1)), 0.53, 0.25, 0.03);
    plotter.AddText(Form("#chi^{2}/ndf = %.2f / %.0d", fitFunc->GetChisquare(), fitFunc->GetNDF()), 0.53, 0.2, 0.03);

    plotter.CreatePlot("z_{drift} (cm)", "#sigma (mm)");
    plotter.Draw();
    plotter.SavePlot("PLOTS/resolution/variance_muons.pdf");
    plotter.Clear();

    TFile* outfile = new TFile("new-resolution-5deg.root", "RECREATE");
    hres->Write("",TObject::kOverwrite);
    hdist->Write("",TObject::kOverwrite);
    hres2->Write("",TObject::kOverwrite);
    hdist2->Write("",TObject::kOverwrite);
    hres2Mean->Write("",TObject::kOverwrite);
    hsigmatrack2->Write("",TObject::kOverwrite);
    hsigmatrack->Write("",TObject::kOverwrite);

    outfile->Close();
    
    return 0;
}