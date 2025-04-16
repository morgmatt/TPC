/*******************************************************************************
                             PandaX-III / T2K-II
                             ___________________

File:        midas_reader.h

Description: Header file for decoder of binary data files recorded in MIDAS format.


Author:      D. Calvet,        denis.calvetATcea.fr


History:
September 2019    : created

*******************************************************************************/

#ifndef MIDAS_READER_H
#define MIDAS_READER_H

#include <stdio.h>

#define BEGIN_OF_RUN     0x8000
#define END_OF_RUN       0x8001
#define T2K_MESSAGE      0x8002
#define TRGMSK_ASCII_ODB 0x494D

// Midas Event Header (stored in Little Endian)
typedef struct _MidasEventHeader {
	unsigned short event_id;       // event ID starting from one
	unsigned short trigger_mask;   // hardware trigger mask
	int            serial_number;  // serial number starting from one
	int            time_stamp;     // time of production of event
	int            data_size;      // size of event in bytes w/o header
} MidasEventHeader;

// Midas All Bank Header (stored in Little Endian)
typedef struct _MidasAllBankHeader {
	int  data_size; // < Size in bytes
	int  flags;     // < internal flag
} MidasAllBankHeader;

// Midas Bank 32 (stored in Little Endian)
typedef struct _MidasBank32Header {
	char name[4];    // 
	int  type;       //
	int  data_size;  // size of event in bytes w/o header
} MidasBank32Header;

typedef struct _MidasContext {
	FILE                *DataFile;          // Data file
	int                 BytesRead;          // Number of bytes read at current iteration
	int                 EventHeaderFound;   // Indicates MIDAS Header found
	int                 AllBankHeaderFound; // Indicates MIDAS All Bank Header found
	int                 Bank32HeaderFound;  // Indicates MIDAS Bank Header found
	int                 YieldBankDecode;    // Indicates that bank content is decoded externally 
	MidasEventHeader    Meh;                // Midas Event Header 
	MidasAllBankHeader  Mabh;               // Midas All Bank Header
	MidasBank32Header   Mbh;                // Midas Bank 32 Header
	char                ErrorString[256];   // Error string
} MidasContext;

void MidasContextClear(MidasContext *mc);
int MidasReadFile(MidasContext *mc);

#endif
