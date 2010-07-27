#include "StdAfx.h"
#include "CUSBLib.h"
#include "DLLWrapper.h"
#include "staticmyfile.h"
#include "UDLLControl.h"

//--------------------------------------------------------------
//|
//|전역 스텍 메모리 객체 초기화
//|
//---------------------------------------------------------------
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CUDLLControl::CUDLLControl(void):
m_wrapper(NULL),
m_devptr(NULL),
devcnt(0),
setdv(-1),
DRmax(0),
LogInOut(0)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CUDLLControl::~CUDLLControl(void)
{
	Reset();
}
//--------------------------------------------------------------
//|
//|초기화함수
//|
//---------------------------------------------------------------
BOOL CUDLLControl::init(void)
{
	BOOL b=FALSE;
	if(!m_wrapper)
	{
		m_wrapper= new CDLLWrapper;
		if(m_wrapper)
		{
			if(m_wrapper->Is_UDLL_CreateCUSBDevice())
			{
				m_devptr = m_wrapper->UDLL_CreateCUSBDevice();
				if(!m_devptr) b=FALSE;
			}
			else
			{
				AfxMessageBox(_T("Can't find UDLL.dll")); Reset();
				b=FALSE;			
			}
		}
	}
	if (DeviceExist())
	{
		if(GetDriverNum())
			if(SaveDeviceString()==TRUE)
				if(SelectDriver()) //0번드라이버로
					b=TRUE;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|메모리장치가 들어왔을때
//|
//---------------------------------------------------------------
BOOL CUDLLControl::DeviceIn()
{
	BYTE backdevcnt=devcnt;
	if(DeviceExist())
	{
		if(GetDriverNum()==-1) return FALSE;
		if(devcnt>backdevcnt)
			return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|메모리장치가 빠졌을때
//|
//---------------------------------------------------------------
BOOL CUDLLControl::DeviceOut()
{
	BYTE backdevcnt=devcnt;
	if(DeviceExist())
	{
		if(GetDriverNum()==-1) return FALSE;
		if(devcnt<backdevcnt)
			return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|전체적인 리셋함수
//|
//---------------------------------------------------------------
void CUDLLControl::Reset()
{
	if(m_wrapper)
	{
		if(m_devptr)
		{
			delete m_devptr;
			m_devptr=NULL;	
		}
		devcnt = 0; setdv = -1;
		delete m_wrapper; m_wrapper=NULL;
	}
}
//--------------------------------------------------------------
//|
//|메모리로 올라온 총 갯수
//|
//---------------------------------------------------------------
BYTE CUDLLControl::GetDriverNum()
{
	devcnt = -1;
	if (m_wrapper->Is_UDLL_GetNumberOfDrive())
	{
		devcnt = m_wrapper->UDLL_GetNumberOfDrive(m_devptr);
	}
	return devcnt;
}
//--------------------------------------------------------------
//|
//|섹터 
//|
//---------------------------------------------------------------
CString CUDLLControl::SectorKind()
{
	CString returnvalue="";
	DWORD DevState = m_wrapper->UDLL_GetDeviceState(m_devptr);
	if(DevState & CUSBDEV_STATUS_LUN1_EXIST)
	{
		if (DevState & CUSBDEV_STATUS_AUTORUN_ENABLE)
		{
			returnvalue ="CDROM";
		}
		else
		{
			returnvalue="Public2";
		}
	}
	return returnvalue;
}
//--------------------------------------------------------------
//|
//|드라이버를 선택한다
//|
//---------------------------------------------------------------
BOOL CUDLLControl::SelectDriver(int num)
{
	if(num< 0 || num>=DRmax)
	{
		return FALSE;
	}
	int set=driv[num].dm;
	CStaticMyFile::logfile("장치선택:%s",driv[num].dstring);
	if(m_wrapper->UDLL_SetCurrentDriveNumber(m_devptr, set))
	{
		setdv=set;		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|연결된 메모리가 하나라도 있으면 TRUE를 리턴한다 이 함수로 먼저 확인후 접속한 것이 내가 접속하고있는 메모리가 맞는지 확인한다
//|
//---------------------------------------------------------------
BOOL CUDLLControl::DeviceExist()
{
	BOOL b=m_wrapper->UDLL_DeviceExist(m_devptr);
	return b;
}
//--------------------------------------------------------------
//|
//|올라온 메모리 중에서 AnyQ메모리만을 저장한다
//|
//---------------------------------------------------------------
BOOL CUDLLControl::SaveDeviceString()
{
	BYTE str[256];
	CString anyq;
	DRmax=0;
	_AnyQDriver temp;
	for (int i = 0; i < devcnt; i++)
	{
		m_wrapper->UDLL_SetCurrentDriveNumber(m_devptr, i);
		m_wrapper->UDLL_GetDeviceString(m_devptr,str );
		anyq=str;
		if(anyq.Left(22) == "AnyQ      Smart Memory")
		{
			temp.dm=i; temp.dstring=anyq;	driv.push_back(temp);
		}
	}
	DRmax=driv.size();
	BOOL b=FALSE;
	if(DRmax) b=TRUE;
	return b;
}
//--------------------------------------------------------------
//|
//|스마트 포트를 연결하는 함수
//|
//---------------------------------------------------------------
BOOL CUDLLControl::SPortEnable() 
{
	// TODO: Add your control notification handler code here
	BOOL b=FALSE;
	//스마트 포트를 연결하는 함수(UDLL_CreateCUSBDevice로 생성한디바이스함수포인터,인수로 3을 준다)
	b = m_wrapper->UDLL_EnableExternalPort(m_devptr, 3);
	return b;
}
//--------------------------------------------------------------
//|
//|스마트 포트를 끊는 함수
//|
//---------------------------------------------------------------
BOOL CUDLLControl::SPortDisable() 
{
	// TODO: Add your control notification handler code here
	BOOL b=FALSE;
	//스마트 포트를 끊는 함수(UDLL_CreateCUSBDevice로 생성한디바이스함수포인터,인수로 2을 준다)
	b = m_wrapper->UDLL_EnableExternalPort(m_devptr, 2);
	return b;
}
//--------------------------------------------------------------
//|
//|스마트메모리 패스워드를 바꾸는 함수
//|
//---------------------------------------------------------------
BOOL CUDLLControl::ChangePW(CString oldpw, CString newpw,CString hint)
{
	if(!(DeviceExist()))
	{
		return FALSE;
	}
	BOOL b=FALSE;
	BOOL nResult = m_wrapper->UDLL_IsPasswordRegistered(m_devptr );
	if (nResult == TRUE)
	{
		char *password = newpw.GetBuffer(newpw.GetLength());
		char *Oldpassword = oldpw.GetBuffer(oldpw.GetLength());
		char *newhint = hint.GetBuffer(hint.GetLength());

		if(oldpw.GetLength()==0)
		{
			b=FALSE;
		}
		else
		{
			if (!m_wrapper->UDLL_TestPassword(m_devptr,Oldpassword,0))
			{
				 b=FALSE;
			}
			else{

				if(newpw.GetLength()==0)
				{
					b=FALSE;
				}
				else
				{
					if(hint.GetLength()==0)
					{
						char oldhint[128];
						m_wrapper->UDLL_GetPasswordHint(m_devptr, oldhint );
						b = m_wrapper->UDLL_ChangePassword(m_devptr, Oldpassword, password, oldhint);
					}
					else
					{
						b = m_wrapper->UDLL_ChangePassword(m_devptr, Oldpassword, password, newhint );
					}
					
				}
			}
		}
	}
	else
	{
		b=FALSE;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|메모리 로그인한다
//|
//---------------------------------------------------------------
BOOL CUDLLControl::MemoryLogIn(CString pw, int initalPWD)
{
	if(!DeviceExist())
	{
		return FALSE;
	}
	BOOL b=FALSE;
	BOOL nResult = m_wrapper->UDLL_IsPasswordRegistered(m_devptr);
	if (nResult == TRUE)
	{				
		char *password = (char *)(LPCTSTR)pw;
		if (strlen(pw)==0)
		{
			b=FALSE;
		}
		else
		{
			m_wrapper->UDLL_FlushFileBuffer(m_devptr); 
			if(initalPWD)
			{
				m_wrapper->UDLL_InitialPWDErrorCounter(m_devptr ,  5 );
				if (!m_wrapper->UDLL_TestPassword(m_devptr,password,1))
				{
					if(m_wrapper->UDLL_GetLastError(m_devptr) == FAIL_COUNT_OVER)
					{
						AfxMessageBox("The password is already Lock");						b=FALSE;
					}
				}
				b=TRUE;
			}
			else
			{
				if(m_wrapper->UDLL_GetLastError(m_devptr) == FAIL_COUNT_OVER) 
				{
					AfxMessageBox("The password is already Lock");b=FALSE;
				}
				else
				{
					b =m_wrapper->UDLL_TestPassword(m_devptr,password,1);
				}
			}
		}
	}	
	else
	{
		AfxMessageBox("The Device is no password"); b=FALSE;
	}
	if(b) LogInOut=TRUE;
	return b;
}
//--------------------------------------------------------------
//|
//|메모리로그아웃한다
//|
//---------------------------------------------------------------
BOOL CUDLLControl::MemoryLogOut()
{
	if(!m_devptr) return FALSE;
	BOOL b=FALSE;
	m_wrapper->UDLL_FlushFileBuffer(m_devptr);//FlashBuffer Two Disk
	b=	m_wrapper->UDLL_Logout(m_devptr);
	if(b) LogInOut=FALSE;
	return b;
}
//--------------------------------------------------------------
//|
//|Refresh 함수
//|
//---------------------------------------------------------------
void CUDLLControl::RefreshFileSystem() 
{
	m_wrapper->UDLL_RefreshFileSystem(m_devptr); //after Login / Logout 
}
//--------------------------------------------------------------
//|
//|컨넥했던 메모리가 장치가 빠졌는가를 알수 있는 함수
//|
//---------------------------------------------------------------
BOOL CUDLLControl::CompareFAILE()
{
	if(driv.empty())
	{
		return TRUE;
	}
	BYTE str[256];
	CString anyq;
	CString t="";
	if(DeviceExist())
	{
		m_wrapper->UDLL_SetCurrentDriveNumber(m_devptr, 0);			m_wrapper->UDLL_GetDeviceString(m_devptr,str );
		anyq=str;			t=driv[setdv].dstring;
		if(anyq != t)
		{
			return TRUE;
		}
		return FALSE;
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|AnyQ로 올라온 메모리 갯수
//|
//---------------------------------------------------------------
BYTE CUDLLControl::AnyqSize()
{
	return (BYTE)DRmax;
}