#include <windows.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <wchar.h>
#include <Setupapi.h>
#include <winuser.h>
#include <cfgmgr32.h>

#include "difxapi.h"

#pragma comment( lib, "difxapi.lib" )
#pragma comment( lib, "shell32.lib" )
#pragma comment( lib, "shlwapi.lib" )
#pragma comment( lib, "Setupapi.lib" )
#pragma comment( lib, "User32.lib")


#ifndef _ANYQ_SETUP_DLL_H_
#define _ANYQ_SETUP_DLL_H_


#define ANYQ_DLL extern "C" __declspec(dllimport)


ANYQ_DLL
BOOL
ANYQ_bInstall(
	PCHAR szTemp
	);

ANYQ_DLL
BOOL
ANYQ_Uninstall(
	BOOL	bTemp
	);

ANYQ_DLL
BOOL
ANYQ_bIsInstalled(
	PDWORD	dwStatus
	);

ANYQ_DLL
BOOL
ANYQ_bIsConnected();


//  ANYQ_bIsInstalled의 인자인 DWORD *로 리턴해주는 설치 상태값
//#define NOT_INSTALLED		0
//#define ONLY_INFORMATION	1		// MSP_Install 만 호출된 상태임 - 현재 사용 안 함!!
//#define INSTALLED			2		// MSP_Install이 호출되었고 드라이버가 정상적으로 설치된 상태임


#endif //_ANYQ_SETUP_DLL_H_