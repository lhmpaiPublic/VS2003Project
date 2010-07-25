
#ifndef __INSTALLCLASS_H__
#define __INSTALLCLASS_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  WIDGETINSTALL_PROGRESSIMAGENUM  3

#define  PROGRESSIMAGECOUNT_MAX 32

#define  PROGRESS_LOOPTIME   150

#include "InstallClassManager.h"


#define  IMAGELOCALPOSNUM	2
enum IMAGEPOS
{
	SKINMAIN,
	UPDATEANI,
}; 

//
#define  ONEKBYTE_BUF 1024
//애니쿼터스 드라이버 장치관리자 네임
#define MYQ_AQ20ADEVICE_NAME "USB Smart Card Reader(AnyQuitous Co.,Ltd.)" // 드라이버가 인식된 상태
#endif //__INSTALLCLASS_H__