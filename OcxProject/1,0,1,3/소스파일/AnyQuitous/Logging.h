#ifndef __LOGGING_H__
#define __LOGGING_H__

#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <io.h>
#include <time.h>

#include "Structure.h"
#include "Define.h"

/************************************************************************************************/
/* Logging ÇÔ¼ö																					*/
/************************************************************************************************/
void Logging_Start();
void Logging_Input(BYTE sjobcode, BYTE * sdata, int ssize);
void Logging_Output(BYTE rjobcode, BYTE * rdata);
void Logging_End();
BOOL Logging_OpenFile();
BOOL Logging_CloseFile();
BOOL Logging_CreateFolder(LPCTSTR szFolder);
void Logging_Logging(char *szData, BOOL startLine);
void Logging_Logging(int Number);
void Logging_DeleteFileBefore(char *strDirectoryChild, int nDays);
BOOL Logging_SetFileName(BYTE * FileName);
void Logging_PrintBytes(BYTE *szData, short length);
void Logging_Printf(BOOL startLine, const char *format, ...);
void Logging_Printh(BOOL startLine, void *szMessage, void *szData, int length);
void Logging_Printh(BOOL startLine, void * szData, int length);

void Util_Decompress(BYTE *bySource, BYTE *byDestination, int byCount);
void Util_FileTimeToDay(FILETIME fst, DWORD *nDays);
#endif