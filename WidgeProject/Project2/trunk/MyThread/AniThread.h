
#ifndef __ANITHREAD_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __ANITHREAD_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CAniThread
{
	BOOL m_bUsingQPF;
	LONGLONG m_llQPFTicksPerSec;
	LONGLONG m_llLastElapsedTime;
	vector<ManagerInterface*> AniMamber;
	CThread hThread;
	HANDLE delayEvent;
	DWORD waittime;
	BOOL bLoopbreadk;
	//메니져 클래스 생성
	//메인 윈도우 이름
	HWND hWnd;
	//다이얼로그 이미지 저장소
	DlgRepoInterface* DlgRepository;
	//버튼 이미지 저장소
	ButRepoInterface* ButRepository;
	BOOL Done;
public:
	BOOL GetDone(){return Done;}
	//생성자
	CAniThread();
	//소멸자
	~CAniThread();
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
	void init(HWND hWnd, DlgRepoInterface* _DlgRepository,ButRepoInterface* _ButRepository);
	//애니메이션 세팅 시간 호출
	void step(float et);
	//그리기 호출
	void Draw();
	// 호출할 멤버 세팅
	void SetMamber(ManagerInterface* mem);
	void Loopbrack();
	void Release();
	//메시지 펌프(종료 시 메시지를 모두 삭제한다)
	int PeekAndPump();

};
#endif// __ANITHREAD_B7A15A9D01DC403996FC45F7F92F52D3_H__
