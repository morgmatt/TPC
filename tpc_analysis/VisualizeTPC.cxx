#include "HEADERS/service_headers.hh"
#include "HEADERS/plotting_headers.hh"

using namespace std;

void ExampleTPCVisualization(const string& inputFile) {
    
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
    
    for (int evt = 0; evt < 5; evt++) {
        cout << "\n=== Processing Event " << evt << " ===" << endl;
        
        visualizer.VisualizeEvent(reader, evt);

        visualizer.AddText("Analysis in progress...", 0.02, 0.02, 0.03, kRed);

        string filename = "tpc_event_" + to_string(evt) + ".pdf";
        visualizer.SavePlot(filename.c_str());
        
        cout << "Saved: " << filename << endl;
    }
    
}

void InteractiveTPCVisualization(const string& inputFile) {
    DataReader reader(inputFile, "events");
    TPCVisualizer visualizer;

    visualizer.SetViews(TPCVisualizer::ViewType::XY,
                       TPCVisualizer::ViewType::XY,
                       TPCVisualizer::ViewType::XZ,
                       TPCVisualizer::ViewType::YZ);
                       
    visualizer.SetFeatures(TPCVisualizer::FeatureType::MAX_AMPLITUDE,
                          TPCVisualizer::FeatureType::MAX_TIME,
                          TPCVisualizer::FeatureType::MAX_AMPLITUDE,
                          TPCVisualizer::FeatureType::MAX_AMPLITUDE);
    
    visualizer.SetCanvasSize(1200, 700);
    
    cout << "=== Interactive TPC Visualization ===" << endl;
    cout << "Commands:" << endl;
    cout << "  <number>  - Go to event number" << endl;
    cout << "  n         - Next event" << endl;
    cout << "  p         - Previous event" << endl;
    cout << "  s <file>  - Save current plot" << endl;
    cout << "  q         - Quit" << endl;
    
    int currentEvent = 0;
    string input;

    visualizer.VisualizeEvent(reader, currentEvent);
    
    while (true) {
        cout << "\nCurrent event: " << currentEvent << " > ";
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
                cout << "Already at first event!" << endl;
            }
        }
        else if (input.substr(0, 2) == "s ") {
            string filename = input.substr(2);
            visualizer.SavePlot(filename.c_str());
            cout << "Saved: " << filename << endl;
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
                    cout << "Event " << eventNum << " not found!" << endl;
                }
            } catch (...) {
                cout << "Invalid command: " << input << endl;
            }
        }
    }
    
    reader.Close();
}
