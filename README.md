### TPC ###
Data analysis for the TPC experiment of the Advanced Laboratory course

### PRELIMINARY ACTIONS ###
Dependencies necessary for the compilation

- [sudo apt-get install -y cmake] 
- [sudo apt-get install tk-dev]
- [sudo apt install pip]
- [python3 -m pip install matplotlib]
- [python3 -m pip install numpy<2]
- [sudo apt-get install python3-tk]


### COMPILING AND RUNNING ###
To compile the project go to the monitor/ folder and modify lines 16-17 of the Makefile opportunely with the correct version of Python installed and with the correct username. 
- [mkdir bin obj]
- [cd monitor]
- [make clean]
- [make]

The executable is T2KMonitor in the bin/ folder: run it from there (--no-pydraw option to suppress the Python plot for each event of the file)
- [cd ../bin]
- [./T2KMonitor   -i   ../data/folder/     data_file_name.aqs --no-pydraw]

Otherwise, use the run.sh simple script.

Now the ROOT file is generated in root_data. 

- cd ../root_analysis
- root
- .L mainAnalysis.cxx
- .L VisualizeEvent.cxx
- AnalyzeFile("../root_data/R2025_04_01-18_55_07-000.root") 
or
- AnalyzeAllFiles(); --> caution with the condition with the prefix for the day of the data!

It is a function inside VisualizeEvent.cxx internally generates the analyzed.root file containing the output of the wave analysis per event.

To see the plots with the clustering done for a single event (in this case event number 37):

- SingleEvent("../root_data/R2025_05_13-20_02_17-000.root",37)

To see the histogram of all drift times for an event:

- DriftVelocity("../root_data/R2025_05_13-19_45_57-000.root"); 
   // but make sure the ROOT file has the "analyzed" (baseline corected) TTree
   
### GRAPHICS ###
The graphics (and might be the analysis) is handled by the drawpad.py
code which is called from main C code. The latter being essentially
used only to decode.

The main window shows the event overview: all pads amplitude_maxima
in all combinations of X,Y,Z and time_at_maximum in X,Y projection
(it is very easy to change)

Actions by pushing keys or mouse actions: 

- n = next event
- Esc or q = exit
- double click on a pad in X,Y amplitude plot (top left) opens a new window with waveforms on a 5x5 array for the 24 pads around the one you clicked
   - q or Esc exit this window and back to main window 
- w = opens a new window for looking in detail at waveforms
   here you can move (with arrows keys, toroidal geometry) over the Micormegas 
   and you see one by one waveforms, their integra, derivative, cumulative, fit, useful in case of saturation etc...
   and some histograms related to the event
   - q or Esc exit back to main window 
   
### SAVE DATA TO ROOT ###
Added RootWriter class to save the data in ROOT format. Implementation via minimal modification of the scan() function in Loop.c.
The ROOT file is generated in a root_data/ folder (can be modified).
The RootWriter could be used also for analysis.