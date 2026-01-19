#include "HEADERS/service_headers.hh"
#include "HEADERS/physics_headers.hh"

using namespace std;

bool LinearTrackFitter(const vector<Hit>& hits, double& slope, double& err_sl, double& intercept, double& err_int, double& chi2, bool mode){

    //Fill a TGraphErrors with the hit points on xy plane
    vector<double> x, y, z;
    vector<double> ex, ey, ez;
    for (auto& hit : hits){
        x.push_back(hit.x.first);
        y.push_back(hit.y.first);
        
        ex.push_back(hit.x.second);
        ey.push_back(hit.y.second);
    }

    TGraphErrors* g;
    if(mode == 0){
        g = new TGraphErrors(x.size(), &y[0], &x[0], &ey[0], &ex[0]); //VERTICAL TRACK: FIT ON X COORD AS DEPENDENT VAR
    } else {
        g = new TGraphErrors(x.size(), &x[0], &y[0], &ex[0], &ey[0]); //HORIZONTAL TRACK: FIT ON Y COORD AS DEPENDENT VAR
    }
    
    //Define the fit function 
	TF1* f1 = new TF1("f1", "[0]*x+[1]", 0, 30000);
	f1->SetParName(0, "slope");
	f1->SetParName(1, "intercept");
	
    // Execute the fit
    TFitResultPtr r = g->Fit("f1", "SQ");

    // Fill the variables with the results
	const Double_t* params = r->GetParams();
    const Double_t* errors = r->GetErrors();
	chi2 = r->Chi2();
    slope = params[0];
    err_sl = errors[0];
    intercept = params[1];
    err_int = errors[1];

    return r->IsValid();
}

int FindAndSaveTracks(const string& filename, bool mode = 0){
    // mode = 0 if tracks are VERTICAL
    // mode = 1 if tracks are HORIZONTAL

    SET_LOG_LEVEL(LogLevel::INFO);

    //Initialize the reader and the hitfinder
    DataReader reader(filename, "analyzed");
    HitFinder hitfinder(1,1,6); //Params for hit search: x_gap (n pads), y_gap (n pads), time_window (n samples x2)

    //Initialize output file with new track tree
    string ana_folder = "RESULTS/tracks/";
    size_t dot_pos = filename.rfind('R');
    string base_filename;
    if (dot_pos != string::npos) {
      base_filename = filename.substr(dot_pos, 100);  //Find true file name
    }
    string root_output_name = ana_folder + base_filename; //Output file name

    TFile* outfile = new TFile(root_output_name.c_str(), "RECREATE");
    TTree* tree = new TTree("tracks", "tracks");
    if(!tree){
        LOG_ERROR("Problem in creation of TTree (press a key...)");
        cin.get();
        return -1;
    }

    //Initialize variables relative to tracks and tree branches
    vector<double> x, y, z;
    vector<double> ex, ey, ez;
    int theEvent = 0;
    double charge, slope, intercept, chi2;
    double err_sl, err_int;
    tree->Branch("x",  &x);
    tree->Branch("y",  &y);
    tree->Branch("z",  &z);
    tree->Branch("ex", &ex);
    tree->Branch("ey", &ey);
    tree->Branch("ez", &ez);
    tree->Branch("charge", &charge);
    tree->Branch("eventID", &theEvent);
    tree->Branch("slope", &slope);
    tree->Branch("err_sl", &err_sl);
    tree->Branch("intercept", &intercept);
    tree->Branch("err_int", &err_int);
    tree->Branch("chi2", &chi2);
    

    //Cycle over the events
    int NTracks = 0, GoodEvents = 0, GoodClusters = 0; // monitoring variables
    while (reader.nextEvent()) { 

        if(theEvent % 500 == 0){ 
            LOG_WARNING("Analyzing event " + to_string(theEvent));
            LOG_WARNING("Analyzed " + to_string(GoodEvents) + " good events");
            LOG_WARNING("Analyzed " + to_string(GoodClusters) + " potential track clusters");
            LOG_WARNING("Found " + to_string(NTracks) + " tracks");
        }
        //if(theEvent == 2000) break;

        //Skip events without single tracks
        if(reader.getEventType() != 2 && reader.getEventType() != 4){
            theEvent++;
            continue;   
        }
        GoodEvents++;

        // Convert to pulses and collect them into clusters
        vector<Pulse> pulses = reader.EventPulseConversion();
        map<int, vector<int>> cl_to_indices;
        for (size_t i = 0; i < pulses.size(); ++i) {
            int cl = pulses[i].clusterID;
            cl_to_indices[cl].push_back(i);       
        }

        // Loop over the clusters
        for (const auto& [cl, indices] : cl_to_indices) {

            //Skip non-track clusters
            if(cl < 10) continue;
            GoodClusters++;

            //Select the pulses from the interested cluster
            vector<Pulse> clust_pulses;
            for (int idx : indices) {
                clust_pulses.push_back(pulses[idx]);
            }
            
            //Find the hits
            vector<Hit> track_pts;
            if(mode == false){
                track_pts = hitfinder.FindHitsAlongX(clust_pulses);
            } else {
                track_pts = hitfinder.FindHitsAlongY(clust_pulses);
            }
            if(track_pts.size() < 5) continue;

            //Fit the track
            bool ok_fit = LinearTrackFitter(track_pts, slope, err_sl, intercept, err_int, chi2, mode);
            if(!ok_fit) continue;
            //Clear the tree variables and fill them with the new ones, then fill the tree
            x.clear(); y.clear(); z.clear();
            ex.clear(); ey.clear(); ez.clear();
            charge = 0;
            for (auto& hit : track_pts){
                x.push_back(hit.x.first);
                y.push_back(hit.y.first);
                z.push_back(hit.z.first);

                ex.push_back(hit.x.second);
                ey.push_back(hit.y.second);
                ez.push_back(hit.z.second);

                charge += hit.charge;    
            }
            
            tree->Fill();
            NTracks++;
        }
        
        pulses.clear();
        ++theEvent;
    }

    LOG_WARNING("End of file reached: analyzed " + to_string(GoodEvents) + " good events \n \t  from a total of " + to_string(theEvent) + " events");
    LOG_WARNING("Analyzed " + to_string(GoodClusters) + " potential track clusters in total");
    LOG_WARNING("Found " + to_string(NTracks) + " tracks in total");

    //Close the file
    
    tree->Write("",TObject::kOverwrite);
    outfile->Close();

    SET_LOG_LEVEL(LogLevel::INFO);
    return 0;
}


void FitAndShowTrack(const string& inputFile, bool mode = false) {

    SET_LOG_LEVEL(LogLevel::DEBUG);
    LOG_INFO("Starting FitAndShowTrack with input file: " + inputFile);

    //Initialize the Canvas for the visualization and some objects
    gStyle->SetOptStat(0);
    TCanvas* C = new TCanvas("C", "XY Plot with Tracks", 750, 600);
    TCanvas* C2 = new TCanvas("C2", "Residual Plot", 400, 600);
    
    vector<TGraphErrors*> graphs, residuals;
    vector<TGraph2D*> graphs2d;
    vector<TF1*> fits;
    vector<double> x, y, z, ex, ey, res;

    TH2D* hA = new TH2D("hA_XY", "Max_Amplitude_XY", NPAD_X, 0, NPAD_X*PAD_WIDTH, NPAD_Y, 0, NPAD_Y*PAD_HEIGHT);
    hA->SetTitle("Max Amplitude - YZ view");
    hA->SetDirectory(gROOT);
    TH2D* hR = new TH2D("hR", "Residuals", 10, -0.9, 0.9, NPAD_Y, 0, NPAD_Y*PAD_HEIGHT);
    hR->SetTitle("Residuals");
    hR->SetDirectory(gROOT);

    //Initialize the reader and the hitfinder
    DataReader reader(inputFile, "analyzed");
    HitFinder hitfinder(1,1,10); //Params for hit search: x_gap (n pads), y_gap (n pads), time_window (n samples x2)

    LOG_HEADER("Showing events in file [" + inputFile + "]");
    int theEv = 0;
    while(reader.nextEvent()) {

        //Skip events without single tracks
        if(reader.getEventType() != 2 && reader.getEventType() != 4){
            theEv++;
            continue;
        } 
        LOG_INFO("Showing Event " + to_string(theEv) );

        // Fill the th2 histo for the background
        auto& maxA = reader.getAmplitudeMax();
        for (int x = 0; x < NPAD_X; x++){
            for (int y = 0; y < NPAD_Y; y++){
                int k = padNum(x, y);
                hA->SetBinContent(x+1, y+1, maxA[k]);
            }
        }


        // Convert to pulses and collect them into clusters
        vector<Pulse> pulses = reader.EventPulseConversion();
        map<int, vector<int>> cl_to_indices;
        for (size_t i = 0; i < pulses.size(); ++i) {
            int cl = pulses[i].clusterID;
            cl_to_indices[cl].push_back(i);       
        }

        // Loop over the clusters
        for (const auto& [cl, indices] : cl_to_indices) {

            //Skip non-track clusters
            if(cl < 10) continue;

            LOG_INFO("Analyzing cluster [" + to_string(cl) + "] with [" + to_string(indices.size()) + "] pulses");
            //Select the pulses from the interested cluster
            vector<Pulse> clust_pulses;
            for (int idx : indices) {
                clust_pulses.push_back(pulses[idx]);
            }
            
            //Find the hits
            vector<Hit> track_pts;
            if(mode == false){
                track_pts = hitfinder.FindHitsAlongX(clust_pulses);
            } else {
                track_pts = hitfinder.FindHitsAlongY(clust_pulses);
            }
            if(track_pts.size() < 5){
                LOG_INFO("Found not enough hits, only [" + to_string(track_pts.size()) + "], discard the cluster");
                continue;
            }
            LOG_INFO("Found [" + to_string(track_pts.size()) + "] hits");

            //Fit the track
            double slope, err_sl, intercept, err_int, chi2;
            bool ok_fit = LinearTrackFitter(track_pts, slope, err_sl, intercept, err_int, chi2, mode);
            if(!ok_fit){
                LOG_INFO("Fit not okay for this cluster, discarded");
                continue;
            } 
            LOG_INFO("Fit is okay with chi2 / ndf  equal to [" + to_string(chi2) + " / " + to_string(track_pts.size() - 2) + "] --> Saved for plotting");

            //If everything is okay, generate the TGraph and the TF1 for some plotting
            x.clear(); y.clear(); 
            ex.clear(); ey.clear(); 
            res.clear();
            for (auto& hit : track_pts){
                x.push_back(hit.x.first);
                y.push_back(hit.y.first);
                z.push_back(hit.time.first / 1000. - 4.105);
                LOG_DEBUG("hit coordinates are  x = " + to_string(hit.x.first) + " [cm] \t y = " + to_string(hit.y.first) + " [cm] \t z = " + to_string(hit.z.first) + " [cm]");
                
                ex.push_back(hit.x.second);
                ey.push_back(hit.y.second);
            }
            TGraphErrors* gr = new TGraphErrors(x.size(), &x[0], &y[0], &ex[0], &ey[0]);
            
            
            gr->SetMarkerStyle(20);
            gr->SetMarkerColor(kRed);
            gr->SetLineColor(kRed);
            graphs.push_back(gr);

            double xmin = *std::min_element(x.begin(), x.end());
            double xmax = *std::max_element(x.begin(), x.end());
            TF1* f = new TF1(Form("f%d", cl), "[0]*x+[1]", xmin, xmax);
            f->SetLineColor(kBlack);
            f->SetLineStyle(2);
            f->SetLineWidth(2);
            if(!mode){
                f->SetParameters(1/slope, -(intercept/slope));
            } else{
                f->SetParameters(slope, intercept);
            }
            fits.push_back(f);  

            //Compute residuals
            for (size_t i = 0; i < x.size(); i++){
                double y_fit;
                if(!mode){
                    y_fit = f->GetX(y[i], 0, NPAD_X*PAD_WIDTH+5);
                    res.push_back(x[i] - y_fit);
                    
                } else {
                    y_fit = f->Eval(y[i]);
                    res.push_back(y[i] - y_fit);
                }
                LOG_DEBUG("Residual for point " + to_string(i) + " is " + to_string(res.back()));
            }
            TGraphErrors* gr_res = new TGraphErrors(x.size(), &res[0], &y[0], &ex[0], &ey[0]);
            gr_res->SetMarkerStyle(20);
            gr_res->SetMarkerColor(kRed);
            gr_res->SetLineColor(kRed);
            residuals.push_back(gr_res);
        }

        if(graphs.size() == 0 ) continue;
        LOG_WARNING("Found a total of [" + to_string(graphs.size()) + "] tracks in this event");

        // Draw the various objects in the XY canvas
        C->cd();
        C->SetLeftMargin(0.10);
        C->SetRightMargin(0.15);
        C->SetBottomMargin(0.11);
        C->SetTopMargin(0.08);
        hA->SetDirectory(gROOT);
        hA->SetTitle("Track Fitting - ZY view; Z [cm]; Y [cm]; A_{max} [ADC]");
        hA->SetTitleFont(43);
        hA->SetTitleSize(20);
        hA->GetYaxis()->SetLabelFont(43);
        hA->GetYaxis()->SetLabelSize(20);
        hA->GetYaxis()->SetTitleFont(43);
        hA->GetYaxis()->SetTitleSize(20);
        hA->GetYaxis()->SetLabelOffset(0.02);
        hA->GetYaxis()->SetTitleOffset(1.6);
        hA->GetXaxis()->SetLabelFont(43);
        hA->GetXaxis()->SetLabelSize(20);
        hA->GetXaxis()->SetTitleFont(43);
        hA->GetXaxis()->SetTitleSize(20);
        hA->GetXaxis()->SetLabelOffset(0.02);
        hA->GetXaxis()->SetTitleOffset(1.5);
        hA->GetZaxis()->SetLabelFont(43);
        hA->GetZaxis()->SetLabelSize(20);
        hA->GetZaxis()->SetTitleFont(43);
        hA->GetZaxis()->SetTitleSize(20);
        hA->GetZaxis()->SetTitleOffset(1.9);
        hA->Draw("COLZ");
        for (auto gr : graphs) {
            gr->Draw("PE SAME");  
        }
        for (auto f : fits) {
            f->Draw("L SAME");
        }
        C->Update();
        

        // Draw the various objects in the Residuals canvas
        C2->cd();
        C2->SetLeftMargin(0.15);
        C2->SetRightMargin(0.05);
        C2->SetBottomMargin(0.11);
        C2->SetTopMargin(0.08);
        hR->SetDirectory(gROOT);
        hR->SetTitle("Fit residuals;Residual [cm]; Y [cm]");
        hR->SetTitleFont(43);
        hR->SetTitleSize(20);
        hR->GetYaxis()->SetLabelFont(43);
        hR->GetYaxis()->SetLabelSize(20);
        hR->GetYaxis()->SetTitleFont(43);
        hR->GetYaxis()->SetTitleSize(20);
        hR->GetYaxis()->SetTitleOffset(1.6);
        hR->GetYaxis()->SetLabelOffset(0.02);
        hR->GetXaxis()->SetLabelFont(43);
        hR->GetXaxis()->SetTitleFont(43);
        hR->GetXaxis()->SetTitleSize(20);
        hR->GetXaxis()->SetTitleOffset(1.5);
        hR->GetXaxis()->SetLabelSize(20);
        hR->GetXaxis()->SetLabelOffset(0.02);
        hR->Draw("AXIS");
        for (auto gr_res : residuals) {
            gr_res->Draw("PE SAME");
        }
        TLine* line = new TLine(0, 0, 0, NPAD_Y);
        line->SetLineColor(kBlack);
        line->SetLineStyle(2);
        line->SetLineWidth(2);
        line->Draw("SAME");
        C2->Update();
  
        //Pass to the next event
        theEv+= 1;
        LOG_WARNING("Press ENTER to continue, or 'q' followed by ENTER to quit.");
        string input;
        getline(cin, input);

        //Delete all the old graphs
        pulses.clear();
        graphs.clear();
        residuals.clear();
        graphs2d.clear();
        fits.clear();
        x.clear(); y.clear(); z.clear();
        ex.clear(); ey.clear();

        // Save Canvases
        C->SaveAs(Form("PLOTS/visualizer/track_detail/TrackFit_Event%d.pdf", theEv-1));
        C2->SaveAs(Form("PLOTS/visualizer/track_detail/Residuals_Event%d.pdf", theEv-1));

        if (!input.empty() && input[0] == 'q') {
            break;
        }
    }

    SET_LOG_LEVEL(LogLevel::INFO);
}
