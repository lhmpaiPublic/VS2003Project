// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__A57A25A9_FAE8_11D5_81A8_00D0B790A174__INCLUDED_)
#define AFX_STDAFX_H__A57A25A9_FAE8_11D5_81A8_00D0B790A174__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers
#define MAIN_DLG_WIDTH 350
#define MAIN_DLG_HEIGHT 455
#define POP_DLG_SIZE 212
#define LISTBOX_BACK_COLOR RGB(230,231,232)
#define LISTBOX_TEXT_COLOR RGB(0,0,0)
//#define LISTBOX_TEXT_COLOR RGB(255,255,255)
//#define LISTBOX_SEL_COLOR RGB(150,150,150)
#define LISTBOX_SEL_COLOR RGB(253,247,223)
#define EDIT_TEXT_COLOR RGB(0,0,0)
#define POKO	  "C:\\Program Files\\AnyQuitous\\PokoUSB\\Poko.exe"
#define ANYQ_DEVICE_NAME "USB Smart Card Reader(AnyQuitous Co.,Ltd.)"
#define EMV_DEVICE_NAME "EMV Certified USB Smart Card Reader"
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
#include <vector>
#include <afxsock.h>		// MFC socket extensions
#include "LBListBox.h"
#include "PictureEx.h"
#include "Picture.h"
#include "HoverButton.h"
#define _ATL_APARTMENT_THREADED
extern COLORREF color; //=RGB(30,60,120);
//You may derive a class from CComModule and use it if you want to override
//something, but do not change the name of _Module
class CSVMassangerModule : public CComModule
{
public:
	LONG Unlock();
	LONG Lock();
	LPCTSTR FindOneOf(LPCTSTR p1, LPCTSTR p2);
	DWORD dwThreadID;
};
typedef struct _spos
{
	INT_PTR x;
	INT_PTR y;
	INT_PTR width;
	INT_PTR heigth;
}POS;
class PCSCControl;
//class CSVMassangerDlg;
#include "resource.h"
#include "TabResistDlg.h"	// Added by ClassView
#include "PinDlg.h"	// Added by ClassView
#include "PopSecurityDlg.h"	// Added by ClassView
#include "PopCardInfoDlg.h"	// Added by ClassView
#include "PopSecurityOptDlg.h"	// Added by ClassView
#include "PopCertiGuide.h"	// Added by ClassView
#include "SpeedMemoryDlg.h"
#include "SecurityPassDlg.h"
#include "SecurityDlg.h"
typedef struct _globaldata
{
	_globaldata():nDesktopWidth(0),nDesktopHeight(0),externpin(""),bAnyQ(0),bSmartM(FALSE),bSCCommunication(FALSE),Login(FALSE){	}
	//화면윈도우 넓이
	int nDesktopWidth;
	//화면 윈도우 높이
	int nDesktopHeight;
	//V231드라이버 인가
	BOOL bAnyQ;
	//스마트메모리인가
	BOOL bSmartM;
	//스마트카드가 통신할 준비가 준상태인가
	BOOL bSCCommunication;
	//로그인상태 구분
	BOOL Login;
	//pin
	CString externpin;
	//스마트메모리인가?
}GLDATA;

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__A57A25A9_FAE8_11D5_81A8_00D0B790A174__INCLUDED_)
