
#ifndef __THREADCLASS_H__
#define __THREADCLASS_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  MULTIEVENTSIZE	 7

#define  MULTI_WAIT0  WAIT_OBJECT_0
#define  MULTI_WAIT1  WAIT_OBJECT_0+1
#define  MULTI_WAIT2  WAIT_OBJECT_0+2
#define  MULTI_WAIT3  WAIT_OBJECT_0+3
#define  MULTI_WAIT4  WAIT_OBJECT_0+4
#define  MULTI_WAIT5  WAIT_OBJECT_0+5
#define  MULTI_WAIT6  WAIT_OBJECT_0+6

class CThreadClass
{
public:
	//持失切
	CThreadClass();
	BOOL Create_Thread(DWORD (WINAPI* Func)(PVOID is),PVOID is,BOOL bmulti=FALSE,DWORD waittime=1000, DWORD flag=CREATE_SUSPENDED);
	//社瑚切
	~CThreadClass(void);
	BOOL CloseThread(void);
	BOOL SetMultipleEvent(void);
	BOOL CloseMultipleEvent(void);
	void Suspend();
	void Resume();

	HANDLE hEndEvent;
	HANDLE hThread;
	HANDLE MultipleEvent[MULTIEVENTSIZE];
	BOOL bMulti;
	BOOL bSuspend;

	DWORD dwWaitTime;
	WORD resumecount;
};
#endif//#ifndef __THREADCLASS_H__