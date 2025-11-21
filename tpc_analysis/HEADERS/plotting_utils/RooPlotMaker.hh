#ifndef ROOPLOTMAKER_HH
#define ROOPLOTMAKER_HH

#include "RooPlot.h"
#include "RooAbsPdf.h"
#include "RooAbsData.h"
#include "RooRealVar.h"
#include "RooFitResult.h"
#include "TCanvas.h"
#include "TLegend.h"
#include "TLatex.h"
#include "TFile.h"
#include "TGraph.h"
#include <vector>

class RooPlotMaker {
public:
    RooPlotMaker(RooRealVar& var, const char* name = "rooplot") : _var(var), _plotName(name) {}
    ~RooPlotMaker() = default;

    void CreatePlot(int nBins = 100, const char* xTitle = "", const char* yTitle = "");
    void CreatePlot(const char* xTitle = "", const char* yTitle = "");
    void SavePlot(const char* filename);
    void SaveToRoot(const char* filename, const char* option = "RECREATE");

    void AddData(RooAbsData& data, const char* label = "", Color_t color = kBlack, Style_t style = 20);
    void AddPdf(RooAbsPdf& pdf, const char* label = "", Color_t color = kRed, Style_t style = 1, const char* components = nullptr);
    void AddText(const char* text, double x, double y, double size = 0.04, Color_t color = kBlack);
    void AddCustomLegendHeader(const char* text);

    void SetCanvasSize(int width, int height);
    void SetLegendPosition(double x1, double y1, double x2, double y2);
    void SetLogScale(bool logY = false);
    void SetAxisLimits(double yMin, double yMax);

    void Draw();
    void Clear();

private:
    RooRealVar& _var;
    TString _plotName;
    RooPlot* _rooPlot = nullptr;
    TCanvas* _canvas = nullptr;
    TLegend* _legend = nullptr;
    TLatex* _latex = nullptr;

    struct LatexText {
        TString text;
        double x;
        double y;
        double size;
        Color_t color;
    };

    std::vector<LatexText> _latexTexts;
    std::vector<TString> _customLegendHeaders;

    int _canvasWidth = 800;
    int _canvasHeight = 600;
    double _legX1 = 0.65;
    double _legY1 = 0.65;
    double _legX2 = 0.92;
    double _legY2 = 0.92;

    bool _logY = false;
    bool _hasYLimits = false;
    double _yMin = -999;
    double _yMax = 999;

    void Initialize();
    void CreateLegend();
    void ApplyAxisLimits();
    void SetupStandardStyle();
};

void RooPlotMaker::Initialize() {
    if(_canvas) delete _canvas;
    _canvas = new TCanvas(_plotName, "", _canvasWidth, _canvasHeight);
    _canvas->cd();

    if (_legend) delete _legend;
    _legend = nullptr;

    if (_latex) delete _latex;
    _latex = nullptr;

    if (_rooPlot) delete _rooPlot;
    _rooPlot = nullptr;
}

void RooPlotMaker::Clear() {
    _latexTexts.clear();
    _customLegendHeaders.clear();

    if (_canvas) {
        delete _canvas;
        _canvas = nullptr;
    }
    if (_legend) {
        delete _legend;
        _legend = nullptr;
    }
    if (_latex) {
        delete _latex;
        _latex = nullptr;
    }
    if (_rooPlot) {
        delete _rooPlot;
        _rooPlot = nullptr;
    }
}

void RooPlotMaker::SetupStandardStyle() {
    if (!_legend) return;
    _legend->SetTextFont(43);
    _legend->SetTextSize(20);
    _legend->SetBorderSize(0);
    _legend->SetFillStyle(0);
    _legend->SetMargin(0.1);

    _legend->AddEntry((TObject*)nullptr, "#bf{TPC Characterization}", "");
    _legend->AddEntry((TObject*)nullptr, "#bf{DLC gain scan}", "");
    //_legend->AddEntry((TObject*)nullptr, "2024 apass1 MinBias", "");

}

void RooPlotMaker::CreatePlot(int nBins, const char* xTitle, const char* yTitle) {
    Initialize();

    if (nBins <= 0) {
        _rooPlot = _var.frame();
    } else {
        _rooPlot = _var.frame(nBins);
    }
    if (!_rooPlot) return;
    
    _rooPlot->SetTitle("");
    _rooPlot->GetXaxis()->SetTitle(strlen(xTitle) > 0 ? xTitle : _var.GetTitle());
    _rooPlot->GetYaxis()->SetTitle(yTitle);
    
    _rooPlot->GetYaxis()->SetLabelFont(43);
    _rooPlot->GetYaxis()->SetLabelSize(20);
    _rooPlot->GetYaxis()->SetTitleFont(43);
    _rooPlot->GetYaxis()->SetTitleSize(20);
    _rooPlot->GetXaxis()->SetLabelFont(43);
    _rooPlot->GetXaxis()->SetLabelSize(20);
    _rooPlot->GetXaxis()->SetTitleFont(43);
    _rooPlot->GetXaxis()->SetTitleSize(20);
}

void RooPlotMaker::CreatePlot(const char* xTitle, const char* yTitle) {
    CreatePlot(0, xTitle, yTitle);
}

void RooPlotMaker::AddData(RooAbsData& data, const char* label, Color_t color, Style_t style) {
    if (!_rooPlot) return;
    
    data.plotOn(_rooPlot, 
                RooFit::MarkerColor(color), 
                RooFit::MarkerStyle(style),
                RooFit::MarkerSize(0.8),
                RooFit::LineWidth(1),
                RooFit::Name(label));
}

void RooPlotMaker::AddPdf(RooAbsPdf& pdf, const char* label, Color_t color, Style_t style, const char* components) {
    if (!_rooPlot) return;
    
    if (components) {
        pdf.plotOn(_rooPlot, 
                   RooFit::LineColor(color), 
                   RooFit::LineStyle(style),
                   RooFit::LineWidth(1),
                   RooFit::Components(components), 
                   RooFit::Name(label),
                   RooFit::Precision(1e-6));
    } else {
        pdf.plotOn(_rooPlot, 
                   RooFit::LineColor(color), 
                   RooFit::LineStyle(style),
                   RooFit::LineWidth(2),
                   RooFit::Name(label),
                   RooFit::Precision(1e-6));
    }
}

void RooPlotMaker::AddCustomLegendHeader(const char* text) {
    if (!text) return;
    _customLegendHeaders.push_back(TString(text));
}

void RooPlotMaker::AddText(const char* text, double x, double y, double size, Color_t color) {
    if (!text) return;
    LatexText latex;
    latex.text = TString(text);
    latex.x = x;
    latex.y = y;
    latex.size = size;
    latex.color = color;
    _latexTexts.push_back(latex);
}

void RooPlotMaker::CreateLegend() {
    if (_legend) return;
    _legend = new TLegend(_legX1, _legY1, _legX2, _legY2);
    if (!_legend) return;

    SetupStandardStyle();
}

void RooPlotMaker::Draw() {
    if (!_canvas || !_rooPlot) return;
    
    _canvas->cd();
    
    ApplyAxisLimits();
    TGaxis::SetMaxDigits(3);
    _rooPlot->Draw();
    
    // Create and draw legend
    CreateLegend();
    if (_legend) {
        // Additional headers
        for (const auto& header : _customLegendHeaders) {
            _legend->AddEntry((TObject*)nullptr, header, "");
        }
        
        Int_t nObjects = _rooPlot->numItems();
        for (Int_t i = 0; i < nObjects; i++) {
            TObject* obj = _rooPlot->getObject(i);
            if (obj) {
                TString name = obj->GetName();
                if (!name.IsNull() && !name.BeginsWith("h_")) { // Skip default histogram names
                    if (obj->InheritsFrom("TGraphErrors") || obj->InheritsFrom("RooHist")) {
                        _legend->AddEntry(obj, name, "pe");
                    } else if (obj->InheritsFrom("TGraph") || obj->InheritsFrom("RooCurve")) {
                        _legend->AddEntry(obj, name, "l");
                    }
                }
            }
        }
        
        _legend->Draw();
    }
    
    // Draw other text
    for (const auto& latex : _latexTexts) {
        if (!_latex) _latex = new TLatex();
        _latex->SetNDC();
        _latex->SetTextFont(43);
        _latex->SetTextSize(20);
        _latex->SetTextColor(latex.color);
        _latex->DrawLatex(latex.x, latex.y, latex.text);
    }
    
    _canvas->Update();
}

void RooPlotMaker::ApplyAxisLimits() {
    if (!_rooPlot) return;
    
    if (_hasYLimits) {
        _rooPlot->SetMinimum(_yMin);
        _rooPlot->SetMaximum(_yMax);
    }
    
    if (_logY) _canvas->SetLogy();
}

void RooPlotMaker::SavePlot(const char* filename) {
    if (!_canvas) return;
    _canvas->SaveAs(filename);
}

void RooPlotMaker::SaveToRoot(const char* filename, const char* option) {
    TFile* file = TFile::Open(filename, option);
    if (!file || !_canvas) return;
    _canvas->Write();
    if (_rooPlot) _rooPlot->Write();
    file->Close();
    delete file;
}

void RooPlotMaker::SetCanvasSize(int width, int height) {
    _canvasWidth = width;
    _canvasHeight = height;
}

void RooPlotMaker::SetLegendPosition(double x1, double y1, double x2, double y2) {
    _legX1 = x1;
    _legY1 = y1;
    _legX2 = x2;
    _legY2 = y2;
}

void RooPlotMaker::SetLogScale(bool logY) {
    _logY = logY;
    if (_rooPlot) {
        _rooPlot->GetYaxis()->SetMoreLogLabels();
    }
}

void RooPlotMaker::SetAxisLimits(double yMin, double yMax) {
    if (yMin != -999 && yMax != -999 && yMin < yMax) {
        _yMin = yMin;
        _yMax = yMax;
        _hasYLimits = true;
    }
}

#endif // ROOPLOTMAKER_HH