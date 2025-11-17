# TPC - Root Analysis framework
Data visualization and analysis for the TPC experiment.
The analysis is based on a sequence of hardcoded functions that should be run in the ROOT shell.
A reworking of the current framework in terms of a unified make project is in progress.

## Current structure of the code

```
\tpc_analysis
   \FITTING                # Histogram fitting methods using RooFit
   \HEADERS                # Helpers, namespaces, classes and structures used in the analysis
      \physics_utils       # Algorithms used for clustering, track finding and waveform analysis
      \plotting_utils      # Classes for plot making and visualization
      \service_utils       # Logger, file reading classes and functions
   \UTILS                  # Additional utilities

   driftVelocity.cxx       # Drift velocity and DLC gain computation
   Laser.cxx               # Laser data analysis
   mainAnalysis.cxx        # Clustering and waveform analysis, file preparation
   SimplePlot.cxx          # Simple graphs and histograms generic visualization
   TrackAnalysis.cxx       # Collective tracks analysis
   TrackFitter.cxx         # Track finder 
   VisualizeTPC.cxx        # TPC events and tracks visualization
```

## Data structures
Data are oarganized and read using an AoS architecture. Three different types of TTree are produced and analyzed:
- "events" trees, these contain the raw data from the acquisition converted from the aqs format to root. They include waveform samples for each pad and event, as well as some basic information on the quality of the waveforms themselves.
- "analyzed" trees, these are produced by the mainAnalysis.cxx file. They include essential information on each waveform, including the separation into clusters from different sources.
- "tracks" trees, produced by the TrackFitter.cxx. These include only information on single tracks identified and fitted from waveform clusters.

