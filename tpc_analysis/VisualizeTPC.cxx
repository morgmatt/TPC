#include "HEADERS/service_headers.hh"
#include "HEADERS/plotting_headers.hh"

using namespace std;

void TPCVisualization(const string& inputFile) {
    
    DataReader reader(inputFile, "analyzed");

    TPCVisualizer visualizer;
    
    visualizer.SetViews(TPCVisualizer::ViewType::XY,  // Top-left
                       TPCVisualizer::ViewType::YZ,   // Top-right
                       TPCVisualizer::ViewType::XZ,   // Bottom-left
                       TPCVisualizer::ViewType::XY);  // Bottom-right

    visualizer.SetFeatures(TPCVisualizer::FeatureType::MAX_AMPLITUDE,  // Top-left
                          TPCVisualizer::FeatureType::MAX_AMPLITUDE,        // Top-right
                          TPCVisualizer::FeatureType::MAX_AMPLITUDE,     // Bottom-left
                          TPCVisualizer::FeatureType::CLUSTER_ID);  // Bottom-right
    
    visualizer.SetCanvasSize(1050, 900);
    visualizer.SetMainTitle("TPC Event Analysis");
    visualizer.SetColorPalette(1);
    visualizer.SetGrid(true, true);
    visualizer.SetGridStyle(kBlack, 3, 1);

    LOG_HEADER("Starting TPC Visualization");
    LOG_INFO("Opening input file: " + inputFile);
    
    for (int evt = 0; evt < 5; evt++) {
        LOG_INFO("Processing Event " + to_string(evt));

        visualizer.VisualizeEvent(reader, evt);

        string filename = "PLOTS/visualizer/tpc_event_" + to_string(evt) + ".pdf";
        visualizer.SavePlot(filename.c_str());

        LOG_INFO("Saved: " + filename);
    }
    
}

void InteractiveTPCVisualization(const string& inputFile) {
    DataReader reader(inputFile, "events");
    TPCVisualizer visualizer;

    visualizer.SetViews(TPCVisualizer::ViewType::XY,  // Top-left
                       TPCVisualizer::ViewType::YZ,   // Top-right
                       TPCVisualizer::ViewType::XZ,   // Bottom-left
                       TPCVisualizer::ViewType::XY);  // Bottom-right

    visualizer.SetFeatures(TPCVisualizer::FeatureType::MAX_AMPLITUDE,  // Top-left
                          TPCVisualizer::FeatureType::MAX_AMPLITUDE,        // Top-right
                          TPCVisualizer::FeatureType::MAX_AMPLITUDE,     // Bottom-left
                          TPCVisualizer::FeatureType::CLUSTER_ID);  // Bottom-right
    
    visualizer.SetCanvasSize(1050, 900);
    visualizer.SetMainTitle("TPC Event Analysis");
    visualizer.SetColorPalette(1);
    visualizer.SetGrid(true, true);
    visualizer.SetGridStyle(kBlack, 3, 1);

    LOG_HEADER("Interactive TPC Visualization");
    LOG_INFO("Commands:");
    LOG_INFO("  <number>  - Go to event number");
    LOG_INFO("  n         - Next event");
    LOG_INFO("  p         - Previous event");
    LOG_INFO("  s <file>  - Save current plot");
    LOG_INFO("  q         - Quit");

    int currentEvent = 0;
    string input;

    visualizer.VisualizeEvent(reader, currentEvent);
    
    while (true) {
        LOG_INFO("\nCurrent event: " + to_string(currentEvent) + " > ");
        getline(cin, input);
        
        if (input == "q" || input == "quit") {
            break;
        }
        else if (input == "n" || input == "next") {
            currentEvent++;
            if (reader.getEvent(currentEvent)) {
                visualizer.UpdateData(reader);
                visualizer.Draw();
            } else {
                cout << "Event " << currentEvent << " not found!" << endl;
                currentEvent--;
            }
        }
        else if (input == "p" || input == "prev") {
            if (currentEvent > 0) {
                currentEvent--;
                reader.getEvent(currentEvent);
                visualizer.UpdateData(reader);
                visualizer.Draw();
            } else {
                LOG_WARNING("Already at first event!");
            }
        }
        else if (input.substr(0, 2) == "s ") {
            string filename = input.substr(2);
            visualizer.SavePlot(filename.c_str());
            LOG_INFO("Saved: " + filename);
        }
        else {
            // Try to parse as event number
            try {
                int eventNum = stoi(input);
                if (reader.getEvent(eventNum)) {
                    currentEvent = eventNum;
                    visualizer.UpdateData(reader);
                    visualizer.Draw();
                } else {
                    LOG_WARNING("Event " + to_string(eventNum) + " not found!");
                }
            } catch (...) {
                LOG_WARNING("Invalid command: " + input);
            }
        }
    }
    
    reader.Close();
}

void ShowWaveform(const string& inputFile, int theEvent = 10, int padx_left = 0, int pady_bottom = 0, const int nx = 1, const int ny = 1){
    //Check the number of pads
    if ( nx+padx_left > NPAD_X || ny+pady_bottom > NPAD_Y ) {
        LOG_ERROR("Too many pads! (press a key...)");
        cin.get();
        return;
    }

    //Get the waveforms for the desired event
    DataReader reader(inputFile, "events");
    if(!reader.getEvent(theEvent)) {
        LOG_ERROR("Event not found! (press a key...)");
        cin.get();
        return;
    } 

    LOG_HEADER("Plotting Waveforms from file [" + inputFile + "] and event " + to_string(theEvent));
    LOG_INFO("Visualizing pads from (" + to_string(padx_left) + ", " + to_string(pady_bottom) + ") to pad (" + to_string(padx_left+nx) + ", " + to_string(pady_bottom+ny) + ")");
    auto& wf = reader.getWaveforms();
    
    //Setting up the canvas
    gStyle->SetOptStat(0);
    auto C = (TCanvas*) gROOT->FindObject("C");
    if (C) delete C;
    C = new TCanvas("C", "canvas", 1400, 800);
    C->SetFillStyle(4000);
 
    // External Margins
    Float_t lMargin = 0.05;
    Float_t rMargin = 0.01;
    Float_t bMargin = 0.05;
    Float_t tMargin = 0.01;
    Float_t vSpacing = 0.0;
    Float_t hSpacing = 0.0;

    CommonPlotFunctions::CanvasPartition(C, nx, ny, lMargin, rMargin, bMargin, tMargin, vSpacing, hSpacing);
    TPad* pad[nx][ny];
    
    //Loop over all pads
    for (int i = 0; i < nx; i++) {
        for (int j = 0; j < ny; j++) {
            C->cd(0);
 
            // Get the pads created by CanvasPartition
            pad[i][j] = (TPad*) C->FindObject(TString::Format("pad_%d_%d", i, j).Data());
            pad[i][j]->Draw();
            pad[i][j]->SetFillStyle(4000);
            pad[i][j]->SetFrameFillStyle(4000);
            pad[i][j]->cd();

            //Generate the TGraph with the waveform for each pad
            int k = padNum(padx_left + i, pady_bottom + j);
            double x_vals[SAMPLES];
            double y_vals[SAMPLES];
            for (int s = 0; s < SAMPLES; s++){
                x_vals[s]=s;
                y_vals[s]=wf[k][s];
            }

            TGraph* gr = new TGraph(SAMPLES, x_vals, y_vals);
            gr->SetTitle("");
            gr->SetMarkerStyle(20);
            gr->SetMarkerSize(0.5);
            //Some graphical settings
            Float_t xFactor = pad[0][0]->GetAbsWNDC() / pad[i][j]->GetAbsWNDC();
            Float_t yFactor = pad[0][0]->GetAbsHNDC() / pad[i][j]->GetAbsHNDC();

            // Format for y axis
            gr->GetYaxis()->SetLabelFont(43);
            gr->GetYaxis()->SetLabelSize(16);
            gr->GetYaxis()->SetLabelOffset(0.02);
            gr->GetYaxis()->SetTitleFont(43);
            gr->GetYaxis()->SetTitleSize(16);
            gr->GetYaxis()->SetTitleOffset(2);
            gr->GetYaxis()->CenterTitle();
            gr->GetYaxis()->SetNdivisions(505);
            gr->GetYaxis()->SetTickLength(xFactor * 0.04 / yFactor);
 
            // Format for x axis
            gr->GetXaxis()->SetLabelFont(43);
            gr->GetXaxis()->SetLabelSize(16);
            gr->GetXaxis()->SetLabelOffset(0.02);
            gr->GetXaxis()->SetTitleFont(43);
            gr->GetXaxis()->SetTitleSize(16);
            gr->GetXaxis()->SetTitleOffset(1);
            gr->GetXaxis()->CenterTitle();
            gr->GetXaxis()->SetNdivisions(505);
            gr->GetXaxis()->SetTickLength(yFactor * 0.06 / xFactor);

            //Draw the waveform
            gr->Draw("APL");

            TText text;
            text.SetTextAlign(31);
            text.SetTextFont(43);
            text.SetTextSize(10);
            auto text_str = TString::Format("pad_%d_%d", i+padx_left, j+pady_bottom);
            text.DrawTextNDC(XtoPad(0.9), YtoPad(0.8), text_str.Data());
        }    
    }
    C->cd();
    C->Update();
    C->Draw();
}