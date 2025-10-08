/*******************************************************************************
                             PandaX-III / T2K-II
                             ___________________

File:        midas_reader.c

Description: Decoder of binary data files recorded in MIDAS format.


Author:      D. Calvet,        denis.calvetATcea.fr


History:
September 2019    : created

*******************************************************************************/

#include "midas_reader.h"

/*******************************************************************************
MidasEventHeaderClear
*******************************************************************************/
void MidasEventHeaderClear(MidasEventHeader *meh)
{
	meh->data_size     = 0;
	meh->event_id      = 0;
	meh->serial_number = 0;
	meh->time_stamp    = 0;
	meh->trigger_mask  = 0;
}

/*******************************************************************************
MidasAllBankHeaderClear
*******************************************************************************/
void MidasAllBankHeaderClear(MidasAllBankHeader *mabh)
{
	mabh->data_size = 0;
	mabh->flags     = 0;
}

/*******************************************************************************
MidasBank32HeaderClear
*******************************************************************************/
void MidasBank32HeaderClear(MidasBank32Header *mbh)
{
	sprintf(mbh->name, "n/a");
	mbh->data_size = 0;
	mbh->type      = 0;
}

/*******************************************************************************
MidasContextClear
*******************************************************************************/
void MidasContextClear(MidasContext *mc)
{
	mc->DataFile           = (FILE*) -1;
	mc->BytesRead          = 0;
	mc->EventHeaderFound   = 0;
	mc->AllBankHeaderFound = 0;
	mc->Bank32HeaderFound  = 0;
	mc->YieldBankDecode    = 0;
	sprintf(mc->ErrorString, " ");
	MidasEventHeaderClear(&mc->Meh);
	MidasAllBankHeaderClear(&mc->Mabh);
	MidasBank32HeaderClear(&mc->Mbh);
}

/*******************************************************************************
MidasEventHeaderPrint
*******************************************************************************/
void MidasEventHeaderPrint(MidasEventHeader *meh)
{
	printf("*** Midas Event Header:\n"); 
	printf("Event ID        = 0x%04x     (%d)\n", meh->event_id, meh->event_id);
	printf("Trigger Mask    = 0x%04x     (%d)\n", meh->trigger_mask, meh->trigger_mask);
	printf("Serial Number   = 0x%08x (%d)\n", meh->serial_number, meh->serial_number);
	printf("Time Stamp      = 0x%08x (%d)\n", meh->time_stamp, meh->time_stamp);
	printf("Event Data Size = 0x%08x (%d)\n", meh->data_size, meh->data_size);
	printf("\n");
}

/*******************************************************************************
MidasAllBankHeaderPrint
*******************************************************************************/
void MidasAllBankHeaderPrint(MidasAllBankHeader *mabh)
{
	printf("*** Midas All Bank Header:\n");
	printf("All Bank Data Size = 0x%08x (%d)\n", mabh->data_size, mabh->data_size);
	printf("Flags              = 0x%08x (%d)\n", mabh->flags, mabh->flags);
	printf("\n");
}

/*******************************************************************************
MidasBank32HeaderPrint
*******************************************************************************/
void MidasBank32HeaderPrint(MidasBank32Header *mbh)
{
	printf("*** Midas Bank32 Header:\n"); 
	printf("Bank Name = %c%c%c%c\n", mbh->name[0], mbh->name[1], mbh->name[2], mbh->name[3]);
	printf("Data Size = 0x%08x (%d)\n", mbh->data_size, mbh->data_size);
	printf("Type      = 0x%08x (%d)\n", mbh->type, mbh->type);
	printf("\n");
}

/*******************************************************************************
MidasGetEventHeader
*******************************************************************************/
int MidasGetEventHeader(MidasContext *mc)
{
	// Try to read MIDAS event header
	if (fread(&(mc->Meh), sizeof(MidasEventHeader), 1, mc->DataFile) != 1)
	{
		sprintf(mc->ErrorString, "read MidasEventHeader failed");
		return(-1);
	}
	else
	{
		mc->EventHeaderFound = 1;
		mc->BytesRead += sizeof(MidasEventHeader);
	}

	MidasEventHeaderPrint(&(mc->Meh));

	return(0);
}

/*******************************************************************************
MidasGetAllBankHeader
*******************************************************************************/
int MidasGetAllBankHeader(MidasContext *mc)
{
	// Try to read MIDAS all bank header
	if (fread(&(mc->Mabh), sizeof(MidasAllBankHeader), 1, mc->DataFile) != 1)
	{
		sprintf(mc->ErrorString, "read MidasAllBankHeader failed");
		return(-1);
	}
	else
	{
		mc->AllBankHeaderFound = 1;
		mc->BytesRead += sizeof(MidasAllBankHeader);
	}

	MidasAllBankHeaderPrint(&(mc->Mabh));

	return(0);
}

/*******************************************************************************
MidasGetBank32Header
*******************************************************************************/
int MidasGetBank32Header(MidasContext *mc)
{
	// Try to read MIDAS bank header
	if (fread(&(mc->Mbh), sizeof(MidasBank32Header), 1, mc->DataFile) != 1)
	{
		sprintf(mc->ErrorString, "read MidasBank32Header failed");
		return(-1);
	}
	else
	{
		mc->Bank32HeaderFound = 1;
		mc->BytesRead += sizeof(MidasBank32Header);
	}

	MidasBank32HeaderPrint(&(mc->Mbh));

	return(0);
}

/*******************************************************************************
MidasGetOdbDump
*******************************************************************************/
int MidasGetOdbDump(MidasContext *mc)
{
	char str[81];
	int  read_left, try_read;
	
	printf("*** Midas ASCII ODB Dump (%d bytes):\n", mc->Meh.data_size);

	sprintf(str, " ");

	// Try to read ODB Dump
	read_left = mc->Meh.data_size;
	while (read_left)
	{
		if (read_left > 80)
		{
			try_read = 80;
		}
		else
		{
			try_read = read_left;
		}

		// Try to read one line of MIDAS ODB ASCII dump
		if (fread(&(str[0]), try_read, 1, mc->DataFile) != 1)
		{
			sprintf(mc->ErrorString, "read Midas ODB ASCII Dump failed for %d bytes.", try_read);
			return(-1);
		}
		else
		{
			mc->BytesRead += try_read;
			str[try_read] = '\0';
			//printf("%s", str);
			read_left = read_left - try_read;
		}
	}

	printf("*** Midas ODB Dump End.\n\n");

	mc->EventHeaderFound = 0;
	MidasEventHeaderClear(&mc->Meh);
	
	return(0);
}

/*******************************************************************************
MidasSkipBank
*******************************************************************************/
int MidasSkipBank(MidasContext *mc)
{
	fseek(mc->DataFile, mc->Mbh.data_size, SEEK_CUR);

	mc->Bank32HeaderFound = 0;
	MidasBank32HeaderClear(&mc->Mbh);

	return(0);
}

/*******************************************************************************
MidasReadFile
*******************************************************************************/
int MidasReadFile(MidasContext *mc)
{
	int err;
	
	mc->BytesRead = 0;

	// See if we need to scan MIDAS header
	if (mc->EventHeaderFound == 0)
	{
		if ((err = MidasGetEventHeader(mc)) < 0)
		{
			return (err);
		}
	}

	// See if the MIDAS header is an ASCII dump of ODB
	if (mc->Meh.trigger_mask == TRGMSK_ASCII_ODB)
	{
		if ((err = MidasGetOdbDump(mc)) < 0)
		{
			return (err);
		}
	}

	// See if we need to scan MIDAS All bank header
	else if (mc->AllBankHeaderFound == 0)
	{
		if ((err = MidasGetAllBankHeader(mc)) < 0)
		{
			return (err);
		}
	}
	// See if we need to scan MIDAS bank header
	else if (mc->Bank32HeaderFound == 0)
	{
		if ((err = MidasGetBank32Header(mc)) < 0)
		{
			return (err);
		}
	}
	else
	{

	}

	if (mc->Bank32HeaderFound == 1)
	{
		fseek(mc->DataFile, 4, SEEK_CUR);
		mc->YieldBankDecode = 1;
	}

	return(0);
}

