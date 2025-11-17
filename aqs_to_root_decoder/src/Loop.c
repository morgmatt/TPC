#include "fdecoder.h"
#include "datum_decoder.h"
#include "platform_spec.h"
#include "frame.h"

// Marion's classes
#include "Mapping.h"
#include "DAQ.h"
#include "Pads.h"
#include "Pixel.h"
#include "T2KConstants.h"
#include "Loop.h"
#include "Globals.h"

#include <fstream>
#include <string>
#include <iostream>
#include <stdio.h>
#include <vector>
#include <cstdint>

//#define DEBUG

// PYTHON
#define PY_SSIZE_T_CLEAN
#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION
#include <Python.h>

// PYTHON IMPORT ARRAY STUFF
//#define NO_IMPORT_ARRAY
//#define PY_ARRAY_UNIQUE_SYMBOL Loop_ARRAY_API
#include "numpy/arrayobject.h"

// PYTHON global variables
PyObject *pName, *pModule, *pFunc;
//PyObject *pArgs, *pValue;
//PyObject *pTupl, *pTuplAmp, *pTuplTime, *pTuplQ, *pTuplP, *pTuplWF;
//PyObject *indexA, *indexT, *indexX, *indexY, *indexQ, *indexP, *indexWF;

//ROOT WRITER
#include "RootWriter.h"

using namespace std;

double ADCvsTIME[n::pads][n::samples];

#define EVENT_SIZE_MISMATCH_ALLOWANCE 8

extern Param param;
extern Features fea;
extern DatumContext dc;
extern PrintFilter pf;
extern int verbose;
extern int iEvent;
extern std::vector<uint64_t> eventPos;
extern Pixel P;
extern int maxev;
extern int prevmaxev;
extern const int NCont=400;
extern int MyPalette[NCont];
extern bool autoMon,endMon;
extern int mode;
extern int firstEv;
extern double threshold; // 0 if wozs, around 250 if wzs

DAQ daq;
Mapping T2K;
Pads padPlane;
 
FILE *fpout;






/*******************************************************************************
Useful functions
*******************************************************************************/
int padNum(int i, int j){return(j*geom::nPadx+i);}
int iFrompad(int padnum){return(padnum%geom::nPadx);}
int jFrompad(int padnum){return(padnum/geom::nPadx);}

/*******************************************************************************
Features_Clear
*******************************************************************************/
void Features_Clear(Features *f)
{
	int i, j;

	f->TotalFileByteRead      = 0;
	sprintf(f->RunString, "");
	f->EventSizeMismatchCount = 0;
	f->PreviousEventNumber    = 0xFFFFFFFF;
	f->EventNumberGapCount    = 0;
}

/*******************************************************************************
Features_Update
*******************************************************************************/
void Features_Update(Features *f, Param *p, DatumContext *d)
{
	int          event_size_diff;
	unsigned int event_number_diff;

	f->TotalFileByteRead += sizeof(unsigned short);

	if (d->isItemComplete)
	{
		// Upon Start Of Event, check that there is no gap in event numbers
		if ((d->ItemType == IT_START_OF_EVENT) && (d->SourceType == SRC_TYPE_BACK_END))
		{
			if (f->PreviousEventNumber == 0xFFFFFFFF)
			{
				if (p->ShowEventNumberChecks)
				{
					printf("EventNumber=%10d     PreviousEventNumber=        na     Gap=na\n", d->EventNumber);
				}
				f->PreviousEventNumber = d->EventNumber;
			}
			else
			{
				event_number_diff = d->EventNumber - f->PreviousEventNumber;
				if (p->ShowEventNumberChecks)
				{
					printf("EventNumber=%10d     PreviousEventNumber=%10d     Gap=%2d\n", d->EventNumber, f->PreviousEventNumber, event_number_diff);
				}
				if (event_number_diff != 1)
				{
					f->EventNumberGapCount++;
				}
				f->PreviousEventNumber = d->EventNumber;
			}
		}

		// Upon End Of Event, check that the size found is close to the indicated size
		if (d->ItemType == IT_END_OF_EVENT)
		{
			event_size_diff = ((int)(d->EventSize)) - ((int)(d->EventSizeFound));
			if (event_size_diff < 0)
			{
				event_size_diff = -event_size_diff;
			}
			if (event_size_diff > EVENT_SIZE_MISMATCH_ALLOWANCE)
			{
				f->EventSizeMismatchCount++;
			}
			if (p->ShowEventSizeChecks)
			{
				printf("EventNumber=%10d     EventSize=%8d     EventSizeFound=%8d     AbsDiff=%6d\n", d->EventNumber, (int)d->EventSize, (int)d->EventSizeFound, event_size_diff);
			}
		}
	}
}

/*******************************************************************************
data file scan
*******************************************************************************/
void scan() {
   unsigned short datum;
   unsigned short prev_datum;

   // Params init
   verbose                      = 0;
   param.sample_index_offset_zs = 4;
   param.ShowEventNumberChecks  = 0;
   param.ShowEventSizeChecks    = 0;
   param.FileFormat             = FILE_FORMAT_ARC;

   // Items da stampare
   Item_PrintFilter_Init(&pf);
   pf.flags |= IT_PED_HISTO_MD | IT_CHAN_PED_CORRECTION; // see datum_decode.h

   // event features -> attenzione ad aggiornare fea.totalfilebyteread ...
   Features_Clear(&fea);

   // Reset eventPos vector -> questo serve per trovare durante scan() la posizione degli eventi
   eventPos.clear();

   // Scan the file
   DatumContext_Init(&dc, param.sample_index_offset_zs);


   int err;
   bool done = true;
   int prevEvnum = -1;
   prev_datum = 0;
   firstEv = -1;
   int evnum = -1;

   while (done) {
      // Read one short word
      if (fread(&datum, sizeof(unsigned short), 1, param.fsrc) != 1) {
	      printf ("scan: end of file reached");
         done = false;
      }
      else {
	      // fea.Total... azzerato con Feature_Clear
         //fea.TotalFileByteRead += sizeof(unsigned short); // spostato dopo Datum_Decode()
         /*
         if (dc.DatumCount >= 4000) {
            printf("DatumCount=%08d Datum=0x%04x Previous=0x%04x\n", dc.DatumCount, datum, prev_datum);
         }
         */
         prev_datum = datum;

         // Interpret datum
         if ((err = Datum_Decode(&dc, datum)) < 0) {
            printf("%d Datum_Decode: %s\n", err, &dc.ErrorString[0]);
            //done = true;
            done = false; // GC 20200426
         }
         else {
            
	         // Print item
            Item_Print(stdout, &dc, &pf);
            
	         // Update features (o usi la funzione Feature_Update oppure a mano fea... non entrambe !!!)
            //fea.TotalFileByteRead += sizeof(unsigned short);
            Features_Update(&fea, &param, &dc);

            if (dc.isItemComplete) {
               if(dc.ItemType==IT_START_OF_EVENT) {   
#ifdef DEBUG
                  printf("Type : 0x%x \n", dc.ItemType);
                  cout << dc.EventNumber << endl;
#endif
                  evnum = (int) dc.EventNumber;
                  if (firstEv < 0) {
                     printf("Is first event type : 0x%x  and number %u \n", dc.ItemType, dc.EventNumber);
                     cout << dc.EventNumber << endl;
                     eventPos.push_back(0);
                     firstEv=evnum;
                  }
                  else if (evnum!=prevEvnum) {
                     if(evnum >= 65536) eventPos.push_back(fea.TotalFileByteRead - 3*sizeof(unsigned short));
                     else eventPos.push_back(fea.TotalFileByteRead - sizeof(unsigned short));
                     prevEvnum = evnum;
                  }
               }
               else if (dc.ItemType==IT_ADC_SAMPLE){}
               else if (dc.ItemType==IT_DATA_FRAME){}
               else if (dc.ItemType==IT_END_OF_FRAME){}
               else if (dc.ItemType==IT_MONITORING_FRAME){}
               else if (dc.ItemType==IT_CONFIGURATION_FRAME){}
               else if (dc.ItemType==IT_SHORT_MESSAGE){}
               else if (dc.ItemType==IT_LONG_MESSAGE){}
               else if (dc.ItemType==IT_TIME_BIN_INDEX){}
               else if (dc.ItemType==IT_CHANNEL_HIT_HEADER){}
               else if (dc.ItemType==IT_DATA_FRAME){}
               else if (dc.ItemType==IT_NULL_DATUM){}
               else if (dc.ItemType==IT_CHANNEL_HIT_COUNT){}
               else if (dc.ItemType==IT_LAST_CELL_READ){}
               else if (dc.ItemType==IT_END_OF_EVENT){}
               else if (dc.ItemType==IT_PED_HISTO_MD){printf("Type : 0x%x (PED_HISTO_MD) \n", dc.ItemType);}
               else if (dc.ItemType==IT_UNKNOWN){}
               else if (dc.ItemType==IT_CHAN_PED_CORRECTION){} //printf("Type : 0x%x (CHAN_PED_CORR) \n", dc.ItemType);}
               else if (dc.ItemType==IT_CHAN_ZERO_SUPPRESS_THRESHOLD){} //printf("Type : 0x%x (CHAN_ZS_THR) \n", dc.ItemType);}
               else {printf("Unknow Item Type : 0x%04x\n", dc.ItemType);}
            }
         }
         
      }
   }

   // Show final results
   printf("\n");
   printf("-------------------------------------------------------------\n");
   printf("Total read                     : %lli bytes (%.3f MB)\n", fea.TotalFileByteRead, (double)fea.TotalFileByteRead / (1024.0 * 1024.0));
   printf("Datum count                    : %i\n", dc.DatumCount);
   printf("Datum OK count                 : %i\n", dc.DatumOkCount);
   printf("Start Of Event (FE)            : %d\n", dc.StartOfEventFeCount);
   printf("End Of Event (FE)              : %d\n", dc.EndOfEventFeCount);
   printf("Start Of Event (BE)            : %d\n", dc.StartOfEventBeCount);
   printf("End Of Event (BE)              : %d\n", dc.EndOfEventBeCount);
   printf("Short Message                  : %d\n", dc.ShortMessageCount);
   printf("Long Message                   : %d\n", dc.LongMessageCount);
   printf("Start of Data Frame            : %d\n", dc.StartOfDataFrameCount);
   printf("Start of Configuration Frame   : %d\n", dc.StartOfConfigurationFrameCount);
   printf("Start of Monitoring Frame      : %d\n", dc.StartOfMonitoringFrameCount);
   printf("End of Frame                   : %d\n", dc.EndOfFrameCount);
   printf("Start Of Built Event           : %d\n", dc.StartOfBuiltEventCount);
   printf("End Of Built Event             : %d\n", dc.EndOfBuiltEventCount);
   printf("Event Number Gaps              : %d\n", fea.EventNumberGapCount);
   printf("Event Size Mismatch            : %d\n", fea.EventSizeMismatchCount);

   printf("-------------------------------------------------------------\n");

   cout << "Events in the file : " << eventPos.size() << endl;
   cout << "First events positions are : " << eventPos[0] << " " << eventPos[1] << " " << eventPos[2] << " " << eventPos[3] << endl;

      /*
   // Load classes
// DAQ daq;
   daq.loadDAQ();
   cout << "...DAQ loaded successfully" << endl;
// Mapping T2K;
   T2K.loadMapping();
   cout << "...Mapping loaded succesfully." << endl;
// Pads padPlane;
   padPlane.loadPadPlane(daq, T2K);
   cout << "...Pad plane loaded succesfully." << endl;

   // event features -> attenzione ad aggiornare fea.totalfilebyteread ...
   Features_Clear(&fea);

   // Go back to the beginning of the file
   fseek(param.fsrc, 0, SEEK_SET);


   //ROOT writer initialization
   std::string root_folder = "../root_data/";
   std::string root_extension = ".root";
   std::string input_filename = param.inp_file;
   size_t dot_pos = input_filename.rfind('.');
   if (dot_pos != std::string::npos) {
      input_filename = input_filename.substr(0, dot_pos);  // Remove extension from the file
   }
   std::string root_output_name = root_folder + input_filename + root_extension; //Output file name
   RootWriter writer(root_output_name);

   // Loop Core
   done = true;
   iEvent = 0;
   while(done) {
      int ret;
      ret = 1;
      iEvent += 1;
      ret = WriteEvent(iEvent, writer);
      if (ret == 0) done = false;
      //if (iEvent == 2001) done = false;
   }
   //Closing ROOT file
   writer.Close();
   */
}

/********************************************************************************/

int Loop(int w,int h) {
   
   int pyinitval;
   bool done;
   PyObject *pArgs, *pValue;
   PyObject *pTuplP;
   PyObject *indexP;

   // file output init
   fpout = fopen("output.aqs","w");

   // PYTHON INIT //////////////////////////////////////
   //set_pythonpath_relative();
   setenv("PYTHONPATH", "../pydraw/", 1);
   // setenv("PYTHONMALLOCSTATS", ".", 0);
   Py_Initialize();
   import_array();
   
   // PYTHON MODULE NAME IMPORT 
   pName = PyUnicode_DecodeFSDefault("drawpad");
   pModule = PyImport_Import(pName);
   if (pModule == NULL) {
      PyErr_Print();  // Mostra l'errore di import
      fprintf(stderr, "Failed to import module drawpad\n");
      return 0;
   }
   //Py_DECREF(pName);

   // PYTHON INIT FUNCTION
   pFunc = PyObject_GetAttrString(pModule, "drawpadinit");

   pyinitval = 123456789;
   pTuplP    = PyTuple_New(1);
   indexP    = PyLong_FromSize_t(pyinitval);
   if (!indexP) { fprintf(stderr, "Error index 7\n");}
   if (PyTuple_SetItem(pTuplP, 0, indexP)<0) { fprintf(stderr, "Error index 8\n");}

   if (pModule != NULL && pFunc != NULL) {
      if(pFunc && PyCallable_Check(pFunc)) {
         pArgs = PyTuple_New(1);
         // pValue reference stolen here: 
         PyTuple_SetItem(pArgs, 0, pTuplP);
         // Python functioncalled here
         pValue = PyObject_CallObject(pFunc, pArgs);
         if (pValue != NULL) {
            printf("Result of call init function: %ld\n", PyLong_AsLong(pValue));
            // Exit here if have ret val = 0
      	   if (PyLong_AsLong(pValue)==0) {
               printf("drawPaw anomalous exit 0");
		         return 0;
	         }
         }
         else {
            PyErr_Print();
            fprintf(stderr,"Call failed\n");
            return 0;
         }
      }
      else {
         if (PyErr_Occurred()){
            PyErr_Print();
            fprintf(stderr, "Cannot find function \"%s\"\n", "python function");
            return 0;
         }
      }
   }
   else {
      PyErr_Print();
      fprintf(stderr, "Init - Failed to load \"%s\"\n", "python module");
      return 0;
   }
   Py_XDECREF(pFunc); 
   //Py_XDECREF(pArgs); 

   // PYTHON MAIN 
   pFunc = PyObject_GetAttrString(pModule, "drawpad");
   // //////////////////////////////////////////////////
  
// Load classes
// DAQ daq;
   daq.loadDAQ();
   cout << "...DAQ loaded successfully" << endl;
// Mapping T2K;
   T2K.loadMapping();
   cout << "...Mapping loaded succesfully." << endl;
// Pads padPlane;
   padPlane.loadPadPlane(daq, T2K);
   cout << "...Pad plane loaded succesfully." << endl;
 
   // Default readout parameters
   verbose                      = 1;
   param.sample_index_offset_zs = 4;
   param.ShowEventNumberChecks  = 0;
   param.ShowEventSizeChecks    = 0;
   param.FileFormat             = FILE_FORMAT_ARC;

   // event features -> attenzione ad aggiornare fea.totalfilebyteread ...
   Features_Clear(&fea);

   // Go back to the beginning of the file
   fseek(param.fsrc, 0, SEEK_SET);
 
   // Fill in histo
   DatumContext_Init(&dc, param.sample_index_offset_zs);

   // Loop Core
   done = true;
   iEvent = -1;
   while(done) {
      int ret;
      ret = 1;
      iEvent += 1;
      ret = AnalyzeEvent(iEvent);
      if (ret == 0) done = false;
   }


   // PYTHON EXIT FUNCTION
   Py_XDECREF(pFunc); // forse va fatta se cambi pFunc // in codice originale ... ma non rialloco ogni volta pFunc !!!
   pFunc = PyObject_GetAttrString(pModule, "drawpadexit");

   pyinitval = 987654321;
   pTuplP    = PyTuple_New(1);
   indexP    = PyLong_FromSize_t(pyinitval);
   if (!indexP) { fprintf(stderr, "Error index 7\n");}
   if (PyTuple_SetItem(pTuplP, 0, indexP)<0) { fprintf(stderr, "Error index 8\n");}

   if (pModule != NULL && pFunc != NULL) {
      if(pFunc && PyCallable_Check(pFunc)) {
         pArgs = PyTuple_New(1);
         // pValue reference stolen here: 
         PyTuple_SetItem(pArgs, 0, pTuplP);
         // Python functioncalled here
         pValue = PyObject_CallObject(pFunc, pArgs);
         if (pValue != NULL) {
            printf("Result of call exit function: %ld\n", PyLong_AsLong(pValue));
            // Exit here if have ret val = 0
      	   if (PyLong_AsLong(pValue)==0) {
               printf("drawPaw anomalous exit 0");
	         }
         }
         else {
            PyErr_Print();
            fprintf(stderr,"Call failed\n");
         }
      }
      else {
         if (PyErr_Occurred())
            PyErr_Print();
         fprintf(stderr, "Cannot find function \"%s\"\n", "python function");
      }
   }
   else {
      PyErr_Print();
      fprintf(stderr, "Exit - Failed to load \"%s\"\n", "python module");
      return 0;
   }

  // in order to PYTHON EXIT
   if (pModule != NULL) {
     Py_DECREF(pModule);
   }

  // PYTHON EXIT  
  Py_Finalize(); // moved in main

  fclose(fpout);

  return 1;
}

int AnalyzeEvent(int ev0) {
   int ev,evnum,ret;
   PyObject *pArgs, *pValue;
   PyObject *pTuplAmp, *pTuplTime, *pTuplQ, *pTuplP, *pTuplWF;
   PyObject *indexA, *indexT, *indexQ, *indexP, *indexWF;
 
   ret = 1; // default = ritorna e vai ad evento successivo 

   //ev = ev0 + firstEv -1; // to handle files with subscript =! 0
   ev = ev0; 
   cout << "Event ev = " << ev << endl;
 
// jump->SetNumber(ev);
 
   prevmaxev = maxev;
   if (maxev < ev){maxev=ev;}
 
   int ADCAmpl[n::cards][n::chips][n::bins][n::samples]={};
   double MaxAmpl[n::cards][n::chips][n::bins]={};
   int MaxAmplTimeSample[n::cards][n::chips][n::bins]={};
   int PadAmpl[geom::nPadx][geom::nPady][n::samples]={};
   int PadMaxAmpl[geom::nPadx][geom::nPady]={};
   int PadMaxAmplTimeSample[geom::nPadx][geom::nPady]={};

   // decodeEvent
   unsigned short datum;
   int err;

   // Initialize Event Variales
   for(int k=0;k<n::pads;k++) {
      for(int l=0;l<n::samples;l++) {
           ADCvsTIME[k][l] = -1;
      }
   }

   // Scan the file
   bool done = true;
   //fseek(param.fsrc, eventPos[ev-1], SEEK_SET); // no
   fseek(param.fsrc, eventPos[ev-2], SEEK_SET); // meglio
   //fseek(param.fsrc, 0, SEEK_SET); // GC 20210328 // parte da zero ogni volta
   while (done) {
      // Read one short word
      if (fread(&datum, sizeof(unsigned short), 1, param.fsrc) != 1) {
         printf("\n");
         printf("*** End of file reached ***\n");
         done = false; // esci da while e disegna l'ultimo evento !
         ret = 0; // default = ritorna ed ese
      }
      else {
	 // fea.Total... azzerato in Loop() con Feature Clear (dopo che e` stato usato in scan())
	 // nota: questo in scan() e` fatto dopo Datum_Decode e viene fatto con Feature_Update
         fea.TotalFileByteRead += sizeof(unsigned short); 

	 // dump datum by datum -> funziona
         //fwrite(&datum, sizeof(unsigned short), 1, fpout);

	 // dump datum by datum
         //printf("datum %x \n",datum);

         // Interpret datum
         if ((err = Datum_Decode(&dc, datum)) < 0) {
            //printf("%d Datum_Decode: %s\n", err, &dc.ErrorString[0]);
            //done = true;
            done = false; // esci se c'e' errore
         }
         else {
         // Decode
         if (dc.isItemComplete) {
            if (dc.ItemType==IT_START_OF_EVENT) {
               evnum = (int) dc.EventNumber;
               cout << "start of event num (evnum) " << evnum << " ev= " << ev << endl;
            }
            //else if (evnum==ev && dc.ItemType==IT_ADC_SAMPLE) { //dc.AbsoluteSampleIndex!=timesampleprev)
            else if (dc.ItemType==IT_ADC_SAMPLE) { //dc.AbsoluteSampleIndex!=timesampleprev)
#ifdef DEBUG
//             cout << "is right evnum" << endl;
               cout << "is adc -> channel " << dc.ChannelIndex << endl;
#endif
               if (dc.ChannelIndex!=15 && 
                   dc.ChannelIndex!=28 &&
		   dc.ChannelIndex!=53 && 
		   dc.ChannelIndex!=66 && 
		   dc.ChannelIndex >2  && 
		   dc.ChannelIndex <79) {
#ifdef DEBUG
                   cout << "is right channel (" << dc.ChannelIndex << ")" << endl;
#endif
                   // histo and display
                   int x = T2K.i(dc.CardIndex, dc.ChipIndex, daq.connector(dc.ChannelIndex));
                   int y = T2K.j(dc.CardIndex, dc.ChipIndex, daq.connector(dc.ChannelIndex));
                   int k = padNum(x, y);
                   int a = (int)dc.AbsoluteSampleIndex;
                   double b = (double)dc.AdcSample;
                   //if (b>1000){cout << b << endl;}
#ifdef DEBUG
		   if (b > 0) cout <<"padNum k " << k << " -> ADC sample " << a << " ----->  " << b << endl;
                   if (ADCvsTIME[k][a] > 0) cout << "ADCvsTIME["<<k<<"]["<<a<<"] ="<<ADCvsTIME[k][a]<<endl;
#endif
                   ADCvsTIME[k][a]=b;
                   // Fill branches
                   int card = (int)dc.CardIndex;
                   int chip = (int)dc.ChipIndex;
                   int channel = (int)dc.ChannelIndex;
                   ADCAmpl[card][chip][channel][a] = b;
                   PadAmpl[x][y][a] = b;
               }
            }
            else if (dc.ItemType==IT_DATA_FRAME){}
            else if (dc.ItemType==IT_END_OF_FRAME){}
            else if (dc.ItemType==IT_MONITORING_FRAME){}
            else if (dc.ItemType==IT_CONFIGURATION_FRAME){}
            else if (dc.ItemType==IT_SHORT_MESSAGE){}
            else if (dc.ItemType==IT_LONG_MESSAGE){}
            else if (evnum==ev && dc.ItemType==IT_TIME_BIN_INDEX){}
            else if (evnum==ev && dc.ItemType==IT_CHANNEL_HIT_HEADER){}
            else if (dc.ItemType==IT_DATA_FRAME){}
            else if (dc.ItemType==IT_NULL_DATUM){}
            else if (dc.ItemType==IT_CHANNEL_HIT_COUNT){}
            else if (dc.ItemType==IT_LAST_CELL_READ){}
            else if (dc.ItemType==IT_END_OF_EVENT){}
            else if (dc.ItemType==IT_PED_HISTO_MD){}
            else if (dc.ItemType==IT_UNKNOWN){}
            else if (dc.ItemType==IT_CHAN_PED_CORRECTION){}//printf("Type : 0x%x \n", dc.ItemType);
            else if (dc.ItemType==IT_CHAN_ZERO_SUPPRESS_THRESHOLD){}//printf("Type : 0x%x \n", dc.ItemType);
            else if (evnum>ev && evnum < 100000 ) {
#ifdef DEBUG
               cout << "done" << endl;
#endif
               done = false;
            } // dc.ItemType==IT_START_OF_EVENT
         } // dc.iscomplete
         } // datum decode
      } // read 1 short
   } // while  

   // Extract max from signals for display
   int nq=0;
   pTuplQ    = PyTuple_New(n::pads);
   pTuplAmp  = PyTuple_New(n::pads);
   pTuplTime = PyTuple_New(n::pads);
   pTuplWF   = PyTuple_New(n::pads);
   const int SIZE = n::samples;
   npy_intp dims[1]{SIZE};
   const int ND = 1;
   
   for (int q=0; q<n::pads; ++q) {
      double amp = -1;
      double time = 0;
      for (int ts=0; ts<n::samples; ++ts){
         //if (ADCvsTIME[q][ts] > 0) cout << "ADCvsTIME["<<q<<"]["<<ts<<"] ="<<ADCvsTIME[q][ts]<<endl;
	      if (ADCvsTIME[q][ts] > amp) {amp = ADCvsTIME[q][ts]; time = ts;}
      }
//    double amp = hADCvsTIME[q]->GetMaximum();
//    double time = double(hADCvsTIME[q]->GetMaximumBin());
      
      if (amp > -1) {
         indexA = PyLong_FromDouble(amp);
         if (!indexA) { fprintf(stderr, "Error index 1 \n");}
         if (PyTuple_SetItem(pTuplAmp, nq, indexA)<0) { fprintf(stderr, "Error index 2\n");}

         indexT = PyLong_FromDouble(time);
         if (!indexT) { fprintf(stderr, "Error index 3\n");}
         if (PyTuple_SetItem(pTuplTime, nq, indexT)<0) { fprintf(stderr, "Error index 4\n");}

         indexQ = PyLong_FromSize_t(q);
         if (!indexQ) { fprintf(stderr, "Error index 5\n");}
         if (PyTuple_SetItem(pTuplQ, nq, indexQ)<0) { fprintf(stderr, "Error index 6\n");}

         

         indexWF = PyArray_SimpleNewFromData(ND, dims, NPY_DOUBLE, (void *)ADCvsTIME[q]);
         if (!indexWF) { fprintf(stderr, "Error index 5\n");}
         if (PyTuple_SetItem(pTuplWF, nq, indexWF)<0) { fprintf(stderr, "Error index 6\n");}
         
         nq+=1;
      }
      //printf("pad %d amp %f time %f nq %d\n", q, amp, time, nq);
   }

   pTuplP    = PyTuple_New(1);
   indexP    = PyLong_FromSize_t(nq);
   if (!indexP) {
      fprintf(stderr, "Error index 7\n");
      return 0;
   }
   if (PyTuple_SetItem(pTuplP, 0, indexP)<0) {
      fprintf(stderr, "Error index 8\n");
      return 0;
   }

   printf("\n");
   if (nq > 0) {
      printf("Event %d \n",ev);
      if (pModule != NULL && pFunc != NULL) {
         if(pFunc && PyCallable_Check(pFunc)) {
            pArgs = PyTuple_New(5);
      
            /* pValue reference stolen here: */
            PyTuple_SetItem(pArgs, 0, pTuplP);
            PyTuple_SetItem(pArgs, 1, pTuplQ);
            PyTuple_SetItem(pArgs, 2, pTuplAmp);
            PyTuple_SetItem(pArgs, 3, pTuplTime);
            PyTuple_SetItem(pArgs, 4, pTuplWF);
            
            /* Python functioncalled here */
            pValue = PyObject_CallObject(pFunc, pArgs);
//          Py_DECREF(pArgs);
//          Py_DECREF(pTuplWF);
//          Py_DECREF(pTuplTime);
//          Py_DECREF(pTuplAmp);
//          Py_DECREF(pTuplQ);
//          Py_DECREF(pTuplP);
            if (pValue != NULL) {
                printf("Result of call: %ld\n", PyLong_AsLong(pValue));
         	     // Exit here if have ret val = 0
                if (PyLong_AsLong(pValue)==0) {
                    printf("Exit Analysis");
                    return 0;    
                }
//              Py_DECREF(pValue);
            }
            else {
               //Py_DECREF(pFunc);
               //Py_DECREF(pModule);
               PyErr_Print();
               fprintf(stderr,"Call failed\n");
               return 0;
            }
         }
         else {
             if (PyErr_Occurred())
                 PyErr_Print();
             fprintf(stderr, "Cannot find function \"%s\"\n", "python function");
             return 0;
         }
        //Py_XDECREF(pFunc); // in codice originale ... ma non rialloco ogni volta pFunc !!!
      }
      else {
         PyErr_Print();
         fprintf(stderr, "Analyze - Failed to load \"%s\"\n", "python module");
         return 0;
      }
   } else {
      printf("Skip Event %d \n",ev);
   }
   
   return ret;
}



int WriteEvent(int ev0, RootWriter& writer) {
   
   int ret = 1; // default = return and go to next event

   int ev = ev0; 
   //int ev = ev0 + firstEv -1; // to handle files with subscript =! 0
   if(ev0 % 1000 == 0) cout << "Event ev = " << ev << endl;
   //Initialize datum context
   DatumContext_Init(&dc, param.sample_index_offset_zs);
   // decodeEvent
   unsigned short datum;
   int err;

   // Initialize Event Variales
   for(int k=0;k<n::pads;k++) {
      for(int l=0;l<n::samples;l++) {
           ADCvsTIME[k][l] = 0;
      }
   }

   //Go to the event position in the file
   // eventPos[ev] is right after START_OF_EVENT of event (ev+1), hence we need to go back to eventPos[ev-1]
   if (ev0 - 1 < 0 || ev0 - 1 >= eventPos.size()) {
      fprintf(stderr, "Error: Invalid event index %d (eventPos size: %zu)\n", ev0 - 1, eventPos.size());
      return 0; // Exit if the index is out of bounds
   }
   fseek(param.fsrc, eventPos[ev0-1], SEEK_SET); 
   
   // Scan the file
   bool done = true;
   int evnum = -1;

   while (done) {
      // Read one short word
      if (fread(&datum, sizeof(unsigned short), 1, param.fsrc) != 1) {
         printf("\n");
         printf("*** End of file reached ***\n");
         done = false; // esci da while e disegna l'ultimo evento !
         ret = 0; // default = ritorna ed ese
      }
      else {
	
         fea.TotalFileByteRead += sizeof(unsigned short); 

         // Interpret datum
         if ((err = Datum_Decode(&dc, datum)) < 0) {
            printf("%d Datum_Decode: %s\n", err, &dc.ErrorString[0]);
            //done = true;
            done = false; 
         }
         else {
         // Decode
         if (dc.isItemComplete) {
            if (dc.ItemType==IT_START_OF_EVENT) {
               if (evnum >= 0) {
                  // We already read this event
                  done=false;
                  if (ev0 % 1000 == 0) cout << "Event " << evnum << " finished" << endl;
               } else {
                  evnum = (int) dc.EventNumber;
                  if (ev0 % 1000 == 0) cout << "start of event num (evnum) " << evnum << " ev= " << ev0 << endl;
               }
            }
            else if (dc.ItemType==IT_ADC_SAMPLE) {

               if (dc.ChannelIndex!=15 && 
                   dc.ChannelIndex!=28 &&
		             dc.ChannelIndex!=53 && 
		             dc.ChannelIndex!=66 && 
		             dc.ChannelIndex >2  && 
		             dc.ChannelIndex <79) {

                  // histo and display
                  int x = T2K.i(dc.CardIndex, dc.ChipIndex, daq.connector(dc.ChannelIndex));
                  int y = T2K.j(dc.CardIndex, dc.ChipIndex, daq.connector(dc.ChannelIndex));
                  int k = padNum(x, y);
                  int a = (int)dc.AbsoluteSampleIndex;
                  double b = (double)dc.AdcSample;

                  if(k<0 || k>=n::pads || a<0 || a>=n::samples) {
                     //fprintf(stderr, "Error: Invalid pad index %d or sample index %d\n", k, a);
                     continue; // Skip this iteration if indices are invalid
                  }
                  ADCvsTIME[k][a]=b;
               }
            }
            else if (dc.ItemType==IT_DATA_FRAME){}
            else if (dc.ItemType==IT_END_OF_FRAME){}
            else if (dc.ItemType==IT_MONITORING_FRAME){}
            else if (dc.ItemType==IT_CONFIGURATION_FRAME){}
            else if (dc.ItemType==IT_SHORT_MESSAGE){}
            else if (dc.ItemType==IT_LONG_MESSAGE){}
            else if (evnum==ev && dc.ItemType==IT_TIME_BIN_INDEX){}
            else if (evnum==ev && dc.ItemType==IT_CHANNEL_HIT_HEADER){}
            else if (dc.ItemType==IT_DATA_FRAME){}
            else if (dc.ItemType==IT_NULL_DATUM){}
            else if (dc.ItemType==IT_CHANNEL_HIT_COUNT){}
            else if (dc.ItemType==IT_LAST_CELL_READ){}
            else if (dc.ItemType==IT_END_OF_EVENT){}
            else if (dc.ItemType==IT_PED_HISTO_MD){}
            else if (dc.ItemType==IT_UNKNOWN){}
            else if (dc.ItemType==IT_CHAN_PED_CORRECTION){}//printf("Type : 0x%x \n", dc.ItemType);
            else if (dc.ItemType==IT_CHAN_ZERO_SUPPRESS_THRESHOLD){}//printf("Type : 0x%x \n", dc.ItemType);
         } // dc.iscomplete
         } // datum decode
      } // read 1 short
   } // while  

   //Adding the event to ROOT TTree
   //bool check = false;
   int active_pads = 0;
   for(int k=0;k<n::pads;k++) {
      int good_samples = 0;
      for(int l=0;l<n::samples;l++) {
         if(ADCvsTIME[k][l] != 0) {
            good_samples++;
            if(good_samples > 4){
               active_pads++;
               break;
            }
         }
      }
   }
   if(active_pads > 3) writer.AddEvent(ev0, ADCvsTIME);
   if (ev0 % 1000 == 0) cout << "Active pads -> " << active_pads << endl;
   
   return ret;
}

void SinglePassEventLoop(const char* output_dir) {
   //ROOT writer initialization
   std::string root_folder = output_dir;
   std::string root_extension = ".root";
   std::string input_filename = param.inp_file;
   size_t dot_pos = input_filename.rfind('.');
   if (dot_pos != std::string::npos) {
      input_filename = input_filename.substr(0, dot_pos);  // Remove extension from the file
   }
   std::string root_output_name = root_folder + input_filename + root_extension; //Output file name
   
   RootWriter writer(root_output_name);

    // Initialize DAQ, mapping, pads
    DAQ daq; 
    Mapping T2K; 
    Pads padPlane;
    daq.loadDAQ();
    T2K.loadMapping();
    padPlane.loadPadPlane(daq, T2K);

    // Initialize decoder and features
    param.sample_index_offset_zs = 4;
    DatumContext_Init(&dc, param.sample_index_offset_zs);
    Features_Clear(&fea);
    fseek(param.fsrc, 0, SEEK_SET);

    // Waveform buffer
    bool inEvent = false;
    uint32_t currEv = 0;

    unsigned short datum;
    while (fread(&datum, sizeof(datum), 1, param.fsrc) == 1) {
        fea.TotalFileByteRead += sizeof(unsigned short);
        int err = Datum_Decode(&dc, datum);
        if (err < 0) {
            fprintf(stderr, "Decoder error: %s\n", dc.ErrorString);
            break;
        }
        Features_Update(&fea, &param, &dc);
        if (!dc.isItemComplete) continue;
        
        if (dc.isItemComplete) {
    if (dc.ItemType == IT_START_OF_EVENT && dc.SourceType == SRC_TYPE_BACK_END) {
        if (inEvent) {
            // save the event once the previous is finished
            int active = 0;
            for (int p = 0; p < n::pads; ++p) {
                int cnt = 0;
                for (int s = 0; s < n::samples; ++s) {
                    if (ADCvsTIME[p][s] != 0 && ++cnt > 4) { active++; break; }
                }
            }
            
            if (currEv % 1000 == 0) cout << "Active pads -> " << active << endl;
            writer.AddEvent(currEv, ADCvsTIME);
        }
        // begin new event
        inEvent = true;
        currEv = dc.EventNumber;
        if(currEv % 1000 == 0) cout << "Writing ev num: " << currEv << endl;
        memset(ADCvsTIME, 0, sizeof(ADCvsTIME));
    }
    else if (dc.ItemType == IT_ADC_SAMPLE && inEvent) {
      if (dc.ChannelIndex!=15 && 
                   dc.ChannelIndex!=28 &&
		             dc.ChannelIndex!=53 && 
		             dc.ChannelIndex!=66 && 
		             dc.ChannelIndex >2  && 
		             dc.ChannelIndex <79) {
        int c = dc.ChannelIndex;
        int a = dc.AbsoluteSampleIndex;
        if (c >= 0 && c < geom::nPadx * geom::nPady && a >= 0 && a < n::samples) {
            int x = T2K.i(dc.CardIndex, dc.ChipIndex, daq.connector(c));
            int y = T2K.j(dc.CardIndex, dc.ChipIndex, daq.connector(c));
            int k = padNum(x, y);
            if (k >= 0 && k < n::pads)
                ADCvsTIME[k][a] = dc.AdcSample;
        }
      }
    }
}
    }
    writer.Close();
    printf("Single-pass processing finished.\n");
}
