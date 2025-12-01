#include "FittingHelpers.hh"
#include "custom_pdf/RooPolya.h"
using namespace std;
using namespace RooFit;

// Important: requires RooPolya custom PDF, you need to compile it first

void PolyaFit(const char* inputRootFile, const char* histogramName,
                const char* outputCanvasName = "canvas.pdf",
                const char* csvFileName = "data_results.csv") 
{
    // Fit range
    double fit_start = 0;    // a.u.
    double fit_end = 200;   // a.u.

    // Get data histogram
    TH1D* h_signal = FileReadingUtils::Histograms::getTH1D(inputRootFile, histogramName);
    h_signal->SetDirectory(0);
    h_signal->Rebin(2);

    RooRealVar charge("charge", "Charge", 0, 200, "a.u.");
    //charge.setBins(1000, "cache");
    RooDataHist data("data", "Data", charge, h_signal);
    
    // Signal Polya distribution
    RooRealVar kPolya("kPolya", "Polya shape", 2, 1.05, 40);
    RooRealVar thetaPolya("thetaPolya", "Polya scale", 10, 0.001, 50.0, "a.u.");
    RooPolya polya("polya", "Polya", charge, kPolya, thetaPolya);

    RooRealVar nsig("nsig", "Signal Yield", 2000, 10, 5.e8);

    // Background (?)
    RooRealVar nbkg("nbkg", "Background Yield", 100, 10, 1.e5);
    // (...)

    // Model: Polya (+ Background)
    RooAddPdf model("model", "Signal", RooArgList(polya), RooArgList(nsig));

    // Fit 
    RooFitResult* fitResult = model.fitTo(data, Extended(true), Save(), Range(fit_start, fit_end),
                                          PrintLevel(-1), Minimizer("Minuit2", "Migrad"), Strategy(2));

    // Calculate fit statistics
    int nParams = model.getParameters(data)->selectByAttrib("Constant", false)->getSize();
    double ndf = h_signal->FindBin(fit_end) - h_signal->FindBin(fit_start) + 1 - nParams;

    RooAbsReal* chi2Var = model.createChi2(data, Range(fit_start, fit_end));
    double chi2 = chi2Var->getVal();
    double pvalue = (ndf > 0) ? 1 - ROOT::Math::chisquared_cdf(chi2, ndf) : 0.0;

    // Save results
    SaveFitResultsToCSV(csvFileName, fit_start, fit_end, fitResult, chi2, ndf, pvalue);

    // Plot
    RooPlotMaker plotter(charge, "dlc_gain_fit");
    plotter.SetLegendPosition(0.53, 0.60, 0.9, 0.88);

    plotter.CreatePlot("Collected primary charge (a.u.)", "Counts");
    plotter.AddData(data, "Data", kBlack, 20);
    plotter.AddPdf(model, "Polya", kRed, 1);
    //plotter.AddPdf(model, "Signal", kBlue, 2, "conv");
    //plotter.AddPdf(model, "Rot Bg", kGreen, 2, "bg_template_pdf");
    plotter.AddCustomLegendHeader("#bf{Data:} Laser");
    plotter.AddCustomLegendHeader("#bf{HV:} 340 V");
    
    // Add fit results as text
    plotter.AddText(Form("Fit range (a.u.): [%.0f, %.0f]", fit_start, fit_end), 0.53, 0.50, 0.03);
    plotter.AddText(Form("k_{Polya} = %.4f#kern[0.4]{#pm} %.4f", kPolya.getVal(), kPolya.getError()), 0.53, 0.45, 0.03);
    plotter.AddText(Form("#theta_{Polya} (a.u.) = %.4f#kern[0.4]{#pm} %.4f", thetaPolya.getVal(), thetaPolya.getError()), 0.53, 0.40, 0.03);
    plotter.AddText(Form("N_{sig} = %.0f#kern[0.4]{#pm} %.0f", nsig.getVal(), nsig.getError()), 0.53, 0.35, 0.03);
    plotter.AddText(Form("#chi^{2}/ndf = %.2f / %.0f", chi2, ndf), 0.53, 0.30, 0.03);
    
    plotter.Draw();
    plotter.SavePlot(outputCanvasName);
    plotter.Clear();
    
    // Cleanup
    delete h_signal;
    delete chi2Var;
    delete fitResult;
}

