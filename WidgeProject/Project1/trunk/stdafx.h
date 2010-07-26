// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#pragma once

// Change these values to use different versions
#define WINVER			0x0500
#define _WIN32_WINNT	0x0501
#define _WIN32_IE		0x0501

#include <atlbase.h>
#include <atlstr.h>
#include <atltypes.h>
#include <atlapp.h>

extern CAppModule _Module;

#define _WTL_NO_WTYPES
//#define _WTL_NO_CSTRING

#include <atlwin.h>
//#include <atlmisc.h>
#include <atlframe.h>
#include <atlcrack.h>
#include <atlctrls.h>
#include <atlctrlx.h>
#include <dbt.h>
#include <atlcoll.h>

#define  KM_BUF 1024
//4098 버퍼
#define  HKM_BUF	4096
//8192 버퍼
#define  EK_BUF	    8192

#include <vector>
#include <algorithm>

#include <atlimage.h> //CImage Class 사용
using namespace std;

#ifdef _UNICODE
#define tstring wstring
#else
#define tstring string
#endif 

#include "resource.h"
#include "myinterface/myinterface.h"
#include "StaticAPI/staticapi.h"
#include "SubControl/SubControl.h"
#include "scard/InitSCardinfo.h"
#include "Issue/Issuei.h"
#include "Encryption/Encryption.h"
#include "Graphic/Graphic.h"

#define END_MSG_MAP_EX	END_MSG_MAP
