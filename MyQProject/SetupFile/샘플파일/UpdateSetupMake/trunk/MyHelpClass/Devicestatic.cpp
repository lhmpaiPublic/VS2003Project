
#include "stdAfx.h"
#include <setupapi.h>
#include <Dbt.h>
#include <UserEnv.h>
#include <initguid.h>
DEFINE_GUID(  USB_GUID, 0x36FC9E60, 0xC465, 0x11CF, 0x80, 0x56,0x44, 0x45,0x53,0x54,0x00,0x00);
//스마트카드 GUID
#define  GUID_SMARTCARDSTRING  L"{50DD5230-BA8A-11D1-BF5D-0000F805F530}"
//USB장치 GUID
#define USB_GUIDSTRING  L"{36FC9E60-C465-11CF-8056-444553540000}"
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CDevicestatic::CDevicestatic(void)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CDevicestatic::~CDevicestatic(void)
{
}
int CDevicestatic::_tmain(CString DeviceName, BOOL bSmartCard)
{
	int returnvalue=0;
	HDEVINFO hDevInfo;
	DWORD   LastError =0;
	SP_DEVINFO_DATA DeviceInfoData;
	DWORD i;
	CString buff="";
	if(bSmartCard)
	{
		//스마트카드 GUID
		GUID UDEVICE_GUID = {0x50DD5230, 0xBA8A, 0x11D1, 0xBF, 0x5D, 0x00, 0x00, 0xF8, 0x05, 0xF5, 0x30};
		// Create a HDEVINFO with all present devices.
		hDevInfo = SetupDiGetClassDevs(
			(LPGUID)&UDEVICE_GUID, /* CONST GUID * ClassGuid - USB class GUID */
			NULL, /* PCTSTR Enumerator */
			NULL, /* HWND hwndParent */
			DIGCF_PRESENT | DIGCF_DEVICEINTERFACE|DIGCF_DEVICEINTERFACE /* DWORD Flags */
			); 
	}
	else
	{
		//전체 장치 중에서 검색할때
		hDevInfo = SetupDiGetClassDevs(NULL,
			0, // Enumerator
			0,
			DIGCF_PRESENT | DIGCF_ALLCLASSES );
	}
	//	HDEVINFO DeviceInfo = SetupDiGetClassDevs(NULL, _T("USB"),

	//		0, DIGCF_ALLCLASSES | DIGCF_PRESENT);


	if (hDevInfo == INVALID_HANDLE_VALUE)
	{
		// Insert error handling here.
		return returnvalue;
	}

	// Enumerate through all devices in Set.

	DeviceInfoData.cbSize = sizeof(SP_DEVINFO_DATA);
	for (i=0;SetupDiEnumDeviceInfo(hDevInfo,i,
		&DeviceInfoData);i++)
	{
		DWORD DataT;
		LPTSTR buffer = NULL;
		DWORD buffersize = 0;
		while (!SetupDiGetDeviceRegistryProperty(
			hDevInfo,
			&DeviceInfoData,
			SPDRP_DEVICEDESC,
			&DataT,
			(PBYTE)buffer,
			buffersize,
			&buffersize))
		{
			LastError=GetLastError();
			if (LastError ==
				ERROR_INSUFFICIENT_BUFFER)
			{
				// Change the buffer size.
				if (buffer) LocalFree(buffer);
				buffer = (LPTSTR)LocalAlloc(LPTR,buffersize);
			}
			else if (GetLastError() == ERROR_INVALID_DATA) 
			{
				break;
			} 
			else
			{
				// Insert error handling here.
				goto Cleanup;
			}
		}

		// _tprintf(TEXT("Device: %s\n"),buffer);
		if(LastError==ERROR_INVALID_DATA)
		{
			continue;
		}
		buff = buffer;
		_SFILE::logfile("디바이스이름:%s",buff);
		if(buff == DeviceName)
		{
			returnvalue=1;
		}
		if (buffer) 
		{
			LocalFree(buffer); buffer=NULL;
		}
		if(returnvalue)
			break;
	}
	if(DeviceName==""&&i!=0)
	{
		returnvalue=1;
	}
Cleanup:
	SetupDiDestroyDeviceInfoList(hDevInfo);
	return returnvalue;
}

HANDLE CDevicestatic::CreateDevice( )

{
	// Get handle to relevant device information set
	HDEVINFO info = SetupDiGetClassDevs(&USB_GUID,NULL, NULL, DIGCF_PRESENT | DIGCF_INTERFACEDEVICE);
	/*  요기가 이상하긴 한데....*/
	SP_INTERFACE_DEVICE_DATA ifdata;
	DWORD ReqLen;
	HANDLE rv;
	PSP_INTERFACE_DEVICE_DETAIL_DATA ifDetail;
	if(info==INVALID_HANDLE_VALUE)
	{
		return NULL;
	}
	// Get interface data for the requested instance
	ifdata.cbSize = sizeof(ifdata);
	if(!SetupDiEnumDeviceInterfaces(info, NULL/*&dd*/, &USB_GUID, 0, &ifdata))
	{
		SetupDiDestroyDeviceInfoList(info);
		return NULL;
	}
	ReqLen=MYHELP_BUFOK;
	ifDetail = (PSP_INTERFACE_DEVICE_DETAIL_DATA)(malloc(ReqLen));
	if( ifDetail==NULL)
	{
		SetupDiDestroyDeviceInfoList(info);
		return NULL;
	}

	ifDetail->cbSize = sizeof(SP_INTERFACE_DEVICE_DETAIL_DATA);
	if( !SetupDiGetDeviceInterfaceDetail(info, &ifdata, ifDetail, ReqLen, NULL, NULL))
	{
		SetupDiDestroyDeviceInfoList(info);
		free(ifDetail);
		return NULL;
	}
	// Open file
	rv = CreateFile( ifDetail->DevicePath, 
		GENERIC_READ | GENERIC_WRITE,
		FILE_SHARE_READ | FILE_SHARE_WRITE,
		NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if( rv==INVALID_HANDLE_VALUE) rv = NULL;
	free(ifDetail);
	SetupDiDestroyDeviceInfoList(info);

	return rv;

}
//--------------------------------------------------------------
//|
//| PID와 VID로 장치를 찾는다
//|
//---------------------------------------------------------------
BOOL CDevicestatic::FindVIDPIDToDevice(LPCTSTR VENDORID, LPCTSTR PRODUCTID)
{
	BOOL b=FALSE;
	CString strDeviceId;
	TCHAR* pcDeviceId =NULL;
	strDeviceId.Format("USB\\Vid_%s&Pid_%s", VENDORID, PRODUCTID);
	pcDeviceId =strDeviceId.GetBuffer(strDeviceId.GetLength());
	if(FindExistingDevice(pcDeviceId))
	{
		b=TRUE;
	}
	strDeviceId.ReleaseBuffer();
	return b;
}
//--------------------------------------------------------------
//|
//|PID와 VID로 장치를 찾는 함수
//|
//---------------------------------------------------------------
BOOL CDevicestatic::FindExistingDevice(LPTSTR pcDeviceId)
{
	HDEVINFO  hdi  =NULL;
	SP_DEVINFO_DATA did  ={0,};
	DWORD   nError =0;
	BOOL   bFound =FALSE;

	hdi =SetupDiGetClassDevs(NULL, 0, 0, DIGCF_ALLCLASSES|DIGCF_PRESENT);
	if(hdi==INVALID_HANDLE_VALUE) {
		return FALSE;
	}
	did.cbSize =sizeof(SP_DEVINFO_DATA);
	for(DWORD i=0; SetupDiEnumDeviceInfo(hdi, i, &did); i++)
	{
		DWORD nType;        
		LPTSTR pcBuffer =NULL;
		DWORD nBufferSize =0;
		while(!SetupDiGetDeviceRegistryProperty(hdi, &did, SPDRP_HARDWAREID, &nType, (PBYTE)pcBuffer, nBufferSize, &nBufferSize))
		{
			nError =GetLastError();
			if(nError==ERROR_INVALID_DATA) 
			{
				break;
			} else if(nError==ERROR_INSUFFICIENT_BUFFER) 
			{
				if(pcBuffer)
				{
					LocalFree(pcBuffer);
				}
				pcBuffer =(TCHAR*)LocalAlloc(LPTR, nBufferSize);
			} else 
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
			if(!_tcscmp(pcDeviceId, p))
			{
				bFound =TRUE;
				break;
			}
		}
		if(pcBuffer) 
		{
			LocalFree(pcBuffer);
			pcBuffer =NULL;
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
	return (nError==NO_ERROR);
}
//--------------------------------------------------------------
//|
//|디바이스를 VID PID로 찾기
//|
//---------------------------------------------------------------
BOOL CDevicestatic::FindExistingDevice(CString pcDeviceId, std::wstring ClassGuid)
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
			//_SFILE::logfile("GUID:%s\n",_SFILE::wstringTostring(Guid).c_str());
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
//|스마트카드 OnDeviceChange 메시지 받기 위해 등록하는 부분
//|
//---------------------------------------------------------------
void CDevicestatic::RegisterForDeviceNotifications(HWND hWnd)
{
	DEV_BROADCAST_DEVICEINTERFACE DevBroadcastDeviceInterface;
	HDEVNOTIFY DeviceNotificationHandle;
	GUID UDEVICE_GUID = {0x50DD5230, 0xBA8A, 0x11D1, 0xBF, 0x5D, 0x00, 0x00, 0xF8, 0x05, 0xF5, 0x30};

	DevBroadcastDeviceInterface.dbcc_size = sizeof(DevBroadcastDeviceInterface);
	DevBroadcastDeviceInterface.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
	DevBroadcastDeviceInterface.dbcc_classguid = UDEVICE_GUID;
	DeviceNotificationHandle = RegisterDeviceNotification(hWnd, &DevBroadcastDeviceInterface, DEVICE_NOTIFY_WINDOW_HANDLE);
}