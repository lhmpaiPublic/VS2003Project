// stdafx.cpp : source file that includes just the standard includes
//	Tray.pch will be the pre-compiled header
//	stdafx.obj will contain the pre-compiled type information

#include "stdafx.h"

BOOL g_bServer=TRUE;
HANDLE g_hMap=NULL;
char* g_pSharedMemory=NULL;
STARTUPINFO   sInfo; 
BOOL bFindSmartCard=FALSE;