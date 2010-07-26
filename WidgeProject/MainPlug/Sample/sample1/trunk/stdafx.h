// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#pragma once

// Change these values to use different versions
#define WINVER		0x0500
#define _WIN32_WINNT	0x0501
#define _WIN32_IE	0x0501
#define _RICHEDIT_VER	0x0200

#define _WTL_NO_WTYPES

#include <atlbase.h>
#include <atltypes.h>
#include <atlapp.h>

extern CAppModule _Module;

#include <atlwin.h>
#include <atlframe.h>
#include <atlctrls.h>
#include <atldlgs.h>
#include <atlcrack.h>

#include <atlimage.h>
#include <atlcomcli.h>
#include <atlcom.h>
#include <comutil.h>
#include <atlstr.h>

#define  KM_BUF 1024
//4098 버퍼
#define  HKM_BUF	4096
//8192 버퍼
#define  EK_BUF	    8192

#include <vector>
#include <algorithm>
using namespace std;
#include "StaticAPI/staticapi.h"
#include "resource.h"
#include "ImageHelp/ImageHelp.h"
#include "Subclassing/Subclassing.h"
#include "myinterface/myinterface.h"
#include "scard/InitSCardinfo.h"
#include "Singleton/Singleton.h"
