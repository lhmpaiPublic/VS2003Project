
#ifndef __GLOBAL_H__
#define __GLOBAL_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//스마트 메모리의 메모리 장치가 빠졋을때 오는 값
#define  ZM_EMPTY " ( Z )       0MB"

#define  SECTOR_TOTAL		1
#define  SECTOR_PUBLIC		2
#define  SECTOR_SECURITY	3

#define  DRIVER_CDROM		0
#define  DRIVER_DISK		1

#define  UDLLSTEPFLAGE_WINKILL	0x0001

#include "CUSBLib.h"
#include <vector>
class CDLLWrapper;
class CProgreessDlg;
class CUDLLControl
{
public:
	//생성자
	CUDLLControl(void);
	//소멸자
	~CUDLLControl(void);
	//클래스 초기화 및 UDLL 초기화 인수 설정
	//UDLL 찾아 로드하고 칩이 올라온 데이타가 있는가를 검사한다
	BOOL CreateUSB_UDLL();
	//올라온 데이타를 저장한다
	BOOL ConnectDevice();
	vector<CString> DeviceString;
	CString bkDeviceString;

	//CD:DRIVER_CDROM(dcrom), DISK:DRIVER_DISK(메모리)
	BOOL GetDriverRoot(BYTE root, char& letter);

	//스마트카드 연결한다
	BOOL SPortEnable();
	//스마트카드를 끊는다
	BOOL SPortDisable();
	//SPortDisable 기능 중인가?
	BOOL bSPortDisable;

	//패스워드를 바꾼다
	BOOL ChangePW(CString oldpw, CString newpw,	BOOL bhint=FALSE);
	//메로리 로그인한다
	BOOL MemoryLogIn(CString pw);
	//메모리 로그아웃한다
	BOOL MemoryLogOut();

	//RefreshFile
	void RefreshFileSystem();

	//선택된 스마트메모리가 CDROM또는 public2영역이 잡혀 있는가 
	void SectorKind();
	//메모리 안전하게 제거하기 함수
	void SafetyRemoval();

	//메모리창을 지운다
	BOOL KillMemoryWindow(void);

	void stepLoop(BYTE et=0);

	//메모리 포맷 public, security 영역 교환 설정 할수 있다
	void Memory_Format(DWORD bootflag,DWORD partop, DWORD Quick,DWORD totalszie,DWORD publicsize, DWORD securitysize,LPCSTR pass) ;

	//클래스의 포인터 변수 // 포인터를 잡은  이유는 해더파일에 설정할경우 중복 선언을 피하기 위해서 
	CDLLWrapper* m_wrapper;
	void *m_devptr; //함수포인터  //자신의 회사 USB메모리 모듈에 대한 것일 가능성 있음

	BYTE devcnt;  //총 메모리 디바이스 갯수

	//프로그래스바
	CProgreessDlg* pProgress;
	BOOL bMemoryFormat;
	BOOL bMemLogin;

	BOOL bSportUrl;
	BOOL GetSPort();
	//토탈 메모리량
	DWORD TotalMemory;
	DWORD SecurityMemory;
	DWORD PublicMemory;

	//섹터kind(종류)
	CString strSectorKind;
	void DlgClose();
	void ShowProgress();
	void Fomat_Progress();
	//메모리타입인가?
	BOOL IsMemory();

	//섹터 flag:SECTOR_TOTAL(토탈메모리), SECTOR_PUBLIC(Public 메모리), SECTOR_SECURITY(Security 메모리)
	//플래그에 따른 영역의 크기를 가지고 온다
	BOOL GetSectorNum(int flag, DWORD& size);

	//각각 섹터의 크기를 구한다
	BOOL AllSectorRescue(void);

	//오토런이 있는가
	BOOL SectorCDROM(void);
	//오토 패스 설정 함수
	BOOL AutoChangePW(CString at);
	BOOL AutoPassworld(BOOL bIn=FALSE);

	//CDROM 영역을 Show, Hide 시킨다
	BOOL CdromShowHide(int flag);
	
	void SetKillMemoryWindow(void);
	//메모리 윈도우 죽이는 변수
	int winkilltime;

	//보안설정 메모리 상태인가 판단
	BOOL Memory_Securityset(void);

	//윕컨트롤 함수
	BOOL ReciveWebCashData(CString redata, LPTSTR senddata);
	//
	BOOL SportDEable(char a);

	//UT165, UT169장치 갯수
	BYTE MemoryControlNum();

	// 보안설정 메모리로 전환
	BOOL ChangeSecuritySector(HWND hwnd, BOOL bSet);
	DWORD dwFormatTime;
	// 포맷 스래드 데이타
	Format_Param m_param;
	Thread_Param m_thread_param;
	static UINT ThreadFunc(LPVOID ThreadArg);
    static CUDLLControl* UDLL;

	void TESTUDLL();

	//디바이스를 선택한다
	BOOL SelectUTControl();

	//스래드 객체
	//윈스래드 객체
	CWinThread* pThread;
	//스래드 this 루프
	BOOL ThreadLoop();
	//스래드 설정
	void SetThread();
	//스래드 제거
	void StopThread();
	//스래드 함수
	static UINT MemThreadProc(LPVOID param);
	//스래드 이벤트 핸들
	HANDLE MemEvent;
};
#endif//#ifndef __GLOBAL_H__