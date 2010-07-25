#include "stdAfx.h"
#include "ThreadBase.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//생성자
CThreadBase::CThreadBase(void):
m_threadID(-1),
m_hThread(NULL),
m_IsStopped(FALSE)
{
}
//소멸자
CThreadBase::~CThreadBase(void)
{
	Stop();
}
/***************초기화 함수******************************************************/
BOOL CThreadBase::init()
{
	return TRUE;
}
BOOL CThreadBase::reinit()
{
	return TRUE;
}
/***********************진행 함수***********************************************/
void CThreadBase::step(BYTE et)
{
}
void CThreadBase::Draw()
{
}
BOOL CThreadBase::CallFunc(UINT flag)
{
	return FALSE;
}
/***********************스래드***********************************************/
BOOL CThreadBase::Start ()
{
	m_IsStopped = FALSE;
	if (IsRunning ()) return TRUE;
	if (m_hThread != NULL) ::CloseHandle (m_hThread);
	m_hThread = (HANDLE)_beginthreadex (NULL,0, &ThreadStarter, this, 0, &m_threadID);
	if (m_hThread == 0)
	{
		m_threadID = -1;
		return FALSE;
	}
	return TRUE;
}

BOOL CThreadBase::Stop ()
{
	if (!IsRunning ()) return TRUE;
	::CloseHandle (m_hThread);
	m_IsStopped = TRUE;
	m_threadID = -1;    
	m_hThread = NULL;
	return TRUE;
}

DWORD CThreadBase::GetExitCode () const
{
	DWORD dwExitCode;
	BOOL exit=TRUE;
	::GetExitCodeThread (m_hThread, &dwExitCode);
	if(dwExitCode==STILL_ACTIVE)
	{
		_SFILE::logfile("쓰래드 실행중..");	
		exit=FALSE;
	}
	if(exit)
	{
		_SFILE::logfile("쓰래드 종료상태");	
	}
	return dwExitCode;
}

unsigned int __stdcall CThreadBase::ThreadStarter (void* PtrToInstance)
{
	CThreadBase *pInstance = reinterpret_cast<CThreadBase*>(PtrToInstance);
	unsigned iRetCode = pInstance->ThreadFunction();
	pInstance->Stop ();
	_endthreadex(iRetCode);
	return iRetCode;
}