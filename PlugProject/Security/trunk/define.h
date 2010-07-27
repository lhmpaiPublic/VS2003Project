/****************************************************************
created:	2006/11
filename: 	
file base:  
file ext:	h
author:		Studio EXO

purpose:	

********************************************************************/
#ifndef __DEFINE_H__
#define __DEFINE_H__


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
/***********************************************************************************************/
//단축 디파인 함수
#define SetEc(v,a)		{	int t=v&0x07; t++; int e=v>>3; e++; if(e>=a) e=0; v=(e<<3)|(t&0x07); 	}
#define SetEv(v,a)		{	int t=v&0x07; t++;  v=(a<<3)|(t&0x07); 	}
#define SetCc(v,a,t)		{	v=(a<<4)|(t&0x0f); 	}
#define ClampPlus(f,g,t)	{ if(f)	{ f+=t;	if (f<g) f=g;	} }
/*********************************************************************************************/

/***************************************************/
// 메시지 잘 받았다 NONE상태로 돌아가라
#define  SECU_OK		9
/*******************************************************************************/
//OnTimer 값 디파인 들이다
//명시적인 디파인으로 무신 값인지를 안다
//스마트 카드 를 찾고 찾았으면 접속을 하고  서버와 연결하여 업데이트를 받고 
//업데이트가 끝나면 메인창을 띄운다
#define  ONTM_DEVICECHANG_FIND_CONNECT		2
//윈도우창 HIDE 시킨다
#define  ONTM_WINHIDE               3
//바탕화면에 지저분하게 뜨는 창을 킬하는 곳이다 일정시간 동안 검사해서 죽인다
#define  ONTM_SMALLWIN_KILL			4
/*******************************************************************************/
#endif// __DEFINE_H__

/*
CRITICAL_SECTION cs;
InitializeCriticalSection,
DeleteCriticalSection,
EnterCriticalSection,
LeaveCriticalSection,
TryEnterCriticalSection 

*/