

#include "StdAfx.h"
#include "ThreadClass.h"


CThreadClass::CThreadClass(void):
bSuspend(0),
hThread(NULL),
hEndEvent(NULL),
dwWaitTime(0),
bMulti(FALSE)
{
	memset(MultipleEvent,NULL,sizeof(HANDLE)*MULTIEVENTSIZE);
}

CThreadClass::~CThreadClass(void)
{
	CloseThread();
}
BOOL CThreadClass::Create_Thread(DWORD (CALLBACK* Func)(PVOID is),PVOID is,BOOL bmulti,DWORD waittime, DWORD flag)
{
	if(MultipleEvent[0]==NULL)
	{
		DWORD ThreadId=NULL;	hThread=NULL;
		if(bmulti)
			SetMultipleEvent();
		else
			MultipleEvent[0]=CreateEvent(NULL, FALSE, FALSE, NULL);
		hEndEvent=CreateEvent(NULL, FALSE, FALSE, NULL);
		if(MultipleEvent[0]&&hEndEvent)
		{
			hThread = CreateThread(NULL, 0,Func, is, flag, &ThreadId);
			if(hThread)
			{
				if(flag==CREATE_SUSPENDED) bSuspend=TRUE;
				dwWaitTime=waittime;
				return TRUE;
			}
		}
	}
	return FALSE;
}

BOOL CThreadClass::CloseThread(void)
{
	if(MultipleEvent[0])
	{
		SetEvent(MultipleEvent[0]);		Resume();
		WaitForSingleObject(hEndEvent,INFINITE);
		CloseHandle(hEndEvent); hEndEvent=NULL;
		CloseMultipleEvent();
		CloseHandle(hThread); hThread=NULL;
		return TRUE;
	}
	return FALSE;
}
BOOL CThreadClass::SetMultipleEvent(void)
{
	for(int e=0; e<MULTIEVENTSIZE;e++)
	{
		MultipleEvent[e] = CreateEvent(NULL, FALSE, FALSE, NULL);
		if(!MultipleEvent[e])
			return FALSE;
	}
	bMulti=TRUE;
	return TRUE;
}
BOOL CThreadClass::CloseMultipleEvent(void)
{
	if(bMulti)
	{
		for(int e=0; e<MULTIEVENTSIZE;e++)
		{
			if(MultipleEvent[e])
			{
				CloseHandle(MultipleEvent[e]); MultipleEvent[e]=NULL;
			}
		}
	}
	return TRUE;
}
void CThreadClass::Suspend()
{
	if(bSuspend==FALSE)
	{
		if(hThread)
		{
			SuspendThread(hThread);
			bSuspend=TRUE;
			resumecount =0;
		}
	}
}
void CThreadClass::Resume()
{
	if(bSuspend==TRUE)
	{
		if(hThread)
		{
			ResumeThread(hThread);	
			bSuspend=FALSE;
		}
	}
}
