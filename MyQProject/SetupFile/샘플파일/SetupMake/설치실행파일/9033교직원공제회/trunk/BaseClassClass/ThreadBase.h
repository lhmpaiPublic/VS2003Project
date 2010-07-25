#ifndef __HM_THREADBASE_H__
#define __HM_THREADBASE_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CThreadBase
{
public:
	//생성자
	CThreadBase(void);
	//소멸자
	virtual ~CThreadBase(void);
/***********************초기화 함수*****************************************/
	//초기화 함수
	virtual BOOL init();
	//dll이 로드 되면서 초기화 되어져야할 dlg 클래스
	virtual BOOL reinit();
/*************진행 함수**************************************************/
	virtual void step(BYTE et=0);
	virtual void Draw();
	virtual BOOL CallFunc(UINT flag);
/*************스래드**************************************************/
protected:
	unsigned int m_threadID;
	HANDLE m_hThread;
	BOOL m_IsStopped;
public:
	enum {RETN_OK, RETN_ERR, RETN_STOPPED};
	BOOL Start ();
	BOOL Stop ();
	DWORD GetThreadID () { return m_threadID; }
	DWORD GetExitCode () const;
	BOOL IsStopped () { return m_IsStopped; }
	BOOL IsRunning () { return m_hThread != NULL; }
protected:
	virtual unsigned int ThreadFunction() = 0;
	static unsigned int __stdcall ThreadStarter (void* PtrToInstance);
};
#endif//#ifndef __HM_THREADBASE_H__

/**************사용법 ****************************************************//*
class ThreadTest : public CThreadBase
{
protected:
    //반드시 정의 순수가상함수
	unsigned int ThreadFunction()
	{
		for(;;)
		{
			if (IsStopped())  return RETN_STOPPED;
		}
		return RETN_OK;
	}
}

ThreadTest pThread;
ThreadTest.Start();
소멸자 호출 시 스래드 종료
*//**********************************************************************/