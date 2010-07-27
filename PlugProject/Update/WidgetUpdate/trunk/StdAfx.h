// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__E5D32F53_3CD4_4CC0_9691_7263C2BE8CE3__INCLUDED_)
#define AFX_STDAFX_H__E5D32F53_3CD4_4CC0_9691_7263C2BE8CE3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions
#include <afxdisp.h>        // MFC Automation classes
#include <afxdtctl.h>		// MFC support for Internet Explorer 4 Common Controls
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT

#define MYQ_ROOT "C:\\Program Files\\AnyMyQWidget\\"
#define MYQ_INIFILE "C:\\Program Files\\AnyMyQWidget\\MyQ.ini"
#define MYQ_AQ20ADEVICE_NAME "USB Smart Card Reader(AnyQuitous Co.,Ltd.)" // 드라이버가 인식된 상태

#include <windows.h>
#include <shlwapi.h>

#include <deque>
#include <vector>
#include <string>
#include <xstring>
using namespace std;


#ifdef _UNICODE
#define tstring wstring
#else
#define tstring string
#endif
#include "MyHelpClass/staticmyfile.h"
#include "MyHelpClass/FileHelpstatic.h"
#include "MyHelpClass/BIniFile.h"


//Plug 루트
#define MYQ_PLUGROOT "C:\\Program Files\\AnyQuitous\\PokoUSB\\"
//마이큐 루트
#define MYQ_ROOT "C:\\Program Files\\AnyMyQWidget\\"
//AQ20A드라이버(XP, VISTA)
#define MYQ_AQ20ADEVICE_NAME "USB Smart Card Reader(AnyQuitous Co.,Ltd.)" // 드라이버가 인식된 상태
//XP EMV드라이버
#define MYQ_EMVDEVICE_XPNAME "EMV Certified USB Smart Card Reader" //
//비스타 EMV드라이버
#define MYQ_EMVDEVICE_VISTANAME "Generic PC/SC Usb Smart Card Reader" //
//마이큐 풀패치
#define MYQ_INIFILE "C:\\Program Files\\AnyMyQWidget\\MyQ.ini"
//inf파일 풀패치
#define MYQ_PLUGINF "C:\\Program Files\\AnyQuitous\\PokoUSB\\version.inf"
//스래드 종료 유저 메시지
#define  WM_MYTHREADCLOSE	WM_USER+9
//버전풀패치 길이
#define  VERSION_LEN 13
//날짜 MAX 배열 크기
#define  MAX_DAT 32
//Plug Widget 경계 코드
#define  WIDGETPLUGPATITION		5000
//
#define  ONEKBYTE_BUF 1024

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__E5D32F53_3CD4_4CC0_9691_7263C2BE8CE3__INCLUDED_)
