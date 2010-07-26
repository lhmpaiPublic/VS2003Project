
#ifndef __WATCHTHREAD_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __WATCHTHREAD_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CWatchThread
{
	BOOL m_bUsingQPF;
	LONGLONG m_llQPFTicksPerSec;
	LONGLONG m_llLastElapsedTime;
	vector<WatchInterface*> AniMamber;
	CThread hThread;
	HANDLE delayEvent;
	DWORD waittime;
	BOOL bLoopbreadk;
	BOOL Done;
public:
	BOOL GetDone(){return Done;}
	//생성자
	CWatchThread();
	//소멸자
	~CWatchThread();
	//애니메이션 루프 타임 체크
	void InitnStartCheckElapsedTime();
	float GetElapsedTime(void);
	//스래드 생성
	void MakeThread();
	// 스래드 함수
	static DWORD WINAPI ThreadFunc(LPVOID param);
	//스래드 호출 함수
	void ThreadLoop();
	//초기화
	void init();
	//애니메이션 세팅 시간 호출
	void step(float et);
	//그리기 호출
	void Draw();
	// 호출할 멤버 세팅
	void SetMamber(WatchInterface* mem);
	void Release();
	void Loopbrack();
	//메시지 펌프(종료 시 메시지를 모두 삭제한다)
	int PeekAndPump();
};
#endif// __WATCHTHREAD_B7A15A9D01DC403996FC45F7F92F52D3_H__
