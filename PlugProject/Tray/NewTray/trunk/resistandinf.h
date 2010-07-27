#ifndef __INF_H__
#define __INF_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CInfFileReg
{
public:
	//생성자
	CInfFileReg(void);
	//소멸자
	~CInfFileReg(void);
	void init();
	//Poko.exe 구현 함수들
	//inf파일 변경기록
	bool WriteVersion(CString alliance, CString version);
	//inf파일 읽기
	bool ReadVersion();
	//실행시 버전정보를 로드하고 있는 저장소
	//버전 관리 맵
	typedef std::map<CString, CString> mapf;
	typedef std::map<CString, CString>::iterator mapit;
	mapf verinf;

	//레지스트리
	BOOL Resist_SecurityActive();
	//레지스트 값을 읽어온다
	CString Resist_GetString(LPCTSTR entry);
	//레지스트값을 설정한다
	BOOL Resist_SettingString(LPCTSTR entry,LPCTSTR values);
	//inf파일 버전을 가지고 온다
	CString inf_GetCooperVersion(CString cooper);
	//inf파일 버전을 기록한다
	CString inf_SetCooperVersion(LPCSTR cooper, CString version);
	//다운로드 후 inf파일에 기록한다
	CString inf_downloadcooperupdate(LPCSTR cooper);
	//레지스트리에 다운로드 한 뒤에 다시 실행 되는가를 읽어온다
	BOOL Resist_GetDownloadComplet();
	static CInfFileReg* pinf;
};
#endif//__INF_H__