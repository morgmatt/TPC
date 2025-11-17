#ifndef Globals_h
#define Globals_h

#include "fdecoder.h"
#include "datum_decoder.h"
#include "platform_spec.h"
#include "frame.h"

#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <fstream>

typedef enum _File_Format_List {
	FILE_FORMAT_ARC       = 0,
	FILE_FORMAT_MIDAS_T2K = 1
} File_Format_List;

typedef struct _Param {
	char inp_dir[120]; // Aggiunto a mano... Non c'e' piu` in structure recenti di Denis 
	char inp_file[120];
	char out_dir[120];
	FILE *fsrc;
	int  has_no_run;
	int  sample_index_offset_zs;
	int  ShowEventNumberChecks;
	int  ShowEventSizeChecks;
	int  FileFormat;
	bool  NoDrawpadPy=false;
} Param;

#endif
