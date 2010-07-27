#include "StdAfx.h"
#include "CUSBLib.h"
#include "DLLWrapper.h"
#include "../PopupDlg/ProgreessDlg.h"
#include "UDLLControl.h"

//--------------------------------------------------------------
//|
//|전역 스텍 메모리 객체 초기화
//|
//---------------------------------------------------------------
CUDLLControl* CUDLLControl::UDLL=NULL;
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CUDLLControl::CUDLLControl(void):
m_wrapper(NULL),
m_devptr(NULL),
setdv(255),
devcnt(0),
bLogIn(0),
bSPortDisable(FALSE),
pProgress(NULL),
bMemoryFormat(FALSE),
winkilltime(0),
strSectorKind(""),
TotalMemory(0),
SecurityMemory(0),
PublicMemory(0)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CUDLLControl::~CUDLLControl(void)
{
	if(m_devptr)
	{
		m_wrapper->UDLL_DestroyCUSBDevice(m_devptr);
		m_devptr=NULL;
	}
	if(m_wrapper)
	{
		delete m_wrapper; m_wrapper=NULL;
	}
	if(pProgress)
	{
		delete pProgress; pProgress=NULL;
	}
}
BOOL CUDLLControl::CreateUSB_UDLL()
{
	UDLL=this;
	//메모리 포맷 프로그래스바
	pProgress=new CProgreessDlg;
	if(pProgress)
	{
		pProgress->Create(CProgreessDlg::IDD);
	}
	//클래스를 포인터 선언르 생성한다
	m_wrapper= new CDLLWrapper;
	if(m_wrapper)
	{
		//UDLL.dll 파일 찾는 함수
		if (m_wrapper->Is_UDLL_CreateCUSBDevice())
		{
			m_devptr = m_wrapper->UDLL_CreateCUSBDevice();
			if(m_devptr)
			{
				if(DeviceString.size())
					DeviceString.clear();
				return TRUE;
			}
		}
	}
	return FALSE;
}
BOOL CUDLLControl::CountDevice()
{
	if(m_wrapper->UDLL_DeviceExist(m_devptr))
	{
		BYTE str[256];
		if (m_wrapper->Is_UDLL_GetNumberOfDrive())
			devcnt = m_wrapper->UDLL_GetNumberOfDrive(m_devptr);
		else
			devcnt = 1;
		for (int i = 0; i < devcnt; i++)
		{
			m_wrapper->UDLL_SetCurrentDriveNumber(m_devptr, i);
			m_wrapper->UDLL_GetDeviceString(m_devptr, str);
			DeviceString.push_back((char*)str);
		}
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|초기화함수
//|
//---------------------------------------------------------------
BOOL CUDLLControl::init(void)
{
	if(setdv ==255)
	{
		if(CountDevice())
		{
			if(FindAnyQStringChoseDevice())
			{
				if(bSPortDisable)
					return TRUE;
			}
		}
	}
	return FALSE;
}

BOOL CUDLLControl::SelectDrive_Memory()
{
	if(setdv !=255)
	{
		if(m_wrapper->UDLL_DeviceExist(m_devptr))
		{
			BYTE str[256];
			const char* smp=(LPCTSTR)DeviceString[setdv];
			m_wrapper->UDLL_GetDeviceString(m_devptr, str);
			if(strcmp(smp ,(char*)str)==0)
			{
				return TRUE;
			}
		}
		if(DeviceString.size())
			DeviceString.clear();
		setdv=255; 	bLogIn=FALSE;
		TotalMemory=0;	SecurityMemory=0;	PublicMemory=0;
	}
	return FALSE;
}

//--------------------------------------------------------------
//|
//|CD DK 드라이버 네임
//|
//---------------------------------------------------------------
BOOL CUDLLControl::GetDriverRoot(BYTE root, char& letter) 
{
	if(setdv !=255)
	{
		letter=0;
		BYTE str[255];
		m_wrapper->UDLL_GetDriveLetter(m_devptr, root, str); //DRIVER_CDROM:get CDROM drive letter, DRIVER_DISK:get RMV drive letter
		letter = *((char *)str);
		if(letter!=0)
		{
			return TRUE;
		}
	}
	return FALSE;
}

//--------------------------------------------------------------
//|
//|섹터 
//|
//---------------------------------------------------------------
CString CUDLLControl::SectorKind()
{
	strSectorKind="";
	if(setdv !=255)
	{
		DWORD DevState = m_wrapper->UDLL_GetDeviceState(m_devptr);
		if(DevState & CUSBDEV_STATUS_LUN1_EXIST)
		{
			if (DevState & CUSBDEV_STATUS_AUTORUN_ENABLE)
			{
				strSectorKind ="CDROM";
			}
			else
			{
				strSectorKind="Public2";
			}
		}
	}
	return strSectorKind;
}
BOOL CUDLLControl::SectorCDROM()
{
	if(SectorKind()=="CDROM")
	{
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|올라온 메모리 중에서 AnyQ장치를 찾는다
//|
//---------------------------------------------------------------
BOOL CUDLLControl::FindAnyQStringChoseDevice()
{
	for (int i = 0; i < devcnt; i++)
	{
		CString smp=DeviceString[i];
		if(smp.Left(22)=="AnyQ      Smart Memory")
		{
			setdv=i; 
			m_wrapper->UDLL_SetCurrentDriveNumber(m_devptr,setdv);
			AllSectorRescue();
			break;
		}
	}
	return setdv !=255 ?TRUE:FALSE;
}

//--------------------------------------------------------------
//|
//|스마트 포트를 연결하는 함수
//|
//---------------------------------------------------------------
BOOL CUDLLControl::SPortEnable() 
{
	// TODO: Add your control notification handler code here
	//스마트 포트를 연결하는 함수(UDLL_CreateCUSBDevice로 생성한디바이스함수포인터,인수로 3을 준다)
	if(setdv !=255)
	{
		if(m_wrapper->UDLL_EnableExternalPort(m_devptr, 3))
		{
			bSPortDisable=FALSE;
			return TRUE;
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|스마트 포트를 끊는 함수
//|
//---------------------------------------------------------------
BOOL CUDLLControl::SPortDisable() 
{
	// TODO: Add your control notification handler code here
	//스마트 포트를 끊는 함수(UDLL_CreateCUSBDevice로 생성한디바이스함수포인터,인수로 2을 준다)
	if(setdv !=255)
	{
		if(m_wrapper->UDLL_EnableExternalPort(m_devptr, 2))
		{
			bSPortDisable=TRUE;
			return TRUE;
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|스마트메모리 패스워드를 바꾸는 함수
//|
//---------------------------------------------------------------
BOOL CUDLLControl::ChangePW(CString oldpw, CString newpw, BOOL bhint)
{
	if(setdv !=255)
	{
		BOOL b=FALSE;
		if(m_wrapper->UDLL_IsPasswordRegistered(m_devptr))
		{
			char *password = newpw.GetBuffer(newpw.GetLength());
			char *Oldpassword = oldpw.GetBuffer(oldpw.GetLength());
			if (m_wrapper->UDLL_TestPassword(m_devptr,Oldpassword,0))
			{
				if(bhint)
				{
					char oldhint[128];
					m_wrapper->UDLL_GetPasswordHint(m_devptr, oldhint );
					if(m_wrapper->UDLL_ChangePassword(m_devptr, Oldpassword, password, oldhint))
						return TRUE;
				}
				else
				{
					char hint[128];
					sprintf(hint,"hint:%s",password);
					if(m_wrapper->UDLL_ChangePassword(m_devptr, Oldpassword, password, hint))
						return TRUE;
				}
			}
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|메모리 로그인한다
//|
//---------------------------------------------------------------
BOOL CUDLLControl::MemoryLogIn(CString pw)
{
	if(setdv !=255&&bLogIn==FALSE)
	{
		if(bLogIn==FALSE)
		{
			if(m_wrapper->UDLL_IsPasswordRegistered(m_devptr))
			{				
				char *password = pw.GetBuffer();
				m_wrapper->UDLL_FlushFileBuffer(m_devptr); 
				if(m_wrapper->UDLL_GetLastError(m_devptr) == FAIL_COUNT_OVER) 
				{
					return FALSE;
				}
				else
				{
					char oldhint[128];
					m_wrapper->UDLL_GetPasswordHint(m_devptr, oldhint );
					if(m_wrapper->UDLL_TestPassword(m_devptr,password,1))
					{
						bLogIn=TRUE;
						return TRUE;
					}
				}
			}
		}
	}	
	return FALSE;
}
//--------------------------------------------------------------
//|
//|메모리로그아웃한다
//|
//---------------------------------------------------------------
BOOL CUDLLControl::MemoryLogOut()
{
	if(setdv !=255&&bLogIn==TRUE)
	{
		m_wrapper->UDLL_FlushFileBuffer(m_devptr);//FlashBuffer Two Disk
		if(m_wrapper->UDLL_Logout(m_devptr))
		{
			bLogIn=FALSE;
			return TRUE;
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|Refresh 함수
//|
//---------------------------------------------------------------
void CUDLLControl::RefreshFileSystem() 
{
	if(m_wrapper)
	{
		if(m_devptr)
		{
			m_wrapper->UDLL_RefreshFileSystem(m_devptr); 
		}
	}
}
//--------------------------------------------------------------
//|
//|SafetyRemoval 함수
//|
//---------------------------------------------------------------
void CUDLLControl::SafetyRemoval() 
{
	if(setdv !=255)
	{
		m_wrapper->UDLL_SafetyRemoval(m_devptr);		setdv =255;
	}
}
//--------------------------------------------------------------
//|
//|메모리 팝업창을 닫는 함수
//|
//---------------------------------------------------------------
void CUDLLControl::SetKillMemoryWindow(void)
{
	winkilltime=500;
}
//--------------------------------------------------------------
//|
//|메모리 팝업창을 닫는 함수
//|
//---------------------------------------------------------------
void CUDLLControl::KillMemoryWindow(void)
{
	char root;
	if(GetDriverRoot(1,root))
	{
		HWND d=NULL;
		char WinName[64];
		sprintf(WinName,"SmartMemory (%c:)", root);
		d = FindWindow(NULL, WinName);
		if(d)
		{
			winkilltime=0;
			SendNotifyMessage(d, WM_SYSCOMMAND, SC_CLOSE, 0);
		}
		else
		{
			sprintf(WinName,"이동식 디스크 (%c:)", root);
			d = FindWindow(NULL, WinName);
			if(d)
			{
				winkilltime=0;
				SendNotifyMessage(d, WM_SYSCOMMAND, SC_CLOSE, 0);
			}

		}
	}
}
//--------------------------------------------------------------
//|
//|UT169 메모리 포맷  함수
//|
//---------------------------------------------------------------
void CUDLLControl::Memory_Format(DWORD bootflag,DWORD partop, DWORD Quick,DWORD totalszie,DWORD publicsize, DWORD securitysize,LPCSTR pass) 
{

	if(setdv !=255&&bMemoryFormat==FALSE)
	{	
		FillMemory (&m_param, sizeof(Format_Param), 0);
		switch(bootflag)
		{ 
		case NON_BOOT:
			m_param.Boot_Flag = 0;
			break;
		case ZIP_BOOT:
			m_param.Boot_Flag = ZIP_BOOT;
			break;
		case HDD_BOOT:
			m_param.Boot_Flag = HDD_BOOT;
			break;
		}
		//Part_Flag
		switch(partop)
		{
		case NON_PARTITION:
			m_param.Part_Flag = 0;
			m_param.LUN0_Size = totalszie;
			break;
		case DUAL_PARTITION:
			m_param.Part_Flag = DUAL_PARTITION|ENABLE_SECURITY;
			m_param.LUN0_Size = publicsize+securitysize;
			m_param.Security_Size = securitysize;
			break;
		case ENABLE_AUTORUN:
			m_param.Part_Flag = DUAL_PARTITION | ENABLE_AUTORUN|ENABLE_SECURITY;
			m_param.LUN0_Size = publicsize+securitysize;
			m_param.Security_Size = securitysize;
			break;
		}
		//Format_Flag
		if(Quick==QUICK_FORMAT)
			m_param.Fmt_Flag = QUICK_FORMAT;
		else
			m_param.Fmt_Flag = COMP_FORMAT;
		//m_device.m_param.Part_Flag = DUAL_PARTITION | ENABLE_SECURITY;

		//Password
		strcpy(m_param.password, pass);	
		sprintf(m_param.Hint,"hint:%s", pass);

		ShowProgress();

		m_thread_param.handle = m_devptr;
		m_thread_param.pwrapper = (void *)m_wrapper;
		m_thread_param.pparam = (void *)&m_param;

		::AfxBeginThread(CUDLLControl::ThreadFunc,
			&m_thread_param,
			THREAD_PRIORITY_NORMAL,
			0,
			0,
			NULL);
		bMemoryFormat=TRUE;
	}

}
//--------------------------------------------------------------
//|
//|메모리 포맷 스래드 함수
//|
//---------------------------------------------------------------
UINT CUDLLControl::ThreadFunc(LPVOID ThreadArg)
{
	Thread_Param *th_param = (Thread_Param *)ThreadArg;
	Format_Param *p = (Format_Param *)th_param->pparam;
	CDLLWrapper *pwrapper = (CDLLWrapper *)th_param->pwrapper;
	pwrapper->UDLL_Format(th_param->handle, p);
	return 0;
}
//--------------------------------------------------------------
//|
//|스텝 함수
//|
//---------------------------------------------------------------
void CUDLLControl::stepLoop(BYTE et)
{
	Fomat_Progress();
	if(winkilltime)
	{
		KillMemoryWindow();
		winkilltime-=et;
		if(winkilltime<0)
		{
			winkilltime=0;
		}
	}
}
//--------------------------------------------------------------
//|
//|포맷 할때 프로그래스바 생성 함수
//|
//---------------------------------------------------------------
void CUDLLControl::ShowProgress()
{
	if(pProgress)
	{
		pProgress->RunProgress(100);
		pProgress->ShowWindow(SW_SHOW);
	}
}
//--------------------------------------------------------------
//|
//|프로그래스바 스텝함수에서 호출하는 함수
//|
//---------------------------------------------------------------
void CUDLLControl::Fomat_Progress()
{
	if(bMemoryFormat)
	{
		DWORD progress = m_wrapper->UDLL_GetFormatProgress(m_devptr);
		pProgress->StepProgress(progress);
		if (progress >= 100)
		{
			pProgress->StepProgress(0);
			pProgress->ShowWindow(SW_HIDE);
			bMemoryFormat=FALSE;
			DlgClose();
			m_wrapper->UDLL_FlushFileBuffer(m_devptr);
			DWORD status = m_wrapper->UDLL_GetLastError(m_devptr);
			if(status==FMT_DEV_LOGIN)
				AfxMessageBox( " Device  is  Login  can't  Format!");
			else
				AfxMessageBox( " Format Complete! " );
		}
	}
}
void CUDLLControl::DlgClose()
{
}
//--------------------------------------------------------------
//|
//|섹터 크기를 가지고 오는 함수
//|
//---------------------------------------------------------------
BOOL CUDLLControl::GetSectorNum(int flag, DWORD& size) 
{
	size=0;
	if(setdv !=255)
	{
		DWORD sector_num;
		switch(flag)
		{
		case SECTOR_TOTAL:
			{
				if(m_wrapper->UDLL_GetTotalSectorNum(m_devptr, &sector_num))
				{
					size= sector_num/(2*1024);
				}
			}
			break;
		case SECTOR_PUBLIC:
			{
				if(m_wrapper->UDLL_GetPublicSectorNum(m_devptr, &sector_num))
				{
					size= sector_num/(2*1024);
				}
			}
			break;
		case SECTOR_SECURITY:
			{
				if(m_wrapper->UDLL_GetSecureSectorNum(m_devptr, &sector_num))
				{
					size= sector_num/(2*1024);
				}
			}
			break;
		}
	}
	if(size!=0)
		return TRUE;
	return FALSE;
}
//--------------------------------------------------------------
//|
//|단순히 Public 영역과 Security 영역를 바꾸어 포맷하는 함수
//|
//---------------------------------------------------------------
BOOL CUDLLControl::ChangeSecuritySector(BOOL bSet)
{
	if(TotalMemory!=0)
	{
		if(bSet)
		{
			if(SecurityMemory<PublicMemory)
				return FALSE;
		}
		else
		{
			if(PublicMemory<SecurityMemory)
				return FALSE;
		}
		DWORD swap=SecurityMemory;SecurityMemory = PublicMemory; PublicMemory=swap;
		Memory_Format(NON_BOOT,ENABLE_AUTORUN,QUICK_FORMAT,TotalMemory,PublicMemory,SecurityMemory,"00000000");
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|각섹터영역의 크기를 구한다
//|
//---------------------------------------------------------------
BOOL CUDLLControl::AllSectorRescue(void)
{
	if(GetSectorNum(SECTOR_TOTAL, TotalMemory))
	{
		if(GetSectorNum(SECTOR_SECURITY, SecurityMemory))
		{
			if(GetSectorNum(SECTOR_PUBLIC, PublicMemory))
			{
				return TRUE;
			}
		}
	}
	return FALSE;
}