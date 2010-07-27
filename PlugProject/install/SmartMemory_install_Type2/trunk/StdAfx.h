// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__EF925A8A_70C8_44A1_8D41_AB9A8B3BA3D3__INCLUDED_)
#define AFX_STDAFX_H__EF925A8A_70C8_44A1_8D41_AB9A8B3BA3D3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#define DEVICE_NAME "JCOP41V231" // 드라이버가 안깔린 상태
#define VISTA_DEVICE_NAME "USB 스마트 카드 판독기" // 드라이버가 안깔린 상태
#define AFTER_DEVICE_NAME "USB Smart Card Reader(AnyQuitous Co.,Ltd.)" // 드라이버가 인식된 상태
#define POKO	  "C:\\Program Files\\AnyQuitous\\PokoUSB\\Poko.exe"

#define AQ_DRIVER_EXE "AQ_DRIVER_INSTALL.exe"
#define AQ_PLUG_EXE "AQ_PLUG_INSTALL.exe"


#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions
#include <afxdisp.h>        // MFC Automation classes
#include <afxdtctl.h>		// MFC support for Internet Explorer 4 Common Controls
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT

#include <atlbase.h>
#include <atlcom.h>
#include <atlwin.h>
#include <atlimage.h>

#include <winscard.h>
#include <Dbt.h>
#include "HoverButton.h"
#include "staticmyfile.h"
#include "PCSCControl.h"
#include "ThreadClass.h"
#include <map>
extern STARTUPINFO   sInfo; 
extern CHAR COOPER[12];
extern CString RegSetting;

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__EF925A8A_70C8_44A1_8D41_AB9A8B3BA3D3__INCLUDED_)
