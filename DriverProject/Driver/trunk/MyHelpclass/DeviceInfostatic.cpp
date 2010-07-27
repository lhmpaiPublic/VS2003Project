
#include "stdAfx.h"
#include <tchar.h>
#include <SetupAPI.h>
//#include <newdev.h>

//--------------------------------------------------------------
//|
//|전역변수
//|
//---------------------------------------------------------------
TCHAR  CDeviceInfostatic::INFFILENAMEBUF[INFMAXBUFF]={0,};
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CDeviceInfostatic::CDeviceInfostatic(void)
{

}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CDeviceInfostatic::~CDeviceInfostatic(void)
{
}
//--------------------------------------------------------------
//|
//|디바이스를 VID PID로 찾기
//|
//---------------------------------------------------------------
BOOL CDeviceInfostatic::FindExistingDevice(CString pcDeviceId, std::wstring ClassGuid)
{
	wchar_t wszCLSID[129]; // GUID의 문자열이 저장될 구조체 
	HDEVINFO  hdi  =NULL;
	SP_DEVINFO_DATA did  ={0,};
	DWORD   nError =0;
	BOOL   bFound =FALSE;
	hdi =SetupDiGetClassDevs(NULL, 0, 0, DIGCF_ALLCLASSES|DIGCF_PRESENT);
	if(hdi==INVALID_HANDLE_VALUE) 
	{
		return FALSE;
	}
	did.cbSize =sizeof(SP_DEVINFO_DATA);
	for(DWORD i=0; SetupDiEnumDeviceInfo(hdi, i, &did); i++)
	{
		DWORD nType;        
		LPTSTR pcBuffer =NULL;
		DWORD nBufferSize =0;
		StringFromGUID2(did.ClassGuid,  wszCLSID, 128); // 문자열로 변환 

		std::wstring Guid=wszCLSID;
		if(ClassGuid.compare(Guid)==0)
		{
			_SFILE::logfile("GUID:%s\n",_SFILE::wstringTostring(Guid).c_str());
		}
		else
		{
		//	_SFILE::logfile("GUID:%s\n",_SFILE::wstringTostring(Guid).c_str());
			continue;
		}
		while(!SetupDiGetDeviceRegistryProperty(hdi, &did, SPDRP_HARDWAREID, &nType, (PBYTE)pcBuffer, nBufferSize, &nBufferSize)) 
		{
			nError =GetLastError();
			if(nError==ERROR_INVALID_DATA) 
			{
				break;
			}
			else if(nError==ERROR_INSUFFICIENT_BUFFER)
			{
				if(pcBuffer) 
				{
					LocalFree(pcBuffer);
				}
				pcBuffer =(TCHAR*)LocalAlloc(LPTR, nBufferSize);
			} 
			else
			{
				goto GOTO_END_FINDEXISTINGDEVICE;
			}
		}
		if(nError==ERROR_INVALID_DATA)
		{
			continue;
		}
		for(LPTSTR p=pcBuffer; *p&&(p<&pcBuffer[nBufferSize]); p+=lstrlen(p)+sizeof(TCHAR))
		{
			CString pp = p;
			pp.MakeLower();
			pcDeviceId.MakeLower();
			if(pcDeviceId.Compare(pp)==0)
			{
				_SFILE::logfile("%s:찾았다\n",p);
				bFound =TRUE;	break;
			}
		}
		if(pcBuffer) 
		{
			LocalFree(pcBuffer);	pcBuffer =NULL;
		}
		if(bFound)
		{
			break;
		}
	}
GOTO_END_FINDEXISTINGDEVICE:
	nError =GetLastError();
	SetupDiDestroyDeviceInfoList(hdi);
	SetLastError(nError);
	return bFound;
}
//--------------------------------------------------------------
//|
//|드라이버 삭제
//|
//---------------------------------------------------------------
void CDeviceInfostatic::RegDelete()
{
	_SFILE::logfile("--------------------------------------------");
	RegControlDelete("SYSTEM\\ControlSet001");
		_SFILE::logfile("--------------------------------------------");
	RegControlDelete("SYSTEM\\ControlSet003");
		_SFILE::logfile("--------------------------------------------");
	RegControlDelete("SYSTEM\\ControlSet004");
		_SFILE::logfile("--------------------------------------------");
	RegControlDelete("SYSTEM\\CurrentControlSet");
		_SFILE::logfile("--------------------------------------------");
}
void CDeviceInfostatic::RegControlDelete(TCHAR* pRegName)
{
	TCHAR lpBuffer[MAX_PATH];
	TCHAR lpEnumBuffer[MAX_PATH];
	TCHAR lpControlBuffer[MAX_PATH];
	TCHAR lpServiceBuffer[MAX_PATH];
	vector<CString> veUsb;
	map<CString, CString> mpEnum;
	map<CString, CString> mpControl;
	map<CString, CString> mpService;
	wsprintf(lpBuffer,TEXT("%s\\%s"),pRegName,"Enum\\USB\\Vid_0471&Pid_040f");
	if(_REGCL::GetSubKeyEnum(HKEY_LOCAL_MACHINE,lpBuffer,&veUsb))
	{
		for(int i = 0; i < (int)veUsb.size(); i++)
		{
			wsprintf(lpEnumBuffer,TEXT("%s\\%s"),lpBuffer,veUsb[i]);
			if(_REGCL::GetFindRegKeyEnum(HKEY_LOCAL_MACHINE,lpEnumBuffer,mpEnum))
			{
				wsprintf(lpControlBuffer,TEXT("%s\\%s\\%s"),pRegName,"Control\\Class",mpEnum["Driver"]);
				if(_REGCL::GetFindRegKeyEnum(HKEY_LOCAL_MACHINE,lpControlBuffer,mpControl))
				{
					for(map<CString, CString>::iterator it = mpControl.begin(); it != mpControl.end(); it++)
					_SFILE::logfile("%s, %s", it->first,it->second);
					InfPathDelete(mpControl["InfPath"]);
					_REGCL::DeleteRegKey(HKEY_LOCAL_MACHINE,lpControlBuffer);
				}
				wsprintf(lpServiceBuffer,TEXT("%s\\%s\\%s"),pRegName,"Services",mpEnum["Service"]);
				if(_REGCL::GetFindRegKeyEnum(HKEY_LOCAL_MACHINE,lpServiceBuffer,mpService))
				{
					for(map<CString, CString>::iterator it = mpService.begin(); it != mpService.end(); it++)
					_SFILE::logfile("%s, %s", it->first,it->second);
					SysPathDelete(mpService["ImagePath"]);
					_REGCL::DeleteRegKey(HKEY_LOCAL_MACHINE,lpServiceBuffer);
				}
				_REGCL::DeleteRegKey(HKEY_LOCAL_MACHINE,lpEnumBuffer);
			}
		}
		_REGCL::DeleteRegKey(HKEY_LOCAL_MACHINE,lpBuffer);
	}
}
//--------------------------------------------------------------
//|
//|inf, PNF 파일 삭제
//|
//---------------------------------------------------------------

BOOL CDeviceInfostatic::InfPathDelete(CString infpath)
{
	if(infpath.GetLength())
	{
		TCHAR lpBuffer[MAX_PATH];
		wsprintf(lpBuffer,TEXT("%s\\%s"),"C:\\WINDOWS\\inf",infpath);
		if(_SFILE::RemveFile(lpBuffer))
		{
			TCHAR * ActiveName = _tcsrchr(lpBuffer,'.');
			ActiveName++;
			_tcscpy(ActiveName,"PNF");
			return _SFILE::RemveFile(lpBuffer);
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|sys파일  삭제
//|
//---------------------------------------------------------------

BOOL CDeviceInfostatic::SysPathDelete(CString syspath)
{
	if(syspath.GetLength())
	{
		TCHAR lpBuffer[MAX_PATH];
		wsprintf(lpBuffer,TEXT("%s\\%s"),"C:\\WINDOWS",syspath);
		return _SFILE::RemveFile(lpBuffer);
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|inf파일로 스마트카드 드라이버 설치
//|
//---------------------------------------------------------------
/*
BOOL CDeviceInfostatic::InstallDriver(IN LPTSTR lpHWID, IN LPTSTR INFFile, OUT PBOOL pbRebootRequired OPTIONAL)
{
	HDEVINFO DevInfoSet;
	SP_DEVINFO_DATA DevInfoData;
	GUID ClassGUID;
	TCHAR strClassName[MAX_CLASS_NAME_LEN];
	DWORD dwErrCode;
	// Use the INF File to extract the Class GUID.
	if (!SetupDiGetINFClass(INFFile, &ClassGUID, strClassName, sizeof(strClassName), 0))
	{
		_SFILE::logfile("inf파일로 부터 클래스 ID, 이름을 얻지 못했다 GetINFClass");
		return FALSE;
	}
	// Create the container for the to-be-ClassGUID Device Information Element.
	DevInfoSet = SetupDiCreateDeviceInfoList(&ClassGUID, 0);
	if (DevInfoSet == INVALID_HANDLE_VALUE)
	{
		_SFILE::logfile("CreateDeviceInfoList정보가 없다");
		return FALSE;
	}
	// Now create the element.
	// Use the Class GUID and Name from the INF file.
	DevInfoData.cbSize = sizeof(SP_DEVINFO_DATA);
	if (!SetupDiCreateDeviceInfo(DevInfoSet, strClassName, &ClassGUID,	NULL, 0, DICD_GENERATE_ID, &DevInfoData)) 
	{
		_SFILE::logfile("CreateDevInfo 실패");
		goto cleanup_DevInfo;

	}
	// Add the Hardware ID to the Device's Hardware ID property.
	if (!SetupDiSetDeviceRegistryProperty(DevInfoSet, &DevInfoData, SPDRP_HARDWAREID,

		(LPBYTE)lpHWID, (lstrlen(lpHWID) + 1 + 1) * sizeof(TCHAR)))
	{
		_SFILE::logfile("inf파일로 레지스트리 등록 실패");
		goto cleanup_DevInfo;
	}
	// Transform the registry element into an actual devnode in the PNP HW tree.
	//if (!SetupDiCallClassInstaller(DIF_REGISTERDEVICE, DevInfoSet, &DevInfoData))
	//{
	//printf("ClaaClassInstaller(REGISTERDEVICE)");
	//goto cleanup_DevInfo;

	//}
	// The element is now registered. We must explicitly remove the device using
	// DIF_REMOVE, if we encounter any failure from now on.
	// Install the Driver.
	if (!UpdateDriverForPlugAndPlayDevices(0, // No Windows Handle
		HARDWARE_ID, // Hardware ID
		INFFILENAMEBUF, // INF Filename
		INSTALLFLAG_FORCE,
		pbRebootRequired)) 
	{
		DWORD dwErrCode = GetLastError();
		printf("UpdateDriverForPlugAndPlayDevices");
		Sleep(1000);
		if (!SetupDiCallClassInstaller(DIF_REMOVE, DevInfoSet, &DevInfoData))
		{
			_SFILE::logfile("CallClassInstaller(REMOVE)");
		}
		SetLastError(dwErrCode);
	}
	TCHAR Dinf[MAX_PATH];
	ZeroMemory(Dinf,MAX_PATH);

	TCHAR Oeminf[MAX_PATH];
	ZeroMemory(Oeminf,MAX_PATH);
	if (!SetupCopyOEMInf(INFFILENAMEBUF, 
		Oeminf, //NULL, 
		SPOST_PATH,	//      SP_COPY_NOOVERWRITE, NULL, sizeof(INFFile), NULL, NULL)){
		SP_COPY_FORCE_IN_USE, 
		Dinf, //NULL, 
		sizeof(INFFILENAMEBUF), 
		NULL, 
		NULL) )
	{
		DWORD dwErrCode = GetLastError();
		_SFILE::logfile("SetupCopyOEMInf");
		if (!SetupDiCallClassInstaller(DIF_REMOVE, DevInfoSet, &DevInfoData))
		{
			_SFILE::logfile("CallClassInstaller(REMOVE)");
		}
		SetLastError(dwErrCode);
	}
	// Cleanup
cleanup_DevInfo:
	dwErrCode = GetLastError();
	SetupDiDestroyDeviceInfoList(DevInfoSet);
	SetLastError(dwErrCode);
	return (dwErrCode == NO_ERROR);
}*/
BOOL CDeviceInfostatic::IsRegControl(CString pRegName,CString strVidPid)
{
	TCHAR lpBuffer[MAX_PATH];
	vector<CString> veUsb;
	wsprintf(lpBuffer,TEXT("%s\\%s"),pRegName,strVidPid);
	if(_REGCL::GetSubKeyEnum(HKEY_LOCAL_MACHINE,lpBuffer,&veUsb))
	{
		return TRUE;
	}
	return FALSE;
}