#include "HEADERS/service_headers.hh"
#include "HEADERS/plotting_headers.hh"

using namespace std;

void SimplePlot(const char* inputFile = "RESULTS/final_results/drift_velocity/v_drift_data.csv", 
                const char* x_name = "VHV", 
                const char* y_name = "v_drift", 
                const char* err_name = "err_vd") {

  // Read data from file
  std::vector<double> x, y, err; 

  FileReadingUtils::CSV::readCSVColumn(inputFile, x_name, x);
  FileReadingUtils::CSV::readCSVColumn(inputFile, y_name, y);
  FileReadingUtils::CSV::readCSVColumn(inputFile, err_name, err);

  TGraphErrors* g = new TGraphErrors(x.size(), &x[0], &y[0], nullptr, &err[0]);

  // Plot
  PlotMaker plotter;
  plotter.SetCanvasSize(800, 600);
  plotter.SetLegendPosition(0.15, 0.7, 0.45, 0.9);
  plotter.SetLogScale(false, false);
  plotter.AddCustomLegendHeader("#bf{Drift velocity scan}");
  plotter.AddCustomLegendHeader("#bf{Data:} cosmic muons");
  
  plotter.SetAxisLimits(1.0, 6.0, -999, -999);
  plotter.AddGraph(g, "v_{drift}", kRed, 20, "E1P");
  plotter.CreatePlot("VHV (kV)", "v_{drift} (cm/#mus)");
  plotter.Draw();
  plotter.SavePlot("PLOTS/drift_velocity/drift_velocity.pdf");
  plotter.Clear();

}