// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__E78DE5BF_4C0A_4B88_90E2_11D936440D5A__INCLUDED_)
#define AFX_STDAFX_H__E78DE5BF_4C0A_4B88_90E2_11D936440D5A__INCLUDED_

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
#define SERVER_ADD "202.158.145.89"
#define MEMORYID	0x0012F9C8
#define ANYQ_DEVICE_NAME "USB Smart Card Reader(AnyQuitous Co.,Ltd.)"
#define EMV_DEVICE_NAME "EMV Certified USB Smart Card Reader"
#include "staticmyfile.h"
#include "resource.h"		// main symbols
#include "PCSCControl.h"	// Added by ClassView
#include "SkinProgress.h"
#include <map>

struct _gMap
{
	char	cooper[12];
}*gMap;

extern BOOL g_bServer;
extern HANDLE g_hMap;
extern char* g_pSharedMemory;
extern STARTUPINFO   sInfo; 
extern BOOL bFindSmartCard;

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__E78DE5BF_4C0A_4B88_90E2_11D936440D5A__INCLUDED_)
