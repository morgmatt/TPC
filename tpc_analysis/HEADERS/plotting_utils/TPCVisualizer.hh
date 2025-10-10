#ifndef TPCVISUALIZER_HH
#define TPCVISUALIZER_HH

#include "CommonPlotFunctions.hh"
#include "../service_headers.hh"

#include <TH2D.h>
#include <TCanvas.h>
#include <TPad.h>
#include <TLatex.h>
#include <TString.h>
#include <vector>
#include <string>
#include <map>

class TPCVisualizer {
public:
    
    enum class ViewType {
        XY = 0,    // Front view (x vs y)
        XZ = 1,    // Top view (x vs z/time)
        YZ = 2,    // Side view (y vs z/time)
        EMPTY = 3  // Empty pad
    };

    enum class FeatureType {
        MAX_AMPLITUDE = 0,  // Maximum amplitude
        MAX_TIME = 1,       // Maximum time
        INTEGRAL = 2,       // Pulse integral
        PAD_STATUS = 3,     // Pad status
        CLUSTER_ID = 4      // Cluster ID
    }; // other features may be added

private:
    TCanvas* _canvas = nullptr;
    TLatex* _latex = nullptr;
    
    // Layout configuration
    int _canvasWidth = 1050;
    int _canvasHeight = 900;
    
    // Subplot configuration (2x2 grid)
    ViewType _views[2][2] = {{ViewType::XY, ViewType::XZ}, 
                             {ViewType::YZ, ViewType::EMPTY}};
    FeatureType _features[2][2] = {{FeatureType::MAX_AMPLITUDE, FeatureType::MAX_AMPLITUDE},
                                   {FeatureType::MAX_AMPLITUDE, FeatureType::MAX_AMPLITUDE}};
    
    // Histograms for each subplot
    TH2D* _histograms[2][2] = {{nullptr, nullptr}, {nullptr, nullptr}};
    
    // Titles and labels
    std::string _mainTitle = "TPC Event Visualization";
    std::string _eventInfo = "";
    
    // Style settings
    bool _useCustomRange = false;
    double _zMin = 0.0;
    double _zMax = 4096.0;
    
    // Color palette
    int _colorPalette = 1; // Default ROOT palette
    
    // Grid settings
    bool _gridX = true;
    bool _gridY = true;
    Color_t _gridColor = kGray;
    Style_t _gridStyle = 2; // Dashed line
    Width_t _gridWidth = 1;

public:
    TPCVisualizer();
    ~TPCVisualizer();

    void SetViews(ViewType topLeft, ViewType topRight, ViewType bottomLeft, ViewType bottomRight);
    void SetFeatures(FeatureType topLeft, FeatureType topRight, FeatureType bottomLeft, FeatureType bottomRight);
    void SetSubplot(int row, int col, ViewType view, FeatureType feature);
    void SetCanvasSize(int width, int height);
    void SetMainTitle(const std::string& title);
    void SetColorRange(double zMin, double zMax);
    void ResetColorRange();
    void SetColorPalette(int palette);
    void SetGrid(bool gridX = true, bool gridY = true);
    void SetGridStyle(Color_t color = kGray, Style_t style = 2, Width_t width = 1);
    void AddText(const std::string& text, double x, double y, double size = 0.04, Color_t color = kBlack);

    void VisualizeEvent(DataReader& reader, int eventNumber = -1);
    void UpdateData(DataReader& reader);
    void Draw();
    void SavePlot(const char* filename);
    void Clear();
    
    
private:

    void Initialize();
    void CreateHistograms();
    void FillHistogram(int row, int col, DataReader& reader);
    void SetupHistogram(TH2D* hist, ViewType view, FeatureType feature);

    std::string GetAxisTitle(ViewType view, bool isXAxis);
    std::string GetFeatureTitle(FeatureType feature);
    std::string GetHistogramName(int row, int col, ViewType view, FeatureType feature);
    double GetFeatureValue(DataReader& reader, int pad, FeatureType feature);

    void SetupPadLayout();
    void DrawEventInfo();
    
    struct TextAnnotation {
        std::string text;
        double x, y, size;
        Color_t color;
    };
    
    std::vector<TextAnnotation> _textAnnotations;
};


TPCVisualizer::TPCVisualizer() {
    // Setup default: vista classica come ShowPlots
    SetViews(ViewType::XY, ViewType::XY, ViewType::XZ, ViewType::YZ);
    SetFeatures(FeatureType::MAX_AMPLITUDE, FeatureType::MAX_TIME,
                FeatureType::MAX_AMPLITUDE, FeatureType::MAX_AMPLITUDE);
    
    // Griglia abilitata di default
    _gridX = true;
    _gridY = true;
}

TPCVisualizer::~TPCVisualizer() {
    Clear();
}

void TPCVisualizer::SetViews(ViewType topLeft, ViewType topRight, ViewType bottomLeft, ViewType bottomRight) {
    _views[0][0] = topLeft;
    _views[0][1] = topRight;
    _views[1][0] = bottomLeft;
    _views[1][1] = bottomRight;
}

void TPCVisualizer::SetFeatures(FeatureType topLeft, FeatureType topRight, FeatureType bottomLeft, FeatureType bottomRight) {
    _features[0][0] = topLeft;
    _features[0][1] = topRight;
    _features[1][0] = bottomLeft;
    _features[1][1] = bottomRight;
}

void TPCVisualizer::SetSubplot(int row, int col, ViewType view, FeatureType feature) {
    if (row >= 0 && row < 2 && col >= 0 && col < 2) {
        _views[row][col] = view;
        _features[row][col] = feature;
    }
}

void TPCVisualizer::SetCanvasSize(int width, int height) {
    _canvasWidth = width;
    _canvasHeight = height;
}

void TPCVisualizer::SetMainTitle(const std::string& title) {
    _mainTitle = title;
}

void TPCVisualizer::SetColorRange(double zMin, double zMax) {
    _useCustomRange = true;
    _zMin = zMin;
    _zMax = zMax;
}

void TPCVisualizer::ResetColorRange() {
    _useCustomRange = false;
}

void TPCVisualizer::SetColorPalette(int palette) {
    _colorPalette = palette;
    gStyle->SetPalette(palette);
}

void TPCVisualizer::SetGrid(bool gridX, bool gridY) {
    _gridX = gridX;
    _gridY = gridY;
}

void TPCVisualizer::SetGridStyle(Color_t color, Style_t style, Width_t width) {
    _gridColor = color;
    _gridStyle = style;
    _gridWidth = width;
}

void TPCVisualizer::AddText(const std::string& text, double x, double y, 
                           double size, Color_t color) {
    _textAnnotations.push_back({text, x, y, size, color});
}

void TPCVisualizer::Initialize() {
    if (_canvas) delete _canvas;
    _canvas = new TCanvas("TPCVis", _mainTitle.c_str(), _canvasWidth, _canvasHeight);
    _canvas->SetFillStyle(4000);

    _canvas->Divide(2, 2, 0.01, 0.01);
    
    if (_latex) delete _latex;
    _latex = new TLatex();
    _latex->SetNDC();
    _latex->SetTextFont(43);
    _latex->SetTextSize(16);
}

void TPCVisualizer::CreateHistograms() {

    // Clear existing histograms
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            if (_histograms[i][j]) {
                delete _histograms[i][j];
                _histograms[i][j] = nullptr;
            }
        }
    }
    
    // Generate new histograms based on current layout
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            ViewType view = _views[i][j];
            FeatureType feature = _features[i][j];
            
            if (view == ViewType::EMPTY) continue;
            
            std::string name = GetHistogramName(i, j, view, feature);
            std::string title = GetFeatureTitle(feature) + " - " + 
                               (view == ViewType::XY ? "XY view" :
                                view == ViewType::XZ ? "XZ view" : "YZ view");
            
            TH2D* hist = nullptr;
            
            switch (view) {
                case ViewType::XY:
                    hist = new TH2D(name.c_str(), title.c_str(), 
                                   NPAD_X, 0, NPAD_X, NPAD_Y, 0, NPAD_Y);
                    break;
                case ViewType::XZ:
                    hist = new TH2D(name.c_str(), title.c_str(),
                                   NPAD_X, 0, NPAD_X, SAMPLES, 0, SAMPLES);
                    break;
                case ViewType::YZ:
                    hist = new TH2D(name.c_str(), title.c_str(),
                                   SAMPLES, 0, SAMPLES, NPAD_Y, 0, NPAD_Y);
                    break;
                default:
                    continue;
            }
            
            if (hist) {
                SetupHistogram(hist, view, feature);
                _histograms[i][j] = hist;
            }
        }
    }
}

void TPCVisualizer::SetupHistogram(TH2D* hist, ViewType view, FeatureType feature) {
    if (!hist) return;
    
    hist->SetDirectory(nullptr);
    hist->SetStats(false);
    
    std::string xTitle = GetAxisTitle(view, true);
    std::string yTitle = GetAxisTitle(view, false);
    
    hist->GetXaxis()->SetTitle(xTitle.c_str());
    hist->GetYaxis()->SetTitle(yTitle.c_str());
    hist->SetTitleSize(20);
    hist->SetTitleOffset(1.0);
    
    // Style
    hist->GetXaxis()->SetLabelFont(43);
    hist->GetXaxis()->SetLabelSize(16);
    hist->GetXaxis()->SetTitleFont(43);
    hist->GetXaxis()->SetTitleSize(16);
    hist->GetXaxis()->SetTitleOffset(1.1);
    hist->GetXaxis()->SetLabelOffset(0.01);
    
    hist->GetYaxis()->SetLabelFont(43);
    hist->GetYaxis()->SetLabelSize(16); 
    hist->GetYaxis()->SetTitleFont(43);
    hist->GetYaxis()->SetTitleSize(16);
    hist->GetYaxis()->SetTitleOffset(1.6);
    hist->GetYaxis()->SetLabelOffset(0.01);

    switch (feature) {
        case FeatureType::MAX_AMPLITUDE:
            hist->SetMinimum(0);
            hist->SetMaximum(4096);
            break;
        case FeatureType::MAX_TIME:
            hist->SetMinimum(0);
            hist->SetMaximum(512);
            break;
        case FeatureType::CLUSTER_ID:
            hist->SetMinimum(-2);
            hist->SetMaximum(18);
            break;
        default:
            if (_useCustomRange) {
                hist->SetMinimum(_zMin);
                hist->SetMaximum(_zMax);
            }
            break;
    }
    
}

void TPCVisualizer::VisualizeEvent(DataReader& reader, int eventNumber) {

    if (eventNumber >= 0) {
        if (!reader.getEvent(eventNumber)) {
            std::cerr << "Error: Could not load event " << eventNumber << std::endl;
            return;
        }
        _eventInfo = "Event " + std::to_string(eventNumber);
    } else {
        _eventInfo = "Current Event";
    }
    
    Initialize();

    CreateHistograms();

    UpdateData(reader);

    Draw();
}

void TPCVisualizer::UpdateData(DataReader& reader) {
    // Fill all histograms with current data
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            if (_histograms[i][j]) {
                _histograms[i][j]->Reset(); // Clear previous data
                FillHistogram(i, j, reader);
            }
        }
    }
}

void TPCVisualizer::FillHistogram(int row, int col, DataReader& reader) {
    TH2D* hist = _histograms[row][col];
    if (!hist) return;
    
    ViewType view = _views[row][col];
    FeatureType feature = _features[row][col];
    
    const auto& maxT = reader.getTimeMax(); // Needed for XZ and YZ views

    // Loop over all pads
    for (int padFlat = 0; padFlat < PADS; padFlat++) {
        double value = GetFeatureValue(reader, padFlat, feature);
        
        // Coordinates
        int padX = XFrompad(padFlat);
        int padY = YFrompad(padFlat);
        double timePos = maxT[padFlat];

        // Choose coordinates based on view
        double x, y;
        switch (view) {
            case ViewType::XY:
                x = padX;
                y = padY;
                break;
            case ViewType::XZ:
                x = padX;
                y = timePos;
                break;
            case ViewType::YZ:
                x = timePos;
                y = padY;
                break;
            default:
                continue;
        }

        // Fill histogram (use SetBinContent for XY, Fill for temporal projections)
        hist->SetBinContent(x + 1, y + 1, value);
        //if (std::abs(value) < 1.e-5 && feature == FeatureType::CLUSTER_ID){
        //    hist->SetBinContent(x + 1, y + 1, std::numeric_limits<double>::quiet_NaN());
        //}

    }
}

void TPCVisualizer::Draw() {
    if (!_canvas) return;
    
    gStyle->SetOptStat(0);
    TGaxis::SetMaxDigits(3);

    
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            int padIndex = i * 2 + j + 1; // ROOT pad numbering starts from 1
            _canvas->cd(padIndex);
            
            if (_histograms[i][j]) {
                _histograms[i][j]->Draw("COLZ");
                
                // Configura griglia se abilitata
                TPad* pad = (TPad*)gPad;
                if (pad) {
                    pad->SetGridx(_gridX);
                    pad->SetGridy(_gridY);

                    if (_gridX || _gridY) {
                        pad->SetGrid(_gridX, _gridY);
                        gStyle->SetGridColor(_gridColor);
                        gStyle->SetGridStyle(_gridStyle);
                        gStyle->SetGridWidth(_gridWidth);
                    }
                    pad->SetRightMargin(0.15);
                }
            }
        }
    }
    
    _canvas->cd();
    DrawEventInfo();
    for (const auto& text : _textAnnotations) {
        _latex->SetTextColor(text.color);
        _latex->SetTextSize(text.size * 20); // Convert to font size
        _latex->DrawLatex(text.x, text.y, text.text.c_str());
    }
    
    _canvas->Update();
    _canvas->Draw();
}

void TPCVisualizer::DrawEventInfo() {
    if (!_eventInfo.empty() && _latex) {
        _latex->SetTextAlign(13); // Top-left alignment
        _latex->SetTextColor(kBlack);
        _latex->SetTextSize(18);
        _latex->DrawLatex(0.02, 0.98, _eventInfo.c_str());
    }
}

void TPCVisualizer::SavePlot(const char* filename) {
    if (_canvas) {
        _canvas->SaveAs(filename);
    }
}

void TPCVisualizer::Clear() {
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            if (_histograms[i][j]) {
                delete _histograms[i][j];
                _histograms[i][j] = nullptr;
            }
        }
    }

    if (_canvas) {
        delete _canvas;
        _canvas = nullptr;
    }
    
    if (_latex) {
        delete _latex;
        _latex = nullptr;
    }

    _textAnnotations.clear();

    _eventInfo.clear();
    _useCustomRange = false;
}

double TPCVisualizer::GetFeatureValue(DataReader& reader, int pad, FeatureType feature) {
    const auto& maxA = reader.getAmplitudeMax();
    const auto& maxT = reader.getTimeMax();
    const auto& padStatus = reader.getPadStatus();
    
    switch (feature) {
        case FeatureType::MAX_AMPLITUDE:
            return maxA[pad];
        case FeatureType::MAX_TIME:
            return maxT[pad];
        case FeatureType::PAD_STATUS:
            return static_cast<double>(padStatus[pad]);
        case FeatureType::INTEGRAL:
            try {
                const auto& integrals = reader.getIntegrals();
                return integrals[pad];
            } catch (...) {
                return 0.0; // Tree doesn't have integrals
            }
        case FeatureType::CLUSTER_ID:
            try {
                const auto& clusters = reader.getClusters();
                return static_cast<double>(clusters[pad]);
            } catch (...) {
                return -1.0; // Tree doesn't have clusters
            }
        default:
            return 0.0;
    }
}



std::string TPCVisualizer::GetAxisTitle(ViewType view, bool isXAxis) {
    switch (view) {
        case ViewType::XY:
            return isXAxis ? "Pad X" : "Pad Y";
        case ViewType::XZ:
            return isXAxis ? "Pad X" : "Time [samples]";
        case ViewType::YZ:
            return isXAxis ? "Time [samples]" : "Pad Y";
        default:
            return "";
    }
}

std::string TPCVisualizer::GetFeatureTitle(FeatureType feature) {
    switch (feature) {
        case FeatureType::MAX_AMPLITUDE: return "Max Amplitude";
        case FeatureType::MAX_TIME: return "Max Time";
        case FeatureType::INTEGRAL: return "Integral";
        case FeatureType::PAD_STATUS: return "Pad Status";
        case FeatureType::CLUSTER_ID: return "Cluster ID";
        default: return "Unknown";
    }
}

std::string TPCVisualizer::GetHistogramName(int row, int col, ViewType view, FeatureType feature) {
    std::string viewStr = (view == ViewType::XY ? "XY" : 
                          view == ViewType::XZ ? "XZ" : "YZ");
    std::string featureStr = std::to_string(static_cast<int>(feature));
    return "h_" + std::to_string(row) + "_" + std::to_string(col) + "_" + 
           viewStr + "_" + featureStr;
}

#endif // TPCVISUALIZER_HH