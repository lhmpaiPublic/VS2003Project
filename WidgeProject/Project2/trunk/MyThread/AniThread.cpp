
#include "stdAfx.h"
#define ELAP 17
#define ELAP_OFF 14
#define MAXWAITTIME 16
#define MINWAITTIME 13
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CAniThread::CAniThread():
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
CAniThread::~CAniThread()
{
}
#define  MAX_THREADCLOSETIME 5000
void CAniThread::Release()
{
	hThread.WaitForThread(MAX_THREADCLOSETIME);
	hThread.Release();
	for(int del=0; del<(int)AniMamber.size(); del++)
	{
		AniMamber[del]->releaseDlgManager();
		SAFEDELETE(AniMamber[del]);
	}
	if(delayEvent)
	{
		CloseHandle(delayEvent); delayEvent=NULL;
	}
}
void CAniThread::Loopbrack()
{
	bLoopbreadk=FALSE;
	PeekAndPump();
}
//--------------------------------------------------------------
//|
//|초기화
//|
//---------------------------------------------------------------
void CAniThread::init(HWND _hWnd, DlgRepoInterface* _DlgRepository,ButRepoInterface* _ButRepository)
{
	ButRepository=_ButRepository;
	DlgRepository = _DlgRepository;
	hWnd = _hWnd;
	CMainDlgManager* AniMainDlg=new CMainDlgManager;
	//서브메뉴 DLG 클래스 메니저
	CSubMenuDlgManager* SubMenuDlg=new CSubMenuDlgManager;
	AniMainDlg->initMainDlgManager(hWnd,DlgRepository);
	SubMenuDlg->initSubMenuDlgManager(hWnd,DlgRepository,ButRepository);
	SetMamber(static_cast<ManagerInterface*> (SubMenuDlg));
	SetMamber(static_cast<ManagerInterface*> (AniMainDlg));
	InitnStartCheckElapsedTime();
	MakeThread();
	AniMainDlg->ShowWin();
}
void CAniThread::MakeThread()
{
	delayEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
	hThread.Create(ThreadFunc,this,THREAD_PRIORITY_HIGHEST);
}
DWORD WINAPI CAniThread::ThreadFunc(LPVOID param)
{
	CAniThread* f=(CAniThread*)param;
	f->ThreadLoop();
	return 0;
}
void CAniThread::ThreadLoop()
{
	while (TRUE)
	{
		float et = GetElapsedTime();
		step(et);	Draw();
		if(bLoopbreadk==FALSE)
		{
			bLoopbreadk=TRUE;  Done = TRUE; break;
		}
	}
}
int CAniThread::PeekAndPump()
{
	int loopct=0;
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
void CAniThread::InitnStartCheckElapsedTime()
{
	LARGE_INTEGER qwTicksPerSec, qwTime;
	m_bUsingQPF = (BOOL) (QueryPerformanceFrequency(&qwTicksPerSec)!=0);
	if(!m_bUsingQPF) return;
	m_llQPFTicksPerSec = qwTicksPerSec.QuadPart;
	QueryPerformanceCounter(&qwTime);
	m_llLastElapsedTime = qwTime.QuadPart;
}
float CAniThread::GetElapsedTime(void)
{
	if(!m_bUsingQPF)
	{
		return -1.0;
	}
	DWORD wait = WaitForSingleObject(delayEvent, waittime);
	if(wait==WAIT_OBJECT_0)
	{
		//SetEvent(breakEvent);
	}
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
void CAniThread::step(float et)
{
	for(int steploop=0; steploop<(int)AniMamber.size(); steploop++)
	{
		AniMamber[steploop]->step(et);
	}
}
void CAniThread::Draw()
{
	for(int drawloop=0; drawloop<(int)AniMamber.size(); drawloop++)
	{
		AniMamber[drawloop]->Draw();
	}
}
void CAniThread::SetMamber(ManagerInterface* mem)
{
	AniMamber.push_back(mem);
}