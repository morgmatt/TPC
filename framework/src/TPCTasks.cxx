#include "TPCTasks.hh"
#include "TPCObjects.hh"
#include <iostream>

// ===================================================================
// HitFinderTask implementation
// ===================================================================

void HitFinderTask::configure() {
    _logger.info("Configuring HitFinderTask");
    _logger.info("Amplitude threshold: " + std::to_string(_amplitudeThreshold));
    _logger.info("Time window: [" + std::to_string(_timeWindowMin) + ", " + std::to_string(_timeWindowMax) + "]");
    _isConfigured = true;
}

void HitFinderTask::process(std::shared_ptr<TPCEvent> event) {
    if (!_isConfigured) {
        _logger.error("HitFinderTask not configured!");
        return;
    }
    
    _logger.debug("Processing event " + std::to_string(event->getEventNumber()) + " for hit finding");
    
    // This is a placeholder implementation
    // In the real implementation, you would:
    // 1. Read raw waveform data
    // 2. Apply threshold cuts
    // 3. Find peaks in waveforms
    // 4. Create TPCHit objects
    // 5. Add hits to the event
    
    _logger.debug("HitFinder: Found " + std::to_string(event->getNHits()) + " hits");
}

// ===================================================================
// ClusteringTask implementation
// ===================================================================

void ClusteringTask::configure() {
    _logger.info("Configuring ClusteringTask");
    _logger.info("Algorithm: " + std::to_string(static_cast<int>(_algorithm)));
    _logger.info("DBSCAN parameters: eps=" + std::to_string(_eps) + ", minPts=" + std::to_string(_minPts));
    _isConfigured = true;
}

void ClusteringTask::process(std::shared_ptr<TPCEvent> event) {
    if (!_isConfigured) {
        _logger.error("ClusteringTask not configured!");
        return;
    }
    
    _logger.debug("Processing event " + std::to_string(event->getEventNumber()) + " for clustering");
    
    // This is a placeholder implementation
    // In the real implementation, you would:
    // 1. Apply chosen clustering algorithm (DBSCAN, etc.)
    // 2. Group hits into clusters
    // 3. Calculate cluster properties
    // 4. Create TPCCluster objects
    // 5. Add clusters to the event
    
    _logger.debug("Clustering: Found " + std::to_string(event->getNClusters()) + " clusters");
}

// ===================================================================
// TrackReconstructionTask implementation
// ===================================================================

void TrackReconstructionTask::configure() {
    _logger.info("Configuring TrackReconstructionTask");
    _logger.info("Fitting algorithm: " + std::to_string(static_cast<int>(_algorithm)));
    _logger.info("Max residual: " + std::to_string(_maxResidual));
    _logger.info("Min clusters: " + std::to_string(_minClusters));
    _isConfigured = true;
}

void TrackReconstructionTask::process(std::shared_ptr<TPCEvent> event) {
    if (!_isConfigured) {
        _logger.error("TrackReconstructionTask not configured!");
        return;
    }
    
    _logger.debug("Processing event " + std::to_string(event->getEventNumber()) + " for track reconstruction");
    
    // This is a placeholder implementation
    // In the real implementation, you would:
    // 1. Apply chosen fitting algorithm (RANSAC, Kalman, etc.)
    // 2. Fit tracks to clusters
    // 3. Calculate track parameters
    // 4. Create TPCTrack objects
    // 5. Add tracks to the event
    
    _logger.debug("TrackReconstruction: Found " + std::to_string(event->getNTracks()) + " tracks");
}

// ===================================================================
// EventClassificationTask implementation
// ===================================================================

void EventClassificationTask::configure() {
    _logger.info("Configuring EventClassificationTask");
    _logger.info("Min tracks for muon: " + std::to_string(_criteria.minTracksForMuon));
    _logger.info("Min track length for muon: " + std::to_string(_criteria.minTrackLengthForMuon));
    _isConfigured = true;
}

void EventClassificationTask::process(std::shared_ptr<TPCEvent> event) {
    if (!_isConfigured) {
        _logger.error("EventClassificationTask not configured!");
        return;
    }
    
    _logger.debug("Processing event " + std::to_string(event->getEventNumber()) + " for classification");
    
    // Simple classification logic
    auto tracks = event->getTracks();
    
    if (tracks.empty()) {
        if (event->getNClusters() > 0) {
            event->setEventType(EventType::AlphaOnly);
        } else {
            event->setEventType(EventType::NoiseOnly);
        }
    } else if (tracks.size() == 1) {
        auto track = tracks[0];
        if (track->getLength() > _criteria.minTrackLengthForMuon) {
            event->setEventType(EventType::TrackSimple);
            track->setType(TPCTrack::TrackType::Muon);
        }
    } else {
        event->setEventType(EventType::TrackMultiple);
    }
    
    _logger.debug("EventClassification: Classified as type " + std::to_string(static_cast<int>(event->getEventType())));
}

// ===================================================================
// DriftVelocityTask implementation
// ===================================================================

void DriftVelocityTask::configure() {
    _logger.info("Configuring DriftVelocityTask");
    _logger.info("Output file: " + _outputFile);
    
    // Create histograms
    _hDriftTime = new TH1D("ht_drift", "Drift Time;Time [ns];Counts", SAMPLES, 0, SAMPLES*SAMPLING_TIME);
    _hAnodeTime = new TH1D("ht_anode", "Anode Time;Time [ns];Counts", SAMPLES, 0, SAMPLES*SAMPLING_TIME);
    _hCathodeTime = new TH1D("ht_cathode", "Cathode Time;Time [ns];Counts", SAMPLES, 0, SAMPLES*SAMPLING_TIME);
    
    _hDriftTime->SetDirectory(nullptr);
    _hAnodeTime->SetDirectory(nullptr);
    _hCathodeTime->SetDirectory(nullptr);
    
    _isConfigured = true;
}

void DriftVelocityTask::process(std::shared_ptr<TPCEvent> event) {
    if (!_isConfigured) {
        _logger.error("DriftVelocityTask not configured!");
        return;
    }
    
    // Only process track events
    if (event->getEventType() != EventType::TrackSimple && event->getEventType() != EventType::AlphaPlusTrack) {
        return;
    }
    
    _logger.debug("Processing event " + std::to_string(event->getEventNumber()) + " for drift velocity analysis");
    
    // Fill histograms with hit times
    for (const auto& hit : event->getHits()) {
        if (hit->getStatus() == 1) {
            double time = hit->getTime() * SAMPLING_TIME; // Convert to ns
            _hDriftTime->Fill(time);
            
            // Simple anode/cathode classification based on Y position
            if (hit->getPadY() < 5) {
                _hAnodeTime->Fill(time);
            } else if (hit->getPadY() > 25) {
                _hCathodeTime->Fill(time);
            }
        }
    }
}

void DriftVelocityTask::finalize() {
    _logger.info("Finalizing DriftVelocityTask");
    
    if (!_hDriftTime) return;
    
    // Save histograms to file
    TFile* file = TFile::Open(_outputFile.c_str(), "RECREATE");
    if (file && file->IsOpen()) {
        _hDriftTime->Write();
        _hAnodeTime->Write();
        _hCathodeTime->Write();
        file->Close();
        _logger.info("Drift velocity histograms saved to " + _outputFile);
    } else {
        _logger.error("Could not open output file: " + _outputFile);
    }
    
    delete file;
}

// ===================================================================
// ChargeAnalysisTask implementation
// ===================================================================

void ChargeAnalysisTask::configure() {
    _logger.info("Configuring ChargeAnalysisTask");
    _logger.info("Output file: " + _outputFile);
    _logger.info("Only primary hits: " + std::string(_onlyPrimaryHits ? "true" : "false"));
    
    // Create histograms
    _hCharge = new TH1D("hq_charge", "Charge Distribution;Amplitude [ADC];Counts", 2000, 0, 2000);
    _hPrimaryCharge = new TH1D("hq_primary", "Primary Charge;Amplitude [ADC];Counts", 2000, 0, 2000);
    
    _hCharge->SetDirectory(nullptr);
    _hPrimaryCharge->SetDirectory(nullptr);
    
    _isConfigured = true;
}

void ChargeAnalysisTask::process(std::shared_ptr<TPCEvent> event) {
    if (!_isConfigured) {
        _logger.error("ChargeAnalysisTask not configured!");
        return;
    }
    
    _logger.debug("Processing event " + std::to_string(event->getEventNumber()) + " for charge analysis");
    
    // Fill charge histograms
    for (const auto& hit : event->getHits()) {
        if (hit->getStatus() == 1 && hit->getAmplitude() > 0) {
            _hCharge->Fill(hit->getAmplitude());
            
            // For primary hits, take only the first hit in each cluster
            if (_onlyPrimaryHits) {
                // Simple implementation: use hits with high amplitude as "primary"
                if (hit->getAmplitude() > 50.0) {
                    _hPrimaryCharge->Fill(hit->getAmplitude());
                }
            } else {
                _hPrimaryCharge->Fill(hit->getAmplitude());
            }
        }
    }
}

void ChargeAnalysisTask::finalize() {
    _logger.info("Finalizing ChargeAnalysisTask");
    
    if (!_hCharge) return;
    
    // Save histograms to file
    TFile* file = TFile::Open(_outputFile.c_str(), "RECREATE");
    if (file && file->IsOpen()) {
        _hCharge->Write();
        _hPrimaryCharge->Write();
        file->Close();
        _logger.info("Charge analysis histograms saved to " + _outputFile);
    } else {
        _logger.error("Could not open output file: " + _outputFile);
    }
    
    delete file;
}

// ===================================================================
// LaserAnalysisTask implementation
// ===================================================================

void LaserAnalysisTask::configure() {
    _logger.info("Configuring LaserAnalysisTask");
    _logger.info("Output file: " + _outputFile);
    _logger.info("Expected laser time: " + std::to_string(_expectedLaserTime));
    _logger.info("Time window: " + std::to_string(_timeWindow));
    
    // Create histograms
    _hLaserCharge = new TH1D("hlaser_charge", "Laser Charge;Amplitude [ADC];Counts", 2000, 0, 2000);
    _hLaserTime = new TH1D("hlaser_time", "Laser Time;Time [ns];Counts", 500, 0, 500);
    _hLaserPattern = new TH2D("hlaser_pattern", "Laser Pattern;X [pad];Y [pad]", NPAD_X, 0, NPAD_X, NPAD_Y, 0, NPAD_Y);
    
    _hLaserCharge->SetDirectory(nullptr);
    _hLaserTime->SetDirectory(nullptr);
    _hLaserPattern->SetDirectory(nullptr);
    
    _isConfigured = true;
}

void LaserAnalysisTask::process(std::shared_ptr<TPCEvent> event) {
    if (!_isConfigured) {
        _logger.error("LaserAnalysisTask not configured!");
        return;
    }
    
    _logger.debug("Processing event " + std::to_string(event->getEventNumber()) + " for laser analysis");
    
    // Look for hits in the expected laser time window
    for (const auto& hit : event->getHits()) {
        double hitTime = hit->getTime() * SAMPLING_TIME;
        
        if (std::abs(hitTime - _expectedLaserTime) < _timeWindow) {
            _hLaserCharge->Fill(hit->getAmplitude());
            _hLaserTime->Fill(hitTime);
            _hLaserPattern->Fill(hit->getPadX(), hit->getPadY());
        }
    }
}

void LaserAnalysisTask::finalize() {
    _logger.info("Finalizing LaserAnalysisTask");
    
    if (!_hLaserCharge) return;
    
    // Save histograms to file
    TFile* file = TFile::Open(_outputFile.c_str(), "RECREATE");
    if (file && file->IsOpen()) {
        _hLaserCharge->Write();
        _hLaserTime->Write();
        _hLaserPattern->Write();
        file->Close();
        _logger.info("Laser analysis histograms saved to " + _outputFile);
    } else {
        _logger.error("Could not open output file: " + _outputFile);
    }
    
    delete file;
}

// ===================================================================
// TrackAnalysisTask implementation
// ===================================================================

void TrackAnalysisTask::configure() {
    _logger.info("Configuring TrackAnalysisTask");
    _logger.info("Output file: " + _outputFile);
    _logger.info("Target track type: " + std::to_string(static_cast<int>(_targetTrackType)));
    
    // Create histograms
    _hTrackLength = new TH1D("htrack_length", "Track Length;Length [cm];Counts", 100, 0, 50);
    _hTrackCharge = new TH1D("htrack_charge", "Track Charge;Charge [ADC];Counts", 1000, 0, 10000);
    _hdEdx = new TH1D("htrack_dedx", "Track dE/dx;dE/dx [ADC/cm];Counts", 200, 0, 500);
    _hTrackMap = new TH2D("htrack_map", "Track Map;X [cm];Y [cm]", 50, 0, 25, 50, 0, 25);
    
    _hTrackLength->SetDirectory(nullptr);
    _hTrackCharge->SetDirectory(nullptr);
    _hdEdx->SetDirectory(nullptr);
    _hTrackMap->SetDirectory(nullptr);
    
    _isConfigured = true;
}

void TrackAnalysisTask::process(std::shared_ptr<TPCEvent> event) {
    if (!_isConfigured) {
        _logger.error("TrackAnalysisTask not configured!");
        return;
    }
    
    _logger.debug("Processing event " + std::to_string(event->getEventNumber()) + " for track analysis");
    
    // Analyze tracks
    for (const auto& track : event->getTracks()) {
        // Filter by track type if specified
        if (_targetTrackType != TPCTrack::TrackType::Unknown && 
            track->getType() != _targetTrackType) {
            continue;
        }
        
        if (track->isGoodTrack()) {
            _hTrackLength->Fill(track->getLength());
            _hTrackCharge->Fill(track->getTotalCharge());
            _hdEdx->Fill(track->getdEdx());
            _hTrackMap->Fill(track->getStartX(), track->getStartY());
        }
    }
}

void TrackAnalysisTask::finalize() {
    _logger.info("Finalizing TrackAnalysisTask");
    
    if (!_hTrackLength) return;
    
    // Save histograms to file
    TFile* file = TFile::Open(_outputFile.c_str(), "RECREATE");
    if (file && file->IsOpen()) {
        _hTrackLength->Write();
        _hTrackCharge->Write();
        _hdEdx->Write();
        _hTrackMap->Write();
        file->Close();
        _logger.info("Track analysis histograms saved to " + _outputFile);
    } else {
        _logger.error("Could not open output file: " + _outputFile);
    }
    
    delete file;
}

// ===================================================================
// VisualizationTask implementation
// ===================================================================

void VisualizationTask::configure() {
    _logger.info("Configuring VisualizationTask");
    _logger.info("Save images: " + std::string(_saveImages ? "true" : "false"));
    _logger.info("Output directory: " + _outputDir);
    _logger.info("Max events to visualize: " + std::to_string(_maxEventsToVisualize));
    
    if (_saveImages) {
        // Create output directory if it doesn't exist
        system(("mkdir -p " + _outputDir).c_str());
    }
    
    _isConfigured = true;
    _eventCounter = 0;
}

void VisualizationTask::process(std::shared_ptr<TPCEvent> event) {
    if (!_isConfigured) {
        _logger.error("VisualizationTask not configured!");
        return;
    }
    
    // Check if we should visualize this event
    if (_maxEventsToVisualize > 0 && _eventCounter >= _maxEventsToVisualize) {
        return;
    }
    
    _logger.debug("Visualizing event " + std::to_string(event->getEventNumber()));
    
    drawEventDisplay(event);
    _eventCounter++;
}

void VisualizationTask::drawEventDisplay(std::shared_ptr<TPCEvent> event) {
    // Create canvas
    TCanvas* canvas = new TCanvas("event_display", "Event Display", 1200, 800);
    canvas->Divide(2, 2);
    
    // Draw different views
    canvas->cd(1);
    drawXYView(event);
    
    canvas->cd(2);
    drawXZView(event);
    
    canvas->cd(3);
    drawYZView(event);
    
    canvas->cd(4);
    // Add some event information text
    TLatex* latex = new TLatex();
    latex->SetTextSize(0.05);
    latex->DrawLatex(0.1, 0.8, ("Event: " + std::to_string(event->getEventNumber())).c_str());
    latex->DrawLatex(0.1, 0.7, ("Type: " + std::to_string(static_cast<int>(event->getEventType()))).c_str());
    latex->DrawLatex(0.1, 0.6, ("Hits: " + std::to_string(event->getNHits())).c_str());
    latex->DrawLatex(0.1, 0.5, ("Clusters: " + std::to_string(event->getNClusters())).c_str());
    latex->DrawLatex(0.1, 0.4, ("Tracks: " + std::to_string(event->getNTracks())).c_str());
    
    if (_saveImages) {
        std::string filename = _outputDir + "/event_" + 
                              std::to_string(event->getEventNumber()) + ".png";
        canvas->SaveAs(filename.c_str());
    }
    
    delete canvas;
}

void VisualizationTask::drawXYView(std::shared_ptr<TPCEvent> event) {
    TH2D* hist = new TH2D("hxy", "XY View;X [pad];Y [pad]", NPAD_X, 0, NPAD_X, NPAD_Y, 0, NPAD_Y);
    
    for (const auto& hit : event->getHits()) {
        hist->SetBinContent(hit->getPadX() + 1, hit->getPadY() + 1, hit->getAmplitude());
    }
    
    hist->Draw("COLZ");
    delete hist;
}

void VisualizationTask::drawXZView(std::shared_ptr<TPCEvent> event) {
    TH2D* hist = new TH2D("hxz", "XZ View;X [pad];Time [samples]", NPAD_X, 0, NPAD_X, SAMPLES, 0, SAMPLES);
    
    for (const auto& hit : event->getHits()) {
        hist->SetBinContent(hit->getPadX() + 1, static_cast<int>(hit->getTime()) + 1, hit->getAmplitude());
    }
    
    hist->Draw("COLZ");
    delete hist;
}

void VisualizationTask::drawYZView(std::shared_ptr<TPCEvent> event) {
    TH2D* hist = new TH2D("hyz", "YZ View;Time [samples];Y [pad]", SAMPLES, 0, SAMPLES, NPAD_Y, 0, NPAD_Y);
    
    for (const auto& hit : event->getHits()) {
        hist->SetBinContent(static_cast<int>(hit->getTime()) + 1, hit->getPadY() + 1, hit->getAmplitude());
    }
    
    hist->Draw("COLZ");
    delete hist;
}
