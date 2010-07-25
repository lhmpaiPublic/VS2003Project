
#ifndef __DEVICESTATIC_H__
#define __DEVICESTATIC_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  _DEVCE  CDevicestatic
class CDevicestatic
{
public:
	//생성자
	CDevicestatic(void);
	//소멸자
	~CDevicestatic(void);
	//하드웨어 검색 함수(장치관리자)
	static int _tmain(CString DeviceName, BOOL bSmartCard=1);
	static HANDLE CreateDevice( );

	//PID VID로 장치 찾기(디바이스의 프로덱터아이디와 벤더아디로 찾는다)
	static BOOL FindVIDPIDToDevice(LPCTSTR VENDORID, LPCTSTR PRODUCTID);
	static BOOL FindExistingDevice(LPTSTR pcDeviceId);
	static BOOL FindExistingDevice(CString pcDeviceId, std::wstring ClassGuid);

	//스마트카드 디바이스 메시지 받기 위해서 등록하는 함수
	static void RegisterForDeviceNotifications(HWND hWnd);
};
#endif// __DEVICESTATIC_H__
