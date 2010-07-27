#ifndef __STRUCTURE_H__
#define __STRUCTURE_H__

#include "define.h"


typedef struct stCARDPACKET
{
	BYTE	Class;
	BYTE	Command;
	BYTE	P1;
	BYTE	P2;
	int		Lc;
	BYTE	byInData[MAX_INPUT];
	int		Le;
	BYTE	byOutData[MAX_OUTPUT];
	WORD	SW;
	BYTE	SW1;
	BYTE	SW2;
	WORD	mResult;
	char	strResult[4];
	char	Case;
} CARDPACKET;

/************************************************************************************************/
/* LOGGING ฐüทร																					*/
/************************************************************************************************/
typedef struct stCLOGGING
{
    HANDLE      mhLogFile;						// Handle for log file
	BYTE		mstrFileName[MAX_FILE_LEN];
} CLOGGING;

#endif