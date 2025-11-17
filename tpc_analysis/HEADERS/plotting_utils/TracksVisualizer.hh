#ifndef TRACKSVISUALIZER_HH
#define TRACKSVISUALIZER_HH

#include "CommonPlotFunctions.hh"
#include "../service_headers.hh"

#include <TH2D.h>
#include <TH3D.h>
#include <TH1D.h>
#include <TCanvas.h>
#include <TPad.h>
#include <TLatex.h>
#include <TPaveText.h>
#include <TGraph2D.h>
#include <TGraphErrors.h>
#include <TF1.h>
#include <TLegend.h>
#include <TPolyLine3D.h>
#include <TView3D.h>
#include <TString.h>
#include <TTree.h>
#include <TFile.h>
#include <vector>
#include <string>
#include <map>

struct TrackInfo {
    // Track data from TTree
    std::vector<double> x, y, z;        // Hit coordinates
    std::vector<double> ex, ey, ez;     // Hit errors
    double slope, err_slope;
    double intercept, err_intercept;
    double chi2;
    double charge;
    int eventID;
    
    // Visualization settings
    Color_t color;
    int clusterId;  // Optional, for identification
    
    // Calculated properties
    int nHits;
    int ndf;
    std::vector<double> residuals;
    std::vector<double> residualPositions;
    
    TrackInfo() : slope(0), err_slope(0), intercept(0), err_intercept(0), 
                 chi2(0), charge(0), eventID(-1), color(kBlack), clusterId(-1), 
                 nHits(0), ndf(0) {}
};

class TracksVisualizer {
private:
    TCanvas* _canvas = nullptr;
    TLatex* _latex = nullptr;
    TLegend* _legend = nullptr;
    
    // Layout configuration  
    int _canvasWidth = 1200;
    int _canvasHeight = 900;
    
    // Histogram containers (2x2 layout)
    TH2D* _topLeftFrame = nullptr;     // pad 1 - XY view with all tracks
    TH3D* _topRightFrame = nullptr;    // pad 2 - 3D view frame
    TH2D* _bottomLeftFrame = nullptr;  // pad 3 - XZ or YZ view
    // pad 4 used for parameters/info
    
    // Track data container
    std::vector<TrackInfo> _tracks;
    int _selectedTrackIndex = 0;
    bool _fitMode = false; // false = vertical tracks, true = horizontal tracks
    
    // Background data (optional, for context)
    TH2D* _backgroundHist = nullptr;
    bool _showBackground = true;
    
    // 3D visualization objects
    std::vector<TGraphErrors*> _trackGraphs2D;
    std::vector<TPolyLine3D*> _trackLines3D;
    std::vector<TGraph2D*> _hitGraphs3D;
    std::vector<TF1*> _fitFunctions;
    
    // Event info
    std::string _eventInfo = "";
    int _eventNumber = -1;
    
    // Style settings
    std::vector<Color_t> _trackColors = {kRed, kBlue, kGreen+2, kMagenta, kCyan+1, kOrange+1, kYellow+2, kViolet, kSpring+2, kAzure+2};
    bool _showFitUncertainty = true;
    bool _showResidualStats = true;

public:
    TracksVisualizer();
    ~TracksVisualizer();

    // Configuration methods
    void SetCanvasSize(int width, int height);
    void SetFitMode(bool mode); // false = vertical, true = horizontal
    void SetSelectedTrack(int trackIndex);
    void SetShowFitUncertainty(bool show) { _showFitUncertainty = show; }
    void SetShowResidualStats(bool show) { _showResidualStats = show; }
    void SetShowBackground(bool show) { _showBackground = show; }
    void SetEventInfo(const std::string& info) { _eventInfo = info; }
    void SetEventNumber(int eventNum) { _eventNumber = eventNum; }
    
    // Track data management
    void AddTrack(const TrackInfo& track);
    void ClearTracks();
    
    // Background context (optional)
    void SetBackgroundData(DataReader& reader);
    void SetBackgroundHist(TH2D* hist);
    
    // Main visualization methods  
    void Initialize();
    void CreateFrameHistograms();
    // Backward-compat wrapper (some callers may use CreateHistograms)
    void CreateHistograms() { CreateFrameHistograms(); }
    void Draw();
    void SavePlot(const char* filename);
    void Clear();
    
    // Track access
    int GetNumberOfTracks() const { return _tracks.size(); }
    const TrackInfo& GetTrack(int index) const { return _tracks[index]; }
    void PrintTrackSummary() const;

private:
    // Visualization methods
    void DrawXYView();
    void Draw3DTracks();
    void DrawYZView();
    void DrawParametersInfo();
    
    // Utility methods
    Color_t GetTrackColor(int trackIndex);
    void SetupCanvas();
    std::string GetFitQualityString(const TrackInfo& track);
    std::string GetTrackParametersString(const TrackInfo& track);
};

// Implementation
TracksVisualizer::TracksVisualizer() {
    _selectedTrackIndex = 0;
    _fitMode = false; // Default to vertical tracks
}

TracksVisualizer::~TracksVisualizer() {
    Clear();
}

void TracksVisualizer::SetCanvasSize(int width, int height) {
    _canvasWidth = width;
    _canvasHeight = height;
}

void TracksVisualizer::SetFitMode(bool mode) {
    _fitMode = mode;
}

void TracksVisualizer::SetSelectedTrack(int trackIndex) {
    if (trackIndex >= 0 && trackIndex < static_cast<int>(_tracks.size())) {
        _selectedTrackIndex = trackIndex;
    }
}

void TracksVisualizer::Initialize() {
    if (_canvas) delete _canvas;
    _canvas = new TCanvas("TracksVis", "Track Visualization", _canvasWidth, _canvasHeight);
    _canvas->SetFillStyle(4000);
    
    SetupCanvas();
    
    if (_latex) delete _latex;
    _latex = new TLatex();
    _latex->SetNDC();
    _latex->SetTextFont(43);
    _latex->SetTextSize(16);
    
    if (_legend) delete _legend;
    _legend = new TLegend(0.02, 0.70, 0.98, 0.98);
    _legend->SetFillStyle(0);
    _legend->SetBorderSize(0);
    _legend->SetTextFont(43);
    _legend->SetTextSize(12);
}


void TracksVisualizer::SetupCanvas() {
    if (!_canvas) return;
    // Simple 2x2 division; ROOT pads are numbered 1..4 left-to-right, top-to-bottom
    _canvas->Divide(2, 2, 0.01, 0.01);

    // Optional: adjust margins per pad for readability
    // Pad 1: XY view
    _canvas->cd(1);
    gPad->SetLeftMargin(0.12);
    gPad->SetRightMargin(0.05);
    gPad->SetBottomMargin(0.10);
    gPad->SetTopMargin(0.08);

    // Pad 2: 3D view
    _canvas->cd(2);
    gPad->SetLeftMargin(0.10);
    gPad->SetRightMargin(0.05);
    gPad->SetBottomMargin(0.10);
    gPad->SetTopMargin(0.08);

    // Pad 3: XZ/YZ view
    _canvas->cd(3);
    gPad->SetLeftMargin(0.12);
    gPad->SetRightMargin(0.05);
    gPad->SetBottomMargin(0.10);
    gPad->SetTopMargin(0.08);

    // Pad 4: Parameters/info
    _canvas->cd(4);
    gPad->SetLeftMargin(0.08);
    gPad->SetRightMargin(0.02);
    gPad->SetBottomMargin(0.08);
    gPad->SetTopMargin(0.05);
}


void TracksVisualizer::CreateFrameHistograms() {
    if (_topLeftFrame) { delete _topLeftFrame; _topLeftFrame = nullptr; }
    if (_topRightFrame) { delete _topRightFrame; _topRightFrame = nullptr; }
    if (_bottomLeftFrame) { delete _bottomLeftFrame; _bottomLeftFrame = nullptr; }
    
    // XY View histogram (top-left: [0,1])
    _topLeftFrame = new TH2D("frame_topLeft", "XY View - All Tracks", NPAD_X, 0, NPAD_X, NPAD_Y, 0, NPAD_Y);
    _topLeftFrame->SetDirectory(nullptr);
    _topLeftFrame->GetXaxis()->SetTitle("X [cm]");
    _topLeftFrame->GetYaxis()->SetTitle("Y [cm]");
    _topLeftFrame->GetXaxis()->SetTitleFont(43);
    _topLeftFrame->GetXaxis()->SetTitleSize(20);
    _topLeftFrame->GetXaxis()->SetLabelFont(43);
    _topLeftFrame->GetXaxis()->SetLabelSize(20);
    _topLeftFrame->GetYaxis()->SetTitleFont(43);
    _topLeftFrame->GetYaxis()->SetTitleSize(20);
    _topLeftFrame->GetYaxis()->SetLabelFont(43);
    _topLeftFrame->GetYaxis()->SetLabelSize(20);

    _topLeftFrame->SetStats(false);
    
    // 3D frame histogram (top-right: [1,1]) 
    _topRightFrame = new TH3D("frame_topRight", "3D TPC Track View", 100, 0, NPAD_X, 100, 0, NPAD_Y, 100, 0, 22);
    _topRightFrame->SetDirectory(nullptr);
    _topRightFrame->GetXaxis()->SetTitle("Z [cm]");
    _topRightFrame->GetYaxis()->SetTitle("X [cm]");
    _topRightFrame->GetZaxis()->SetTitle("Y [cm]");
    _topRightFrame->GetXaxis()->SetTitleFont(43);
    _topRightFrame->GetXaxis()->SetTitleSize(20);
    _topRightFrame->GetXaxis()->SetLabelFont(43);
    _topRightFrame->GetXaxis()->SetLabelSize(20);
    _topRightFrame->GetYaxis()->SetTitleFont(43);
    _topRightFrame->GetYaxis()->SetTitleSize(20);
    _topRightFrame->GetYaxis()->SetLabelFont(43);
    _topRightFrame->GetYaxis()->SetLabelSize(20);
    _topRightFrame->GetZaxis()->SetTitleFont(43);
    _topRightFrame->GetZaxis()->SetTitleSize(20);
    _topRightFrame->GetZaxis()->SetLabelFont(43);
    _topRightFrame->GetZaxis()->SetLabelSize(20);
    //_topRightFrame->GetYaxis()->SetLimits(36, 0);
    _topRightFrame->SetStats(false);
    
    // YZ / XZ view (bottom-left: [0,0])
    TH2D* yzView = new TH2D("frame_bottomLeft_YZ", "YZ View", NPAD_Y, 0, NPAD_Y, 22, 0, 22);
    TH2D* xzView = new TH2D("frame_bottomLeft_XZ", "XZ View", NPAD_X, 0, NPAD_X, 22, 0, 22);
    if (_fitMode) {
        _bottomLeftFrame = yzView;
    } else {
        _bottomLeftFrame = xzView;
    }
    _bottomLeftFrame->SetDirectory(nullptr);
    _bottomLeftFrame->GetXaxis()->SetTitle(_fitMode ? "Y [cm]" : "X [cm]");
    _bottomLeftFrame->GetYaxis()->SetTitle("Z [cm]");
    _bottomLeftFrame->GetXaxis()->SetTitleFont(43);
    _bottomLeftFrame->GetXaxis()->SetTitleSize(20);
    _bottomLeftFrame->GetXaxis()->SetLabelFont(43);
    _bottomLeftFrame->GetXaxis()->SetLabelSize(20);
    _bottomLeftFrame->GetYaxis()->SetTitleFont(43);
    _bottomLeftFrame->GetYaxis()->SetTitleSize(20);
    _bottomLeftFrame->GetYaxis()->SetLabelFont(43);
    _bottomLeftFrame->GetYaxis()->SetLabelSize(20);
    _bottomLeftFrame->SetStats(false);
    delete ( _fitMode ? xzView : yzView );
}

void TracksVisualizer::AddTrack(const TrackInfo& track) {
    TrackInfo newTrack = track;
    newTrack.color = GetTrackColor(_tracks.size());
    newTrack.nHits = newTrack.x.size();
    newTrack.ndf = newTrack.nHits - 2;
    
    _tracks.push_back(newTrack);
    
    // Update selected track index if this is the first track
    if (_tracks.size() == 1) {
        _selectedTrackIndex = 0;
    }
}

void TracksVisualizer::ClearTracks() {
    _tracks.clear();
    _selectedTrackIndex = -1;
}


void TracksVisualizer::Draw() {
    if (!_canvas) return;
    
    gStyle->SetOptStat(0);
    gStyle->SetGridColor(kBlack);
    gStyle->SetGridStyle(3);
    gStyle->SetGridWidth(1);
    
    // Pad 1: XY view
    _canvas->cd(1);
    DrawXYView();
    gPad->SetGridx(1);
    gPad->SetGridy(1);
    
    // Pad 2: 3D tracks
    _canvas->cd(2);
    Draw3DTracks();
    gPad->SetGridx(1);
    gPad->SetGridy(1);
    gPad->Modified();
    gPad->Update();
    
    // Pad 3: XZ/YZ view
    _canvas->cd(3);
    DrawYZView();
    gPad->SetGridx(1);
    gPad->SetGridy(1);
    
    // Pad 4: Parameters/info
    _canvas->cd(4);
    DrawParametersInfo();
    
    _canvas->cd();
    _canvas->Update();
}

void TracksVisualizer::DrawXYView() {
    if (!_topLeftFrame) return;
    if (_tracks.empty()) {
        _topLeftFrame->SetTitle("No Tracks Available");
        _topLeftFrame->Draw();
        return;
    }

    _topLeftFrame->Draw("AXIS");
    
    for (size_t i = 0; i < _tracks.size(); ++i) {
        const auto& track = _tracks[i];
        
        TGraphErrors* gr = new TGraphErrors(track.x.size(), &track.x[0], &track.y[0], &track.ex[0], &track.ey[0]);

        gr->SetMarkerStyle(20);
        gr->SetMarkerColor(track.color);
        gr->SetLineColor(track.color);
        gr->SetMarkerSize(0.5);
        
        gr->Draw("PE SAME");
        
        // Draw fit line
        double xmin = *std::min_element(track.x.begin(), track.x.end());
        double xmax = *std::max_element(track.x.begin(), track.x.end());
        double ymin = *std::min_element(track.y.begin(), track.y.end());
        double ymax = *std::max_element(track.y.begin(), track.y.end());
        
        TF1* f = new TF1(Form("fit_%zu", i), "[0]*x+[1]", xmin, xmax);
        if (!_fitMode) { // Vertical: x = slope*y + intercept
            f->SetParameters(1/track.slope, -(track.intercept/track.slope));
        } else { // Horizontal: y = slope*x + intercept
            f->SetParameters(track.slope, track.intercept);
        }
        f->SetLineColor(track.color);
        f->SetLineStyle(2);
        f->SetLineWidth(1);
        f->Draw("L SAME");
    }
}

void TracksVisualizer::Draw3DTracks() {
    if (_tracks.empty()) return;

    _topRightFrame->Draw("LEGO");


    for (size_t i = 0; i < _tracks.size(); ++i) {
        const auto& track = _tracks[i];
        
        // Create 3D polylines for tracks
        TPolyLine3D* line = new TPolyLine3D(track.nHits);
        for (size_t j = 0; j < track.x.size(); ++j) {
            line->SetPoint(j, track.x[j], track.y[j], track.z[j]);
        }
        line->SetLineColor(track.color);
        line->SetLineWidth(1);
        line->Draw("SAME");
        
        // Add markers for individual hits
        TPolyMarker3D* markers = new TPolyMarker3D(track.nHits);
        for (size_t j = 0; j < track.x.size(); ++j) {
            markers->SetPoint(j, track.x[j], track.y[j], track.z[j]);
        }
        markers->SetMarkerStyle(20);
        markers->SetMarkerColor(track.color);
        markers->SetMarkerSize(0.75);
        markers->Draw("SAME");
    }
    
    gPad->Modified();
    gPad->Update();
}

void TracksVisualizer::DrawYZView() {
    if (!_bottomLeftFrame) return;
    if (_tracks.empty()) {
        _bottomLeftFrame->SetTitle("No Tracks Available");
        _bottomLeftFrame->Draw();
        return;
    }

    _bottomLeftFrame->Draw("AXIS");
    
    for (size_t i = 0; i < _tracks.size(); ++i) {
        const auto& track = _tracks[i];
        TGraphErrors* gr = nullptr;
        if (_fitMode) {
            gr = new TGraphErrors(track.x.size(), &track.y[0], &track.z[0], &track.ey[0], &track.ez[0]);
        } else {
            gr = new TGraphErrors(track.x.size(), &track.x[0], &track.z[0], &track.ex[0], &track.ez[0]);
        }
        gr->SetMarkerStyle(20);
        gr->SetMarkerColor(track.color);
        gr->SetLineColor(track.color);
        gr->SetMarkerSize(0.5);
        
        gr->Draw("PE SAME");
    }
}

void TracksVisualizer::DrawParametersInfo() {
    // Clear pad and draw a nice TPaveText summary
    gPad->Clear();

    TPaveText* box = new TPaveText(0.05, 0.05, 0.95, 0.95, "NDC");
    box->SetFillColor(0);
    box->SetFillStyle(0);
    box->SetBorderSize(1);
    box->SetTextFont(43);
    box->SetTextSize(16);

    box->AddText("Track Parameters");
    box->AddLine(0,0,1,0);

    if (_tracks.empty()) {
        box->AddText("No tracks found");
        box->Draw();
        return;
    }

    box->AddText(Form("Total Tracks: %d", (int)_tracks.size()));

    if (_selectedTrackIndex >= 0 && _selectedTrackIndex < static_cast<int>(_tracks.size())) {
        const auto& track = _tracks[_selectedTrackIndex];

        box->AddText(Form("Selected Track: %d", _selectedTrackIndex));
        box->AddText(Form("Event ID: %d", track.eventID));
        box->AddText(Form("Hits: %d", track.nHits));
        box->AddText(Form("Charge: %.1f", track.charge));
        box->AddLine(0,0,1,0);
        box->AddText("Fit Parameters:");
        box->AddText(Form("  Slope: %.4f ± %.4f", track.slope, track.err_slope));
        box->AddText(Form("  Intercept: %.3f ± %.3f", track.intercept, track.err_intercept));
        box->AddText(Form("  χ²/ndf: %.2f/%d = %.3f", track.chi2, track.ndf, track.ndf > 0 ? track.chi2/track.ndf : 0.0));

        // Quality assessment
        double chi2_ndf = (track.ndf > 0) ? track.chi2 / track.ndf : 0.0;
        std::string quality = chi2_ndf > 5.0 ? "Poor" : (chi2_ndf > 2.0 ? "Fair" : "Good");
        box->AddText(Form("Fit Quality: %s", quality.c_str()));
    }

    box->Draw();
}

Color_t TracksVisualizer::GetTrackColor(int trackIndex) {
    return _trackColors[trackIndex % _trackColors.size()];
}

void TracksVisualizer::SavePlot(const char* filename) {
    if (_canvas) {
        _canvas->SaveAs(filename);
    }
}

void TracksVisualizer::PrintTrackSummary() const {
    std::cout << "\n=== TRACK SUMMARY ===" << std::endl;
    std::cout << "Total tracks found: " << _tracks.size() << std::endl;
    
    for (size_t i = 0; i < _tracks.size(); ++i) {
        const auto& track = _tracks[i];
        std::cout << Form("Track %zu: Event %d, %d hits, χ²/ndf = %.2f/%d", 
                         i, track.eventID, track.nHits, track.chi2, track.ndf) << std::endl;
    }
}

void TracksVisualizer::Clear() {
    // Clear track visualization objects
    for (auto* gr : _trackGraphs2D) delete gr;
    for (auto* line : _trackLines3D) delete line;
    for (auto* gr3d : _hitGraphs3D) delete gr3d;
    for (auto* f : _fitFunctions) delete f;
    
    _trackGraphs2D.clear();
    _trackLines3D.clear();
    _hitGraphs3D.clear();
    _fitFunctions.clear();
    
    // Clear track data
    _tracks.clear();
    _selectedTrackIndex = -1;
}

#endif // TRACKSVISUALIZER_HH
