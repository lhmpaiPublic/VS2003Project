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

#include <atlbase.h>
#include <atlstr.h>
//#define _WTL_NO_WTYPES
#include <atltypes.h>
#include <atlapp.h>


extern CAppModule _Module;

#include <atlwin.h>
#include <atlcrack.h>
#include <atlframe.h>
#include <atlctrls.h>
#include <atldlgs.h>

#include <atlcoll.h>
#include <dbt.h>

#include <vector>
#include <algorithm>
#include <atlimage.h> //CImage Class »ç¿ë
using namespace std;

#include "resource.h"
#include "InfiniteGlobal/InfiniteGlobal.h"
#include "interface/interface.h"
#include "StaticAPI/staticapi.h"
#include "BaseClass/BaseClass.h"
#include "Graphic/Graphic.h"
#include "MathAPI/MathAPI.h"
#include "ResDll/ResDll.h"
#include "Repository/Repository.h"
#include "LinkApi/LinkApi.h"
#include "SubControl/SubControl.h"
#include "DialogGdi/DialogGdi.h"
#include "SubDialog/SubDialog.h"
#include "WatchGdi/WatchGdi.h"
#include "Manager/Manager.h"
#include "MyThread/MyThread.h"



