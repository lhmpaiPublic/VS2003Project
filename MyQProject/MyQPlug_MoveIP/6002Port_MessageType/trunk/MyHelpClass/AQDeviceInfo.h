
#ifndef __AQDEVICEINFO_H__
#define __AQDEVICEINFO_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

typedef vector<CString> strList;
typedef vector<CString>::iterator strListIt;

#define  USBTYPE_SCARD 0
#define  USBTYPE_MEMORY 1

#define  HW_SCARD_VIDPID "USB\\Vid_0471&Pid_040f"
#define  HW_MEMORY165_VIDPID "USB\\Vid_1307&Pid_0165"
#define  HW_MEMORY169_VIDPID "USB\\Vid_1307&Pid_0169"
#define  _AQDEFO  CAQDeviceInfo
class CAQDeviceInfo
{
	static strList SCard;
	static strList MemCon;
	static strList SCDeviceInfo;
	static strList SCardPort;
	static strList MemPort;

	static CString SCardConnect;
	static CString MemConnect;
	static BOOL  bstartMemory;
public:
	//생성자
	CAQDeviceInfo(void);
	//소멸자
	~CAQDeviceInfo(void);
	static BOOL SmartCardSetting(strList _scard);
	static BOOL MemoryInfoSetting(strList _meminfo);
	static CString SCDeviceInfoAdd(LPSTR _deviceinfo);
	static CString SCDeviceInfoDelete(LPSTR _deviceinfo);
	static CString SCardConnectName();
	static UINT SCardSize();
	static CString MemContrlConnectName();
	//USB 장치 정보 검색 함수
//	static BOOL UdateDevicePort(CString szDevId, UINT Type=USBTYPE_SCARD);
	static int LogicalName();
	//디스크 타입 알아보기
	static const char* GetDriveTypeCap(UINT type);
	//스마트카드 포트 저장
	static BOOL CheckSmartCard(strList _scardport);
	//메모리 포트 저장
	static BOOL CheckMemory(strList _scardport);
	//스마트카드 사용 상태 파악함수
	static BOOL SCardConnectGrasp();
	//스마트카드 접속이 실패했을때(리더 이름은 올라와 있고)
	static void SCardConnectFail();
	//UT169, UT165 칩이 있을 때
	static BOOL TypeMemory();
	//스마트카드 서비스 구동
	static BOOL StartRemoteRegistry(LPCTSTR lpServicName);
	static BOOL MyStartService(SC_HANDLE schService, char* szServiceName);
	static BOOL SCardService();
	static void SetMemoryCard();
	static BOOL GetMemoryCard();
};
#endif// __AQDEVICEINFO_H__
