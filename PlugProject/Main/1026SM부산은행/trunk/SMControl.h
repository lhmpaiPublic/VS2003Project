
#ifndef __GLOBAL_H__
#define __GLOBAL_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  Myglobal CSMControl::GetInst()
//스마트 메모리의 메모리 장치가 빠졋을때 오는 값
#define  ZM_EMPTY " ( Z )       0MB"

#include <vector>
class CDLLWrapper;
class CSMControl
{
public:
	//생성자
	CSMControl(void);
	//소멸자
	~CSMControl(void);
	//스태틱변수
	static CSMControl* stgb;
	//자신의 인스턴스화 함수
	static CSMControl* GetInst(void); //인스턴스 객채(자신의 포인터)
	//클래스 초기화 및 UDLL 초기화 인수 설정
	BOOL init();
	//드라이버를 인덱스로 선택한다
	BOOL SelectDriver(int num=0);
	//드라이버가 몇개가 잡혔는가 	
	BYTE GetDriverNum();
	//디바이스가를 찾는 DLL함수 이함수를 호출하면 창치를 찾아버린다
	BOOL DeviceExist();

	//멤버 변수초기화
	void Reset();
	//스마트카드 연결한다
	BOOL SPortEnable();
	//스마트카드를 끊는다
	BOOL SPortDisable();

	//패스워드를 바꾼다
	BOOL ChangePW(CString oldpw, CString newpw,	CString hint="");
	//메로리 로그인한다
	BOOL MemoryLogIn(CString pw, int initalPWD = 0);
	//메모리 로그아웃한다
	BOOL MemoryLogOut();
	//RefreshFile
	void RefreshFileSystem();
	//선택된 스마트메모리가 CDROM또는 public2영역이 잡혀 있는가 
	CString SectorKind();
	//메모리장치가 들어왔다
	BOOL DeviceIn();
	//메모리장치가 빠졌다
	BOOL DeviceOut();
	//실행중인 메모리가 빠졌는가
	BOOL CompareFAILE();
	//Anyq 디바이스 갯수를 넘긴다
	BYTE AnyqSize();
private:
	//디바이스 스트링값을 저장한다
	BOOL SaveDeviceString();

private:
	struct _AnyQDriver
	{
		INT_PTR dm;
		CString dstring;
	};
	//클래스의 포인터 변수 // 포인터를 잡은  이유는 해더파일에 설정할경우 중복 선언을 피하기 위해서 
	CDLLWrapper* m_wrapper;
	void *m_devptr; //함수포인터  //자신의 회사 USB메모리 모듈에 대한 것일 가능성 있음
	BYTE     DRmax;  //Anyq 디바이스 갯수
	typedef std::vector<_AnyQDriver> AnyQ;
	AnyQ driv; //ANYQ 디바이스 이름을 인식한다
	BYTE devcnt;  //총 메모리 디바이스 갯수
	BYTE setdv;		//선택된 드라이브 번호
};
#endif//#ifndef __GLOBAL_H__