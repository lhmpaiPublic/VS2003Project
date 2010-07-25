// stdafx.h : 잘 변경되지 않고 자주 사용하는
// 표준 시스템 포함 파일 및 프로젝트 관련 포함 파일이 
// 들어 있는 포함 파일입니다.

#pragma once

//<stdafx.h> 파일의 상단에
//#define _CRTDBG_MAP_ALLOC 
//를 추가하고,
//메모리 누수 탐지를 시작할 부분에
//_CrtSetDbgFlag ( _CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF );

#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN		// Windows 헤더에서 거의 사용되지 않는 내용을 제외시킵니다.
#endif

// 아래 지정된 플랫폼보다 우선하는 플랫폼을 대상으로 하는 경우 다음 정의를 수정하십시오.
// 다른 플랫폼에 사용되는 해당 값의 최신 정보는 MSDN을 참조하십시오.
#ifndef WINVER				// Windows 95 및 Windows NT 4 이후 버전에서만 기능을 사용할 수 있습니다.
#define WINVER 0x0500		// Windows 98과 Windows 2000 이후 버전에 맞도록 적합한 값으로 변경해 주십시오.
#endif

#ifndef _WIN32_WINNT		// Windows NT 4 이후 버전에서만 기능을 사용할 수 있습니다.
#define _WIN32_WINNT 0x0501 //0x0500		// Windows 98과 Windows 2000 이후 버전에 맞도록 적합한 값으로 변경해 주십시오.
#endif						

#ifndef _WIN32_WINDOWS		// Windows 98 이후 버전에서만 기능을 사용할 수 있습니다.
#define _WIN32_WINDOWS 0x0410 // Windows Me 이후 버전에 맞도록 적합한 값으로 변경해 주십시오.
#endif

#ifndef _WIN32_IE			// IE 4.0 이후 버전에서만 기능을 사용할 수 있습니다.
#define _WIN32_IE 0x0500	// IE 5.0 이후 버전에 맞도록 적합한 값으로 변경해 주십시오.
#endif

#define _ATL_CSTRING_EXPLICIT_CONSTRUCTORS	// 일부 CString 생성자는 명시적으로 선언됩니다.

// MFC의 공통 부분과 무시 가능한 경고 메시지에 대한 숨기기를 해제합니다.
#define _AFX_ALL_WARNINGS

#include <afxwin.h>         // MFC 핵심 및 표준 구성 요소
#include <afxext.h>         // MFC 익스텐션
#include <afxdisp.h>        // MFC 자동화 클래스

#include <afxdtctl.h>		// Internet Explorer 4 공용 컨트롤에 대한 MFC 지원
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// Windows 공용 컨트롤에 대한 MFC 지원
#endif // _AFX_NO_AFXCMN_SUPPORT
#define AnyQDllName "MyQDll.dll"
#include <afxole.h>
#include <map>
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

#include <afxadv.h>
#include <atlbase.h>
#include <atlcom.h>
#include <atlwin.h>

#include <atlimage.h>
#include <afxdlgs.h>
#include <windows.h>
#include <atlstr.h>

#include "MyHelpClass/staticmyfile.h"
#include "MyHelpClass/FileHelpstatic.h"
#include "MyHelpClass/DeviceInfostatic.h"
#include "MyHelpClass/Regstatic.h"
#include "MyHelpClass/MemDC.h"
#include "MyHelpClass/ImagePtr.h"
#include "MyHelpClass/FastPixel.h"
#include "MyHelpClass/BIniFile.h"

#include "HelpClass/HoverButton.h"
#include "HelpClass/LBListBox.h"
#include "HelpClass/SkinProgress.h"

#include "SmartCard/staticSmartCard.h"

#include "Graphic/staticGDI.h"
#include "Graphic/StaticAnimation.h"

#include "ImageClass/texture.h"

#include "TextFileLoader/TextFileLoader.h"

//#include "Encryption/SeedManager.h"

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
//#define MYQ_INIFILE "C:\\Program Files\\AnyMyQWidget\\MyQ.ini"
#define MYQ_INIFILE "./ImageTestMyQ.ini"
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
//1024 buff
#define  KM_BUF 1024
//4098 버퍼
#define  HKM_BUF	4096

#define  MAX_CLASS_NAME_LEN 32
#define  HARDWARE_ID "USB\\Vid_0471&Pid_040f"

//스마트카드 GUID
#define  GUID_SMARTCARDSTRING  L"{50DD5230-BA8A-11D1-BF5D-0000F805F530}"
//USB장치 GUID
#define USB_GUIDSTRING  L"{36FC9E60-C465-11CF-8056-444553540000}"
class CMyQWidgetModule : public CComModule
{
public:
	LONG Unlock();
	LONG Lock();
	LPCTSTR FindOneOf(LPCTSTR p1, LPCTSTR p2);
	DWORD dwThreadID;
};
