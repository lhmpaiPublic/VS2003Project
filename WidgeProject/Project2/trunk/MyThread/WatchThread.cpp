
#include "stdAfx.h"

#define ELAP 17
#define ELAP_OFF 14
#define MAXWAITTIME 16
#define MINWAITTIME 10
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CWatchThread::CWatchThread():
m_bUsingQPF(FALSE),
m_llQPFTicksPerSec(0),
m_llLastElapsedTime(0),
hThread(NULL),
delayEvent(NULL),
waittime(MAXWAITTIME),
bLoopbreadk(TRUE),
Done(FALSE)
{}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CWatchThread::~CWatchThread()
{
}
void CWatchThread::Release()
{
	hThread.WaitForThread();
	hThread.Release();
	if(delayEvent)
	{
		CloseHandle(delayEvent); delayEvent=NULL;
	}
}
void CWatchThread::Loopbrack()
{
	bLoopbreadk=FALSE;
	PeekAndPump();
}
//--------------------------------------------------------------
//|
//|초기화
//|
//---------------------------------------------------------------
void CWatchThread::init()
{
	InitnStartCheckElapsedTime();
	MakeThread();
}
void CWatchThread::MakeThread()
{
	delayEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
	hThread.Create(ThreadFunc,this,THREAD_PRIORITY_HIGHEST);
}
DWORD WINAPI CWatchThread::ThreadFunc(LPVOID param)
{
	CWatchThread* f=(CWatchThread*)param;
	f->ThreadLoop();
	return 0;
}
void CWatchThread::ThreadLoop()
{
	while (TRUE)
	{
		float et = GetElapsedTime();
		step(et);	Draw();
		if(bLoopbreadk==FALSE)
		{
			bLoopbreadk=TRUE; Done = TRUE; break;
		}
	}
}
int CWatchThread::PeekAndPump()
{
	static MSG msg;
	while(::PeekMessage(&msg,NULL,0,0,PM_REMOVE))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
		if(bLoopbreadk)
		{
			break;
		}
	}
	return 0;
}
void CWatchThread::InitnStartCheckElapsedTime()
{
	LARGE_INTEGER qwTicksPerSec, qwTime;
	m_bUsingQPF = (BOOL) (QueryPerformanceFrequency(&qwTicksPerSec)!=0);
	if(!m_bUsingQPF) return;
	m_llQPFTicksPerSec = qwTicksPerSec.QuadPart;
	QueryPerformanceCounter(&qwTime);
	m_llLastElapsedTime = qwTime.QuadPart;
}
float CWatchThread::GetElapsedTime(void)
{
	
	if(!m_bUsingQPF)
	{
		return -1.0;
	}
	_TIMEC::SetWait(delayEvent, waittime);
	LARGE_INTEGER qwTime;
	QueryPerformanceCounter(&qwTime);
	float fElapsedTime = (float)((double)(qwTime.QuadPart-m_llLastElapsedTime)/(double)m_llQPFTicksPerSec);
	if(((int)(fElapsedTime*1000)>=ELAP)&&(waittime>MINWAITTIME))
	{
		waittime-=1;
	}
	else if(((int)(fElapsedTime*1000)<ELAP_OFF)&&(waittime<MAXWAITTIME))
	{
		waittime+=1;
	}
	m_llLastElapsedTime = qwTime.QuadPart;
	return fElapsedTime;
}
void CWatchThread::step(float et)
{
	for(int steploop=0; steploop<(int)AniMamber.size(); steploop++)
	{
		AniMamber[steploop]->step(et);
	}
}
void CWatchThread::Draw()
{
	for(int drawloop=0; drawloop<(int)AniMamber.size(); drawloop++)
	{
		AniMamber[drawloop]->Draw();
	}
}
void CWatchThread::SetMamber(WatchInterface* mem)
{
	AniMamber.push_back(mem);
}