#ifndef PLOTMAKER_HH
#define PLOTMAKER_HH

#include "CommonPlotFunctions.hh"

class PlotMaker {
public:
    PlotMaker() = default;
    ~PlotMaker() = default;

    void Draw();
    void DrawWithResiduals();
    void CreatePlot(const char* xTitle, const char* yTitle);
    void CreatePlotWithResiduals(const char* xTitle, const char* yTitle, const char* resTitle = "Residuals");
    void SavePlot(const char* filename);
    
    void AddHistogram(TH1D* hist, const char* label = "", Color_t color = kBlack, Style_t style = 1, const char* drawOptions = "E1P");
    void AddGraph(TGraphErrors* graph, const char* label = "", Color_t color = kBlack, Style_t style = 1, const char* drawOptions = "PE");
    void AddFunction(TF1* func, const char* label = "", Color_t color = kBlack, Style_t style = 1, const char* drawOptions = "L");
    void AddText(const char* text, double x, double y, double size = 0.04, Color_t color = kBlack);
    void AddCustomLegendHeader(const char* text);
    void AddResidual(TGraphErrors* resGraph, const char* label = "", Color_t color = kRed, Style_t style = 1);
    void AddResidual(TH1D* dataHist, TF1* modelFunc, const char* label = "", Color_t color = kRed, Style_t style = 1);
    void AddVerticalLine(double x, const char* label = "", Color_t color = kBlack, Style_t style = 2, Width_t width = 1);
    void AddHorizontalLine(double y, const char* label = "", Color_t color = kBlack, Style_t style = 2, Width_t width = 1);


    void SetCanvasSize(int width, int height);
    void SetLegendPosition(double x1, double y1, double x2, double y2);
    void SetLogScale(bool logX = false, bool logY = false);
    void SetAxisLimits(double xMin, double xMax, double yMin, double yMax);
    void SetResidualRange(double yMin, double yMax);

    void Clear();

private:
    TCanvas* _canvas = nullptr;
    TLegend* _legend = nullptr;
    TLatex* _latex = nullptr;

    TString _mainXTitle;
    TString _mainYTitle;
    TString _residualYTitle;

    struct PlotObject {
        TObject* obj;
        TString label;
        TString drawOptions;
        TString legendOptions;
        bool isFirst;
    };

    struct LatexText {
        TString text;
        double x;
        double y;
        double size;
        Color_t color;
    };

    struct Residual {
        TGraphErrors* graph;
        TString label;
        Color_t color;
        Style_t style;
    };

    struct PlotLine {
        TLine* line;
        TString label;
        bool isVertical;
        bool isHorizontal;
    };

    std::vector<PlotObject> _plotObjects;
    std::vector<LatexText> _latexTexts;
    std::vector<TString> _customLegendHeaders;
    std::vector<Residual> _residualObjects;
    std::vector<PlotLine> _plotLines;

    int _canvasWidth = 800;
    int _canvasHeight = 600;
    double _legX1 = 0.65;
    double _legY1 = 0.65;
    double _legX2 = 0.92;
    double _legY2 = 0.92;

    bool _logX = false;
    bool _logY = false;
    bool _hasXLimits = false;
    bool _hasYLimits = false;
    double _xMin = -999;
    double _xMax = 999;
    double _yMin = -999;
    double _yMax = 999;

    bool _hasResiduals = false;
    bool _hasResidualRange = false;
    double _residualYMin = -999;
    double _residualYMax = 999;

    TH1D* _frameHist = nullptr;
    TH1D* _residualFrame = nullptr;

    void Initialize();
    void CreateLegend();
    void SetupStandardStyle();
    void SetupFrame();
    void CreateFrameHistogram();
    void CreateResidualFrame();
    void ApplyAxisLimits();

    void SetupHistogram(TH1D* hist, Color_t color, Style_t style);
    void SetupGraph(TGraphErrors* graph, Color_t color, Style_t style);
    void SetupFunction(TF1* func, Color_t color, Style_t style);
    void SetupLine(TLine* line, Color_t color, Style_t style, Width_t width);
    void SetupResidual(TGraphErrors* resGraph, Color_t color, Style_t style);
    TGraphErrors* CalculateResiduals(TH1D* data, TF1* func, const char* name);

    void DrawLatexTexts();
    void DrawMainPlot();
    void DrawResidualPlot();
};

void PlotMaker::Initialize() {
    if(_canvas) delete _canvas;
    _canvas = new TCanvas("canvas", "", _canvasWidth, _canvasHeight);
    _canvas->cd();

    if (_legend) delete _legend;
    _legend = nullptr;

    if (_latex) delete _latex;
    _latex = nullptr;
}

void PlotMaker::Clear() {
    _plotObjects.clear();
    _latexTexts.clear();
    _customLegendHeaders.clear();

    for (auto& lineObj : _plotLines) {
        if (lineObj.line) delete lineObj.line;
    }
    _plotLines.clear();

    for (auto& residual : _residualObjects) {
        if (residual.graph) delete residual.graph;
    }
    _residualObjects.clear();
    _hasResiduals = false;
    _hasResidualRange = false;

    _hasXLimits = false;
    _hasYLimits = false;
    _logX = false;
    _logY = false;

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

    if (_frameHist) {
        delete _frameHist;
        _frameHist = nullptr;
    }

    if (_residualFrame) {
        delete _residualFrame;
        _residualFrame = nullptr;
    }
}

void PlotMaker::SetupStandardStyle() {
    if (!_legend) return;
    _legend->SetTextFont(43);
    _legend->SetTextSize(20);
    _legend->SetBorderSize(0);
    _legend->SetFillStyle(0);
    _legend->SetMargin(0.1);

    _legend->AddEntry((TObject*)nullptr, "#bf{TPC Characterization}", "");
    //_legend->AddEntry((TObject*)nullptr, "Cosmic muon run", "");  
    //_legend->AddEntry((TObject*)nullptr, "2024 apass1 MinBias", "");

}

void PlotMaker::AddHistogram(TH1D* hist, const char* label, Color_t color, Style_t style, const char* drawOptions) {
    if (!hist) return;
    hist->SetTitle("");
    SetupHistogram(hist, color, style);
    PlotObject obj;
    obj.obj = hist;
    obj.label = label;
    obj.drawOptions = drawOptions ? TString(drawOptions) : "E1P";
    obj.legendOptions = "ep";
    obj.isFirst = _plotObjects.empty();

    _plotObjects.push_back(obj);
}

void PlotMaker::AddGraph(TGraphErrors* graph, const char* label, Color_t color, Style_t style, const char* drawOptions) {
    if (!graph) return;
    graph->SetTitle("");
    SetupGraph(graph, color, style);
    PlotObject obj;
    obj.obj = graph;
    obj.label = label;
    obj.drawOptions = drawOptions ? TString(drawOptions) : "PE";
    obj.legendOptions = "ep";
    obj.isFirst = _plotObjects.empty();

    _plotObjects.push_back(obj);
}

void PlotMaker::AddFunction(TF1* func, const char* label, Color_t color, Style_t style, const char* drawOptions) {
    if (!func) return;
    if (_plotObjects.empty()) return;
    func->SetTitle("");
    SetupFunction(func, color, style);
    PlotObject obj;
    obj.obj = func;
    obj.label = label;
    obj.drawOptions = drawOptions ? TString(drawOptions) : "L";
    obj.legendOptions = "l";
    obj.isFirst = false;

    _plotObjects.push_back(obj);
}

void PlotMaker::AddCustomLegendHeader(const char* text) {
    if (!text) return;
    _customLegendHeaders.push_back(TString(text));
}

void PlotMaker::AddText(const char* text, double x, double y, double size, Color_t color) {
    if (!text) return;
    LatexText latex;
    latex.text = TString(text);
    latex.x = x;
    latex.y = y;
    latex.size = size;
    latex.color = color;
    _latexTexts.push_back(latex);
}

void PlotMaker::AddVerticalLine(double x, const char* label, Color_t color, Style_t style, Width_t width) {
    double yMin = _hasYLimits ? _yMin : 0;
    double yMax = _hasYLimits ? _yMax : 100;
    TLine* line = new TLine(x, yMin, x, yMax);
    SetupLine(line, color, style, width);
    _plotLines.push_back({line, label, true, false});
}

void PlotMaker::AddHorizontalLine(double y, const char* label, Color_t color, Style_t style, Width_t width) {
    double xMin = _hasXLimits ? _xMin : 0;
    double xMax = _hasXLimits ? _xMax : 10;

    TLine* line = new TLine(xMin, y, xMax, y);
    SetupLine(line, color, style, width);
    _plotLines.push_back({line, label, false, true});
}

void PlotMaker::SetupLine(TLine* line, Color_t color, Style_t style, Width_t width) {
    if (!line) return;
    line->SetLineColor(color);
    line->SetLineStyle(style);
    line->SetLineWidth(width);
}

void PlotMaker::SetupHistogram(TH1D* hist, Color_t color, Style_t style) {
    if (!hist) return;
    hist->SetLineColor(color);
    hist->SetMarkerColor(color);
    hist->SetMarkerStyle(style);
    hist->SetMarkerSize(0.8);
    hist->SetStats(false);
    hist->SetFillStyle(0);
    hist->SetFillColor(color);

    hist->SetTitle("");
}

void PlotMaker::SetupGraph(TGraphErrors* graph, Color_t color, Style_t style) {
    if (!graph) return;
    graph->SetLineColor(color);
    graph->SetMarkerColor(color);
    graph->SetMarkerStyle(style);
    graph->SetMarkerSize(1.2);

    graph->SetTitle("");
}

void PlotMaker::SetupFunction(TF1* func, Color_t color, Style_t style) {
    if (!func) return;
    func->SetLineColor(color);
    func->SetLineStyle(style);
}

void PlotMaker::CreatePlot(const char* xTitle, const char* yTitle) {
    _hasResiduals = false;
    _mainXTitle = xTitle;
    _mainYTitle = yTitle;
    Initialize();
    if (!_canvas) return;
}

void PlotMaker::CreateLegend() {
    if (_legend) return;
    _legend = new TLegend(_legX1, _legY1, _legX2, _legY2);
    if (!_legend) return;

    SetupStandardStyle();
}

void PlotMaker::Draw() {
    if (!_canvas || _plotObjects.empty()) return;

    _canvas->cd();
    
    if (_logX) _canvas->SetLogx();
    if (_logY) _canvas->SetLogy();

    // Setup frame 
    CreateFrameHistogram();
    SetupFrame();
    TGaxis::SetMaxDigits(3);
    _frameHist->Draw("AXIS");
    
    // Draw all objects with "same"
    for (const auto& obj : _plotObjects) {
        TString options = obj.drawOptions;
        if (!options.Contains("same")) options += " same";
        obj.obj->Draw(options);
    }
    for (const auto& lineObj : _plotLines) {
        lineObj.line->Draw("same");
    }
    // Create legend and add entries
    CreateLegend();
    if (_legend) {
        for (const auto& header : _customLegendHeaders) {
            _legend->AddEntry((TObject*)nullptr, header, "");
        }
        for (const auto& obj : _plotObjects) {
            if (!obj.label.IsNull()) {
                _legend->AddEntry(obj.obj, obj.label.Data(), obj.legendOptions.Data());
            }
        }
        _legend->Draw();
    }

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

void PlotMaker::SavePlot(const char* filename) {
    if (!_canvas) return;
    _canvas->SaveAs(filename);
}

void PlotMaker::SetCanvasSize(int width, int height) {
    _canvasWidth = width;
    _canvasHeight = height;
}

void PlotMaker::SetLegendPosition(double x1, double y1, double x2, double y2) {
    _legX1 = x1;
    _legY1 = y1;
    _legX2 = x2;
    _legY2 = y2;
}

void PlotMaker::SetLogScale(bool logX, bool logY) {
    _logX = logX;
    _logY = logY;

    if (!_plotObjects.empty() && _plotObjects[0].obj) {
        if (TH1D* hist = dynamic_cast<TH1D*>(_plotObjects[0].obj)) {
            hist->GetXaxis()->SetMoreLogLabels();
            hist->GetYaxis()->SetMoreLogLabels();
        } else if (TGraphErrors* graph = dynamic_cast<TGraphErrors*>(_plotObjects[0].obj)) {
            graph->GetXaxis()->SetMoreLogLabels();
            graph->GetYaxis()->SetMoreLogLabels();
        }
    }
}

void PlotMaker::SetAxisLimits(double xMin, double xMax, double yMin, double yMax) {
    if (xMin != -999 && xMax != -999 && xMin < xMax) {
        _xMin = xMin;
        _xMax = xMax;
        _hasXLimits = true;
    }
    if (yMin != -999 && yMax != -999 && yMin < yMax) {
        _yMin = yMin;
        _yMax = yMax;
        _hasYLimits = true;
    }
}

void PlotMaker::SetResidualRange(double yMin, double yMax) {
    _residualYMin = yMin;
    _residualYMax = yMax;
    _hasResidualRange = true;
}

void PlotMaker::ApplyAxisLimits() {
    if (!_canvas || _plotObjects.empty()) return;

    TObject* first_obj = _plotObjects[0].obj;

    if (TH1D* hist = dynamic_cast<TH1D*>(first_obj)) {
        if (_hasXLimits) {
            hist->GetXaxis()->SetRangeUser(_xMin, _xMax);
        }
        if (_hasYLimits) {
            hist->SetMinimum(_yMin);
            hist->SetMaximum(_yMax);
        }
    } else if (TGraphErrors* graph = dynamic_cast<TGraphErrors*>(first_obj)) {
        if (_hasXLimits) {
            graph->GetXaxis()->SetRangeUser(_xMin, _xMax);
        }
        if (_hasYLimits) {
            graph->SetMinimum(_yMin);
            graph->SetMaximum(_yMax);
        }
    }
}

void PlotMaker::AddResidual(TGraphErrors* residualGraph, const char* label, Color_t color, Style_t style) {
    if (!residualGraph) return;
    
    SetupResidual(residualGraph, color, style);
    
    Residual obj;
    obj.graph = residualGraph;
    obj.label = label;
    obj.color = color;
    obj.style = style;

    _residualObjects.push_back(obj);
}

void PlotMaker::AddResidual(TH1D* dataHist, TF1* modelFunc, const char* label, Color_t color, Style_t style) {
    if (!dataHist || !modelFunc) return;
    
    TString graphName = Form("residuals_%s_%s", dataHist->GetName(), modelFunc->GetName());
    TGraphErrors* residualGraph = CalculateResiduals(dataHist, modelFunc, graphName);
    
    if (residualGraph) {
        AddResidual(residualGraph, label, color, style);
    }
}

TGraphErrors* PlotMaker::CalculateResiduals(TH1D* data, TF1* func, const char* name) {
    if (!data || !func) return nullptr;
    
    int nPoints = 0;
    std::vector<double> x, y, ex, ey;
    
    for (int i = 1; i <= data->GetNbinsX(); i++) {
        double dataVal = data->GetBinContent(i);
        double dataErr = data->GetBinError(i);
        double binCenter = data->GetBinCenter(i);
        double binWidth = data->GetBinWidth(i);
        double modelVal = func->Eval(binCenter);
        
        if (dataErr > 0 && modelVal > 0) {
            double residual = (dataVal - modelVal) / dataErr;
            
            x.push_back(binCenter);
            y.push_back(residual);
            ex.push_back(binWidth / 2.0);
            ey.push_back(1);
            nPoints++;
        }
    }
    
    if (nPoints == 0) return nullptr;
    
    TGraphErrors* graph = new TGraphErrors(nPoints, x.data(), y.data(), ex.data(), ey.data());
    graph->SetName(name);
    graph->SetTitle("");
    
    return graph;
}

void PlotMaker::SetupResidual(TGraphErrors* graph, Color_t color, Style_t style) {
    if (!graph) return;

    graph->SetMarkerColor(color);
    graph->SetLineColor(color);
    graph->SetMarkerStyle(style);

    graph->GetYaxis()->SetLabelFont(43);
	graph->GetYaxis()->SetLabelSize(20);
    graph->GetYaxis()->SetTitleFont(43);
    graph->GetYaxis()->SetTitleSize(20);
	graph->GetXaxis()->SetLabelFont(43);
	graph->GetXaxis()->SetLabelSize(20);
    graph->GetXaxis()->SetTitleFont(43);
    graph->GetXaxis()->SetTitleSize(20);
    graph->SetTitle("");
}

void PlotMaker::CreatePlotWithResiduals(const char* xTitle, const char* yTitle, const char* residualYTitle) {
    _hasResiduals = true;
    _mainXTitle = xTitle;
    _mainYTitle = yTitle;
    _residualYTitle = residualYTitle;

    Initialize();
    CommonPlotFunctions::ResidualPlotPartition(_canvas, 1, 0.12, 0.07, 0.10, 0.05);
}

void PlotMaker::CreateFrameHistogram() {
    if (_frameHist) {
        delete _frameHist;
    }

    // Create empty hist with appropriate ranges
    double xMin = _hasXLimits ? _xMin : 0;
    double xMax = _hasXLimits ? _xMax : 10;
    double yMin = _hasYLimits ? _yMin : 0;
    double yMax = _hasYLimits ? _yMax : 100;
    
    // Eventually deduce range from objects
    if (!_hasXLimits || !_hasYLimits) {
        for (const auto& obj : _plotObjects) {
            if (TH1D* hist = dynamic_cast<TH1D*>(obj.obj)) {
                if (!_hasXLimits) {
                    xMin = hist->GetXaxis()->GetXmin();
                    xMax = hist->GetXaxis()->GetXmax();
                }
                if (!_hasYLimits) {
                    yMin = hist->GetMinimum() * 0.8;
                    yMax = hist->GetMaximum() * 1.2;
                }
                break;
            } else if (TGraphErrors* graph = dynamic_cast<TGraphErrors*>(obj.obj)) {
                if (!_hasXLimits) {
                    double tempXMin, tempXMax, tempYMin, tempYMax;
                    graph->ComputeRange(tempXMin, tempYMin, tempXMax, tempYMax);
                    xMin = tempXMin;
                    xMax = tempXMax;
                }
                if (!_hasYLimits) {
                    double tempXMin, tempXMax, tempYMin, tempYMax;
                    graph->ComputeRange(tempXMin, tempYMin, tempXMax, tempYMax);
                    yMin = tempYMin * 0.8;
                    yMax = tempYMax * 1.2;
                }
                break;
            }
        }
    }
    
    _frameHist = new TH1D("frame", "", 100, xMin, xMax);
    _frameHist->SetMinimum(yMin);
    _frameHist->SetMaximum(yMax);
    _frameHist->SetDirectory(0);
}

void PlotMaker::SetupFrame() {
    if (!_frameHist) return;
    
    _frameHist->SetTitle("");
    _frameHist->SetStats(false);
    
    _frameHist->GetXaxis()->SetTitle(_mainXTitle);
    _frameHist->GetYaxis()->SetTitle(_mainYTitle);

    _frameHist->GetYaxis()->SetLabelFont(43);
    _frameHist->GetYaxis()->SetLabelSize(20);
    _frameHist->GetYaxis()->SetTitleFont(43);
    _frameHist->GetYaxis()->SetTitleSize(20);
    _frameHist->GetXaxis()->SetLabelFont(43);
    _frameHist->GetXaxis()->SetLabelSize(20);
    _frameHist->GetXaxis()->SetTitleFont(43);
    _frameHist->GetXaxis()->SetTitleSize(20);

    _frameHist->GetXaxis()->SetTickLength(0.03);
    _frameHist->GetYaxis()->SetTickLength(0.03);

    _frameHist->GetYaxis()->SetTitleOffset(2.0);
    _frameHist->GetXaxis()->SetTitleOffset(1.1);

    if (_hasXLimits) {
        _frameHist->GetXaxis()->SetRangeUser(_xMin, _xMax);
    }
    if (_hasYLimits) {
        _frameHist->SetMinimum(_yMin);
        _frameHist->SetMaximum(_yMax);
    }
}

void PlotMaker::CreateResidualFrame() {
    if (_residualFrame) {
        delete _residualFrame;
    }

    // Create empty hist with appropriate ranges
    double xMin = _hasXLimits ? _xMin : 0;
    double xMax = _hasXLimits ? _xMax : 10;
    double yMin = _hasYLimits ? _residualYMin : -10;
    double yMax = _hasYLimits ? _residualYMax : +10;

    // Eventually deduce range from objects
    if (!_hasXLimits || !_hasYLimits) {
        for (const auto& obj : _residualObjects) {
            if (TGraphErrors* graph = dynamic_cast<TGraphErrors*>(obj.graph)) {
                if (!_hasXLimits) {
                    double tempXMin, tempXMax, tempYMin, tempYMax;
                    graph->ComputeRange(tempXMin, tempYMin, tempXMax, tempYMax);
                    xMin = tempXMin;
                    xMax = tempXMax;
                }
                if (!_hasYLimits) {
                    double tempXMin, tempXMax, tempYMin, tempYMax;
                    graph->ComputeRange(tempXMin, tempYMin, tempXMax, tempYMax);
                    yMin = tempYMin;
                    yMax = tempYMax * 1.2;
                }
                break;
            }
        }
    }

    _residualFrame = new TH1D("frame", "", 100, xMin, xMax);
    _residualFrame->SetMinimum(yMin);
    _residualFrame->SetMaximum(yMax);
    _residualFrame->SetDirectory(0);

    _residualFrame->SetTitle("");
    _residualFrame->SetStats(false);
    _residualFrame->GetXaxis()->SetTitle(_mainXTitle);
    _residualFrame->GetYaxis()->SetTitle(_residualYTitle);

    _residualFrame->GetYaxis()->SetLabelFont(43);
    _residualFrame->GetYaxis()->SetLabelSize(20);
    _residualFrame->GetYaxis()->SetTitleFont(43);
    _residualFrame->GetYaxis()->SetTitleSize(20);
    _residualFrame->GetXaxis()->SetLabelFont(43);
    _residualFrame->GetXaxis()->SetLabelSize(20);
    _residualFrame->GetXaxis()->SetTitleFont(43);
    _residualFrame->GetXaxis()->SetTitleSize(20);

    _residualFrame->GetXaxis()->SetTickLength(0.05);
    _residualFrame->GetYaxis()->SetTickLength(0.03);

    _residualFrame->GetYaxis()->SetTitleOffset(1.4);
    _residualFrame->GetYaxis()->CenterTitle(true);
    _residualFrame->GetXaxis()->SetTitleOffset(1.1);
}

void PlotMaker::DrawWithResiduals() {
    if (!_canvas || _plotObjects.empty()) return;
    
    if (_hasResiduals) {
        DrawMainPlot();
        DrawResidualPlot();
    } else {
        // Fallback to normal Draw if no residuals are present
        Draw();
    }
}

void PlotMaker::DrawMainPlot() {
    
    TPad* mainPad = (TPad*)_canvas->FindObject("pad_0_1");
    if (!mainPad) return;
    
    mainPad->cd();

    if (_logX) mainPad->SetLogx();
    if (_logY) mainPad->SetLogy();

    // Create frame histogram
    CreateFrameHistogram();
    SetupFrame();
    _frameHist->GetXaxis()->SetLabelSize(0);
    _frameHist->GetXaxis()->SetTitle("");  
    TGaxis::SetMaxDigits(3);   
    _frameHist->Draw("AXIS");
    
    // Draw objects
    for (const auto& obj : _plotObjects) {
        TString options = obj.drawOptions;
        if (!options.Contains("same")) options += " same";
        obj.obj->Draw(options);
    }

    for (const auto& lineObj : _plotLines) {
        lineObj.line->Draw("same");
    }

    CreateLegend();
    if (_legend) {
        for (const auto& header : _customLegendHeaders) {
            _legend->AddEntry((TObject*)nullptr, header, "");
        }
        for (const auto& obj : _plotObjects) {
            if (!obj.label.IsNull()) {
                _legend->AddEntry(obj.obj, obj.label.Data(), obj.legendOptions.Data());
            }
        }
        _legend->Draw();
    }
    
    for (const auto& latex : _latexTexts) {
        if (!_latex) _latex = new TLatex();
        _latex->SetNDC();
        _latex->SetTextFont(43);
        _latex->SetTextSize(20);
        _latex->SetTextColor(latex.color);
        _latex->DrawLatex(latex.x, latex.y, latex.text);
    }
    
    mainPad->Update();
}

void PlotMaker::DrawResidualPlot() {
    
    TPad* residualPad = (TPad*)_canvas->FindObject("pad_0_0");
    if (!residualPad || _residualObjects.empty()) return;
    
    residualPad->cd();
    if (_logX) residualPad->SetLogx();

    // Create residuals frame
    CreateResidualFrame();
    _residualFrame->Draw("AXIS");

    // Draw residuals
    for (const auto& residual : _residualObjects) {
        residual.graph->Draw("PE same");
    }
    
    // Zero line
    TLine* zeroLine = new TLine(_xMin, 1, _xMax, 1);
    zeroLine->SetLineStyle(2);
    zeroLine->SetLineColor(kGray);
    zeroLine->Draw("same");
    
    residualPad->Update();
}

#endif // PLOTMAKER_HH
