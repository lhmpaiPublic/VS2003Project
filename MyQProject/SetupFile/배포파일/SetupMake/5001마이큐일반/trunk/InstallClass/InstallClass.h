
#ifndef __INSTALLCLASS_H__
#define __INSTALLCLASS_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  WIDGETINSTALL_PROGRESSIMAGENUM  3
#define  INSTALL_PROGRESSIMAGENUM  5
#define  UNINSTALL_PROGRESSIMAGENUM  4
#define  ANYIMAGENUM  2

#define  PROGRESSIMAGECOUNT_MAX 9
#define  ANYMEMIMAGECOUNT_MAX 30
#define  ANYMYQIMAGECOUNT_MAX 32
#define  IMAGELOCALPOSNUM	4

#define  PROGRESS_LOOPTIME   150
#define  ANYMEM_LOOPTIME   150
#define  ANYMYQ_LOOPTIME   45

#include "InstallClassManager.h"
#include "InstallSetupDlg.h"
#include "UnInstallSetupDlg.h"

enum DRIVERINSTALL
{
	DRIVER_FILECOPY,
	DRIVER_DELETEDIRECTORY,
	DRIVER_INSTALL,
	DRIVER_UNINSTALL,
	DRIVER_CONNECTED,
	DRIVER_SCARDSERVICE,
	DRIVER_STATUS,
	DRIVER_DEFAULT,
	DRIVER_LOADLIBRARY
}; 

enum DRIVERFIND
{
	NOT_INSTALLED,
	ONLY_INFORMATION,
	INSTALLED,
	DEFAULT
};

enum IMAGEPOS
{
	SKINMAIN,
	PROGRESS,
	ANY_MEM,
	ANY_MYQ
}; 
enum MENUIMAGE
{
	LOAD_1,
	LOAD_2,
	LOAD_3,
	LOAD_4,
	LOAD_5
}; 

//
#define  ONEKBYTE_BUF 1024
//애니쿼터스 드라이버 장치관리자 네임
#define MYQ_AQ20ADEVICE_NAME "USB Smart Card Reader(AnyQuitous Co.,Ltd.)" // 드라이버가 인식된 상태
#define MYQ_USBICC_NAME "USBICC (PreRelease Driver)" // 드라이버가 인식된 상태
#endif //__INSTALLCLASS_H__