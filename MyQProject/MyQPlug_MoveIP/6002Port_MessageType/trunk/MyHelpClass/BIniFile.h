// BIniFile.h: interface for the CBIniFile class.
// CBIniFile
// : INI 파일을 쉽게 사용하기 위한 Wrapper Class
// : 복영철
// : 2003. 3. 10
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_BINIFILE_H__695DB7A2_39EB_4476_A340_43842C207239__INCLUDED_)
#define AFX_BINIFILE_H__695DB7A2_39EB_4476_A340_43842C207239__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//버전풀패치 길이
#define  VERSION_LEN 13
//날짜 MAX 배열 크기
#define  MAX_DAT 32
class CBIniFile  
{
public:
	inline LPCTSTR GetPathName() { return m_szFileName; };
	BOOL GetProfileStruct(LPCTSTR lpszSection, LPCTSTR lpKeyName, LPVOID lpStruct, UINT uSizeStruct);
	UINT GetProfileInt(LPCTSTR lpszSection, LPCTSTR lpKeyName, INT nDefault);
	DWORD GetProfileString(LPCTSTR lpszSection, LPCTSTR lpKeyName, LPCTSTR lpDefault, LPTSTR lpReturnedString, DWORD nSize);
	DWORD GetProfileString(LPCTSTR lpszSection, LPCTSTR lpKeyName, LPCTSTR lpDefault);
	DWORD GetProfileSection(LPCTSTR lpszSection, LPTSTR lpReturnedString, DWORD nSize);
	DWORD GetProfileSectionNames(LPTSTR lpszReturnBuffer, DWORD nSize);
	BOOL WriteProfileStruct(LPCTSTR lpszSection, LPCTSTR lpKeyName, LPVOID lpStruct, UINT uSizeStruct);
	BOOL WriteProfileString(LPCTSTR lpszSection, LPCTSTR lpKeyName, LPCTSTR lpString);
	BOOL WriteProfileSection(LPCTSTR lpszSection, LPCTSTR lpString);
	void SetFileName(LPCTSTR lpFileName);

	CBIniFile(LPCTSTR lpFileName);
	CBIniFile();
	virtual ~CBIniFile();
	static CBIniFile* ini;
	static	TCHAR getpath[MAX_PATH];

	//초기 세팅 값
	void initsetting();
	//update가 MyQ가 실행 될때 update 상황에서 실행 되는가를 판단한다
	void Update_Settingcooper(LPCTSTR cooper);
	//ini파일에서 보안설정이 되어있는가를 읽는 함수
	BOOL Security_Settingfind();

	//
	CString SetSettingCooperVersion(LPCSTR cooper, CString version);
	//Security 설정 해제 시 ini파일에 설정 정보 쓰기
	void Ini_securitysetting(LPCSTR set, LPCSTR serial, LPCSTR path);
	//파일 업데이트 완료후 ini 버전 update 시킨다
	void ini_cooperupdate(LPCSTR cooper, LPCSTR version);
	//위젯이 실행되면서 바로 ImageDll를 로드하여 디스플레이 될 수 있도록 설정한다
	CString ini_GetWidgetupdatecooper();

	/*-----------오토런 플러그 앤 드라이버 설치 프로그램 작동시 사용 되는 함수 -----------*/
	//지금 위젯에 제휴사가 실행 되고 있는가 아닌가를 판단한다
	BOOL ini_WidgetActiveWindow();
	//AQ20A가 설치되어 있는가
	BOOL ini_InstallDriver();
	//지금 장착한 디바이스가 설치되어져 있는가
	BOOL ini_InstallWidget(LPCSTR cooper);
	//보안이 작동 상태를 설정 한다 TRUE-작동, FALSE-미작동
	void ini_SetSecrityActive(CString set);
	//보안이 작동 되고 있는 가를 확인하는 함수
	BOOL ini_GetSecrityActive();

	//다운로드 정상완료 후 기록
	BOOL SetDownloadComplet(LPCSTR set);
	BOOL GetDownloadComplet();

	//드라이버 드라이버가 설치되면 기록한다
	void ini_driverupdate(LPCSTR cooper="AQ20A");
	// 실행 제휴사 ini AECTIVEWINDOW 업데이트
	void ini_Activecooperupdate(LPCSTR cooper);

	//다운로드 버전 로드 부분이다, 버전을 읽지 못했으면 버전중 제일 밑 1로 세팅한다
	CString ini_downloadcooperupdate(LPCSTR cooper);
	//다운로드 1일 1번 감지
	BOOL ini_downloadday(LPCSTR cooper);
	BOOL ini_downloadcodefind(LPCSTR cooper);
	//보안설정 작동 상태에서 보안 hot시  보안설정 제휴코드 가지고 오기
	CString ini_GetSecuritycooper();

	//장치가 빠질 때 Plug 보안 설정이 된 상태인가?
	BOOL Resist_PlugSecurityActive(DWORD code);

	//컴퓨터 보안 저장 칩 시리얼을 가지고 온다
	CString Ini_Getchipserial();
	//활성화된 제휴사 코드를 반환한다
	CString GetActiveCooper();

	//Notic 날짜 세팅
	void NoticChackDateSetting(LPCSTR Cooper, LPCSTR curdate);
	//공지 날짜 가져오기
	BOOL GetNoticChackDate(LPCSTR Cooper, LPCSTR curdate);
	//기간 설정값을 가지고 온다
	BOOL GetNoticPeriodChack(LPCSTR Cooper, LPCSTR curdate);
	//서버의 기간을 로컬 문서에 저장한다
	void NoticPeriodRenewSetting(LPCSTR Cooper, LPCSTR renew);
	void NoticPeriodPeriodSetting(LPCSTR Cooper, LPCSTR period);
	//기간 설정 부분을 가지고 온다
	LONG64 GetNoticPeriodRenew(LPCSTR Cooper);
	LONG64 GetNoticPeriodPeriod(LPCSTR Cooper);
	LONG64 GetNoticChackCount(LPCSTR Cooper);
	/*------------------------------------------------------------------------------------*/
private:
	TCHAR m_szFileName[MAX_PATH];	//INI 파일이 저장되는 풀패스.
							//NULL일 경우 win.ini에 저장된다.
							//경로가 없을 경우 windows폴더에 저장된다.
};

#endif // !defined(AFX_BINIFILE_H__695DB7A2_39EB_4476_A340_43842C207239__INCLUDED_)
