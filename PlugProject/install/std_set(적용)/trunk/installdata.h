
#ifndef __INSTALLDATA_H__
#define __INSTALLDATA_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include <map>
#include <set>

class PCSCControl;
class CInstalldata
{
public:
	//생성자
	CInstalldata(void);
	//소멸자
	~CInstalldata(void);

	//파일의 속성 변경한다
	void	AttributeNormal(CString topath, CString cooper);
	//파일을 install한다
	BOOL	UpDateFiledata();
	//초기화
	BOOL	initPCSCControl();
	//USB 메모리 인식시 폴더 뜨는 창 닫는다
	BOOL	CardConnect();
	static  DWORD WINAPI ThreadProc(LPVOID param);
private:
	//뉴 버전
	CString szNewVersion;
	//쓰레드 이벤트
	HANDLE hEvent;
	//스마트카드 판독기 운용 클래스 맴버
	PCSCControl* m_SCControl;
	//제유사 코드
	CString mcooper;
	//m_SCControl를 생성했는가를 알아본다
	bool pointerflag;
	//비교할 파일 스트링 값 
	typedef std::map<CString, CString> mapf;
	typedef std::map<CString, CString>::iterator mapit;
	//mapf verinf;
	std::set<CString>  verinf;
	//실행시 버전정보를 읽어 들인다
	bool ReadVersion();
	//업데이트를 하면 버전 inf파일을 갱신한다
	bool WriteVersion();
	//버전을 비교한다
	bool NewCompare(CString New);
};
#endif//#ifndef __INSTALLDATA_H__