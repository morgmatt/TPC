#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <fstream>
#include <vector>
#include <iostream>

#include "../src/fdecoder.h"
#include "../src/datum_decoder.h"
#include "../src/platform_spec.h"
#include "../src/frame.h"

// Marion's classes
#include "../src/Mapping.h"
#include "../src/DAQ.h"
#include "../src/Pads.h"
#include "../src/Pixel.h"
#include "../src/T2KConstants.h"
#include "../src/Loop.h"
#include "Globals.h"

// PYTHON
//#define PY_SSIZE_T_CLEAN
//#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION
//#include <Python.h>

// PYTHON IMPORT ARRAY STUFF
//#define PY_ARRAY_UNIQUE_SYMBOL Main_ARRAY_API
//#include "numpy/arrayobject.h"

using namespace std;

Param param;
Features fea;
DatumContext dc;
PrintFilter pf;
int verbose;
std::vector<long int> eventPos;
int iEvent;
Pixel P;
int maxev;
int prevmaxev;
bool autoMon, endMon;
int mode;
double threshold; // 0 if wozs, around 250 if wzs
int firstEv;

int parse_cmd_args(int argc, char **argv, Param* p) {
   int i;

   for (i = 1; i<argc; i++) {
      // Input file name
      if (strncmp(argv[i], "-i", 2) == 0) {
         if ((i + 2) < argc) {
            i++;
            strcpy(&(p->inp_dir[0]), argv[i]);
            strcpy(&(p->inp_file[0]), argv[i+1]);
            printf("Input directory : %s", p->inp_dir);
            printf("\n");
            printf("Input file : %s", p->inp_file);
            printf("\n");
         }
         else {
            printf("Missing argument after %s\n", argv[i]);
            return (-1);
         }
      }
      if (strncmp(argv[i], "--no-pydraw", 11) == 0) {
         p->NoDrawpadPy=true;
      }
      if (strncmp(argv[i], "-o", 2) == 0) {
         if ((i + 1) < argc) {
            i++;
            strcpy(&(p->out_dir[0]), argv[i]);
            printf("Output directory : %s", p->out_dir);
            printf("\n");
         }
         else {
            printf("Missing argument after %s\n", argv[i]);
            return (-1);
         }
      }
   }
   return (0);
}

void paramInit() {
   mode = 0; // cosmic
   autoMon=false; // mode auto
   endMon=false;
   threshold = 0; // amplitude threshold 0 if zero suppression
}

int main(int argc, char **argv) {

   // Parse command line arguments
   if (parse_cmd_args(argc, argv, &param) < 0){return (-1);}

   char filename[140];
   strcpy(filename, param.inp_dir);
   strcat(filename, param.inp_file);
   //printf("%s", filename);
   if (!(param.fsrc = fopen(filename, "rb"))) {
      printf("could not open file %s.\n", param.inp_file);
      return(-1);
   }
   else{
      cout << "File " << filename << " open" << endl;
   }
   
   scan();
   cout << "Scan of the file completed..." << endl;
   SinglePassEventLoop(param.out_dir);
   cout << "Writing in root file finished..." << endl;
   maxev = -1;
   prevmaxev = -1;
   paramInit();

// Python INIT
// setenv("PYTHONPATH", ".", 0);
// setenv("PYTHONMALLOCSTATS", ".", 0);
// Py_Initialize();
// import_array();

   iEvent = 0;
   if(!param.NoDrawpadPy){
      Loop(800,800);
   }
// Python EXIT
// Py_Finalize();

   // Close file if it has been opened
   if (param.fsrc){fclose(param.fsrc);}
   return(0);
}

