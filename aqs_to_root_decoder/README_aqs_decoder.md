# TPC - AQS to ROOT compiler and decoder
Decoder for aqs files coming out of the DAQ of the TPC.
This code was mostly provided by Professor Collazuol and his team.

The implementation of the data conversion to ROOT files was implemented in this project:
- the RootWriter class was created to mangare the conversion;
- the Loop.c main function and the T2KMonitor.cxx file were adapted to output .root files;
- some bugs in the original project (aqs file reading and decoding) have also been fixed.

The original code is provided as a tar.gz archive for reference.

## Instructions for a correct compilation and usage

### Preliminary actions and dependencies
To be ready for the compilation, run the following commands, or assure to have the dependencies already installed:
```
sudo apt-get install -y cmake
sudo apt-get install tk-dev
sudo apt install pip
python3 -m pip install matplotlib
python3 -m pip install numpy<2
sudo apt-get install python3-tk
```
Also ROOT-6 need to be installed and working.

### Compiling and running
To compile the project go to the monitor/ folder and modify lines 16-17 of the Makefile opportunely with the correct version of Python installed and with the correct local paths. Then run
```
mkdir bin obj
cd monitor
make clean
make
```
This should have generated the executable T2KMonitor in the bin/ folder. To run it:
```
cd ../bin
./T2KMonitor   -i   ../data/folder/   data_file_name.aqs  -o ../output_folder/   --no-pydraw
```
Otherwise, modify and run the run.sh simple script, provided to automatise the process.
The "--no-pydraw" option is needed to suppress the Python plot visualization for each event of the file.

### Python Graphics
The graphics (and might be the analysis) is handled by the drawpad.py code which is called from main C code. The latter being essentially used only to decode.

The main window shows the event overview: all pads amplitude_maxima in all combinations of X,Y,Z and time_at_maximum in X,Y projection (it is very easy to change)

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
   
