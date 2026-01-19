#include "HEADERS/service_headers.hh"
#include "HEADERS/plotting_headers.hh"

using namespace std;

void SimplePlot(const char* inputFile = "RESULTS/final_results/dlc_gain/dlc_data.csv", 
                const char* x_name = "HV", 
                const char* y_name = "mpv", 
                const char* err_name = "mpv_err") {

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
  plotter.AddCustomLegendHeader("#bf{Relative DLC gain scan}");
  plotter.AddCustomLegendHeader("#bf{Data:} cosmic muons");
  
  plotter.SetAxisLimits(280.0, 360.0, -999, -999);
  plotter.AddGraph(g, "mpv", kRed, 20, "E1P");
  plotter.CreatePlot("HV (kV)", "mpv (a.u.)");
  plotter.Draw();
  plotter.SavePlot("PLOTS/dlc/dlc_gain.pdf");
  plotter.Clear();

}