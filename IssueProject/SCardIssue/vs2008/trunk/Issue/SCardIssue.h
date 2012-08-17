#ifndef __SCARDISSUE_H__
#define __SCARDISSUE_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "../MainDlg.h"
class CSCardIssue
{
	//발급이 진행중인가를 판단하는 변수
	BOOL bIssue[MAX_THREAD];
	//장치 확인 리스트 포인터 변수(메인클래스에 있는 변수 포인터)
	CListCtrl* pList;
	//애플릿 로드 상태 확인 리스트(메인 클래스에 있는 변수 포인터)
	CListCtrl* pDivideList;
	//스래드 변수(맥스 개수 만큼 생성)
	HANDLE hThreads[MAX_THREAD];
	//스래드 id
	DWORD dwThId[MAX_THREAD];
	//스래드 대기 이벤트 변수
	HANDLE thEvent[MAX_THREAD];
	//스래드 대기 시간 이벤트 변수(스래드별 실행 시간차를 두기 위한 변수)
	HANDLE waitEvent[MAX_THREAD];
	//스래드를 종료하기 위한 변수(소멸자에서 사용한다)
	bool loop[MAX_THREAD];
	//칩 초기화를 실행하기 위한 변수
	bool chiploop[MAX_THREAD];
	//애플릿을 로드를 하기 위한 변수
	bool appletloop[MAX_THREAD];
	//카드의 정보를 조회하기 위한 변수
	bool inquiryloop[MAX_THREAD];
	//메니지 데이터를 입력하기 위한 변수
	bool mangsetloop[MAX_THREAD];
	//애플릿을 삭제하기 위한 변수
	bool appdelloop[MAX_THREAD];
	//마이비카드 정보 조회 스래드
	bool mybiinfoloop[MAX_THREAD];
	//애플릿을 저장하고 있는 벡터 변수(사용할 애플릿을 모두 저장하여 스래드별 복사하여 사용한다)
	vecApplet Applet;
	//퓨즈 진해여부를 사용하는 변수
	BOOL bFuse;
	int DeviceLoopSize;
	vector<ListColorBackup> vecListColor;
	vector<ListColorBackup> vecDivideListColor;
	vector<APPLETKIND>  Delappkind[MAX_THREAD];
public:
	//생성자
	CSCardIssue(void);
	//소멸자
	~CSCardIssue(void);
	void init(vecString capdata);
	void Callfunc(UINT callfunc);
	//발급 버튼 이벤트
	void StartEvent(BOOL binit, BOOL bapp, BOOL bMag, BOOL bquiry, BOOL bmybiinfo);
	void MakeThread();
	//스마트카드 정보를 리스트에 올린다
	int TakeSCardInfo(vecSCard vSCard);
	//스마트카드 정보를 저장하기 전에 스래드가 작동중인지를 검사하는 함수
	BOOL IssueThreadFind();
	int DeleteSCardInfo(int index);
	int PrograssSetting(int index, int bar);
	int PrograssString(int index, CString str);
	static DWORD WINAPI ThreadFunc(LPVOID param);
	void IssueFunc(int index);
	//카드 칩 초기화 함수
	BOOL InitChip(int index);
	//칩 코드 확인 함수
	BOOL InitChipCommand(SCARDHANDLE scard, DWORD protocol);
	//Fuse 설정
	void FuseSet(BOOL _bFuse);
	//cap파일 저장
	COMPONENT_DATA FindInformation( CString szToken, int nPos, BYTE szReadFile[], long lDataSize);
	//cap파일 로딩
	BOOL CapFileLoadding(CString fName);
	//컴포넌트 데이타 세팅
	BOOL SetComponent(APPLET_DATA& appdat);
	//애플릿 조회 카드에 애플릿 포팅 상태를 점검한다
	BOOL FindApplet(SCARDHANDLE scard, DWORD protocol, APPLETAPPLINK select);
	void AppletRead(int index);
	//키 인증 (마이비 키)
	BOOL InitExternalAuth(SCARDHANDLE scard, DWORD protocol, CString& rete, int len=0, BOOL bdt=0);
	//캡파일의 총 길이 리턴한다
	int CapTotalSize(APPLET_DATA appdat);
	//초기 애플릿 로드 
	int InstallForLoad(SCARDHANDLE scard, DWORD protocol,  BYTE szData[] , int nLen);
	//해더 로딩 함수
	int LoadHeader(int index, SCARDHANDLE scard, DWORD protocol,COMPONENT_DATA pComponent,int capTotallen);
	//데이타 로드 함수
	BOOL CapFileLoad(SCARDHANDLE scard, DWORD protocol, BYTE szData[] , int P1 , int P2 , int nLen );
	//해더 이외 로드 함수
	int LoadMultipleLine(int index, SCARDHANDLE scard, DWORD protocol, COMPONENT_DATA pComponent, int P2);
	//발급 함수
	BOOL SCardIssue(int index);
	//메인메니져를 선택한다
	BOOL SelectMainManager(SCARDHANDLE scard, DWORD protocol);
	//
	BOOL AppletIssue(int index, SCARDHANDLE scard, DWORD protocol, APPLET_DATA appdat);
	// 애플릿 레지스터 설정
	int Register(SCARDHANDLE scard, DWORD protocol,  BYTE szData[] , int nLen);
	BOOL AppletRegister(SCARDHANDLE scard, DWORD protocol,APPLET_DATA appdat);
	//애플릿 컴포넌트 리턴한다
	BOOL GetCapcompo(APPLET_DATA appdat, CString capstring, COMPONENT_DATA& pComponent);
	//메니지 키인증
	int Man_Authentication(SCARDHANDLE scard, DWORD protocol, BYTE szKey[]);
	//메니지 초기 데이타 입력 함수
	int InsertMangCardData(SCARDHANDLE scard, DWORD protocol,CString szData);
	//메니지 데이터 로딩
	BOOL MangCardData(int index);
	//메니지 로드 전에 초기화 키 확인
	BOOL InitChipFind(int index);
	//애플릿 종류를 스트링으로 넘긴다
	CString AppletKind(APPLET_DATA appdat);
	// 캡파일을 로딩하여 저장한다
	void CapFileLoading(vecString cappath);
	//리스트 칼라 백업
	void BackupLIstColor();
	//칼라설정을 원복한다
	void initDivideListColor();
	//애플릿 조회하여 색으로 표현한다
	void SetDivideListColor(int index, int column, BOOL bIsApplet, CString str ="없다");
	//메니지 데이터 확인
	void LoadSCardInfo(int index);
	//리스트 목록 초기화(색과 텍스트)
	void initListColor();
	void initListColor(int index);
	//제휴사 코드 확인 설정
	int CompanyPrograssString(int index, CString str);
	//애플릿 Delete
	BOOL AppletDel(int index);
	//종류별 삭제
	BOOL DeleteApplet(int index, SCARDHANDLE scard, DWORD protocol, vecString vecDelApp);
	//애플릿 삭제 종류
	vecString AppletDelKind(APPLETKIND appkind, SCARDHANDLE scard, DWORD protocol);
	//
	void DelEvent(vecDelApp Appdel);
	//삭제 애플릿 종류 스트링 리턴
	CString AppletKind(CString app);
	//애플릿 확인 파싱함수
	vecString AppletParsing(CString str);
	//조회 함수
	BOOL AppletFind(CString str, vecString vecapplet);
	//마이비 선택
	void MybiAppletInfo(int index);
	BOOL MybSelectTransmit(int index, SCARDHANDLE scard, DWORD protocol);
	//
	void MybiCardInfo(int index, SCARDHANDLE scard, DWORD protocol);
	//
	void MybiTransactionInfo(SCARDHANDLE scard, DWORD protocol);
	//카드 금액정보
	void CardMoneyInfo(int index, CString str);
	//마이비카드 RID 정보
	void MybiRIDInfo(SCARDHANDLE scard, DWORD protocol);
	//락확인
	void IsMybiLock(SCARDHANDLE scard, DWORD protocol);
	//락 풀기
	void ReleaseMybiLock(SCARDHANDLE scard, DWORD protocol);
	//리커버리데이터
	void GetRecoverydata(SCARDHANDLE scard, DWORD protocol);
};
#endif//#ifndef __SCARDISSUE_H__
