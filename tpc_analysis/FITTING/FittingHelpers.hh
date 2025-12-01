#ifndef FITTING_HELPERS_HH
#define FITTING_HELPERS_HH

#include "../HEADERS/service_headers.hh"
#include "../HEADERS/plotting_headers.hh"
#include "../HEADERS/physics_headers.hh"

#include "RooRealVar.h"
#include "RooDataHist.h"
#include "RooGaussian.h"
#include "RooCrystalBall.h"
#include "RooPolynomial.h"
#include "RooExponential.h"
#include "RooAddPdf.h"
#include "RooFitResult.h"
#include "RooPlot.h"
#include "RooConstVar.h"
#include "RooFFTConvPdf.h"
#include "RooHistPdf.h"

#include "TCanvas.h"
#include "TPad.h"
#include "TLegend.h"
#include "TH1D.h"
#include "TH2D.h"
#include "TStyle.h"

#include <fstream>
#include <iostream>
#include <iomanip>

void SaveFitResultsToCSV(const char* csvFilename, 
                         double fit_start, double fit_end,
                         RooFitResult* fitResult, 
                         double chi2, double ndf, double pvalue)
{
    // Verify if the output file already exists
    bool fileExists = (std::ifstream(csvFilename).good());

    std::ofstream csvFile(csvFilename, std::ios::app);
    if (!csvFile.is_open()) {
        std::cerr << "Error: cannot open CSV file... " << csvFilename << std::endl;
        return;
    }

    // Eventually write the header
    if (!fileExists) {
        csvFile << "FitStart,FitEnd,"
                << "Mpv,MpvError,SigmaL,SigmaLError,"
                << "sigmaGauss,sigmaGaussError,"
                << "kPolya,kPolyaError,thetaPolya,thetaPolyaError,"
                << "Nsig,NsigError,"
                << "Chi2,NDF,Chi2NDF,PValue,FitStatus,edm\n";
    }
    
    // Parameters extraction from RooFitResult
    RooArgList params = fitResult->floatParsFinal();
    RooRealVar* mpv = (RooRealVar*)params.find("mpv");
    RooRealVar* sigma = (RooRealVar*)params.find("sigmaL");
    RooRealVar* sigmaGauss = (RooRealVar*)params.find("sigmaGauss");
    RooRealVar* nsig = (RooRealVar*)params.find("nsig");
    RooRealVar* kPolya = (RooRealVar*)params.find("kPolya");
    RooRealVar* thetaPolya = (RooRealVar*)params.find("thetaPolya");
    
    // Write the results to csv format
    csvFile << std::fixed;

    csvFile << std::setprecision(2);
    csvFile << fit_start << "," << fit_end << ",";

    csvFile << std::setprecision(8);
    if (mpv) csvFile << mpv->getVal() << "," << mpv->getError() << ",";
    else csvFile << "0,0,";
    if (sigma) csvFile << sigma->getVal() << "," << sigma->getError() << ",";
    else csvFile << "0,0,";
    if (sigmaGauss) csvFile << sigmaGauss->getVal() << "," << sigmaGauss->getError() << ",";
    else csvFile << "0,0,";
    if (kPolya) csvFile << kPolya->getVal() << "," << kPolya->getError() << ",";
    else csvFile << "0,0,";
    if (thetaPolya) csvFile << thetaPolya->getVal() << "," << thetaPolya->getError() << ",";
    else csvFile << "0,0,";

    csvFile << std::setprecision(2);
    if (nsig) csvFile << nsig->getVal() << "," << nsig->getError() << ",";
    else csvFile << "0,0,";

    csvFile << std::setprecision(4);
    csvFile << chi2 << "," << ndf << "," << (chi2/ndf) << ","
            << pvalue << "," << fitResult->status() << "," << fitResult->edm() << "\n";

    csvFile.close();
}

double ComputePurity(RooRealVar& mass, RooRealVar& mean, RooRealVar& sigma, RooRealVar& nsig, RooRealVar& nbkg, RooAbsReal& signal, RooAbsReal& background)
{
    // Compute purity
    double peak_mean = mean.getVal();
    double peak_sigma = sigma.getVal();
    double n_sigma = 4.0;
    double low = peak_mean - n_sigma * peak_sigma;
    double high = peak_mean + n_sigma * peak_sigma;
    mass.setRange("tempRange", low, high);

    RooAbsReal* sigFrac = signal.createIntegral(mass, RooFit::NormSet(mass), RooFit::Range("tempRange"));
    RooAbsReal* bkgFrac = background.createIntegral(mass, RooFit::NormSet(mass), RooFit::Range("tempRange"));

    double Nsig = nsig.getVal() * sigFrac->getVal();
    double Nbkg = nbkg.getVal() * bkgFrac->getVal();
    double purity = (Nsig + Nbkg > 0) ? Nsig / (Nsig + Nbkg) : 0.0;
    delete sigFrac;
    delete bkgFrac;
    return purity;
}

#endif // FITTING_HELPERS_HH