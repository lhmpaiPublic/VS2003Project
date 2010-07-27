
#ifndef __DEVICEINFOSTATIC_H__
#define __DEVICEINFOSTATIC_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  INFMAXBUFF	1024
#define  _DCINFO  CDeviceInfostatic
class CDeviceInfostatic
{
public:
	//持失切
	CDeviceInfostatic(void);
	//社瑚切
	~CDeviceInfostatic(void);
	static TCHAR  INFFILENAMEBUF[INFMAXBUFF];
	static BOOL FindExistingDevice(CString pcDeviceId, std::wstring ClassGuid);
	static void RegDelete();
	static void RegControlDelete(TCHAR* pRegName);
	static BOOL InfPathDelete(CString infpath);
	static BOOL SysPathDelete(CString syspath);
	static BOOL IsRegControl(CString pRegName,CString strVidPid);
	static BOOL InstallDriver(IN LPTSTR lpHWID, IN LPTSTR INFFile, OUT PBOOL pbRebootRequired OPTIONAL);
};
#endif// __DEVICEINFOSTATIC_H__
