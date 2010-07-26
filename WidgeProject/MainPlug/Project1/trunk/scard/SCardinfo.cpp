
#include "stdAfx.h"
#include "SCardinfo.h"
#include <atlstr.h>
#include <WinSvc.h>   //스마트카드 해더파일
#include "SCardCommunit.h"
#include "SmartCardApdu.h"


#define  AQ20AVIDPID "Vid_0471&Pid_040f"
#define  AQ20AOMNIVIDPID "Vid_08e6&Pid_3437"
#define  AQ20ASLOTVIDPID "Vid_076b&Pid_5321"

//생성자
CSCardinfo::CSCardinfo(void):
SCardCommunit(NULL),
SCvecSize(0),
IssueKey("")
{
	IssueSCard.clear();
}
//소멸자
CSCardinfo::~CSCardinfo(void)
{
	if(SCardCommunit)
	{
		delete SCardCommunit; SCardCommunit=NULL;
	}
}
void CSCardinfo::init()
{
	SCardCommunit=new CSCardCommunit;
	if(SCardCommunit)
	{
		SCardCommunit->SCardinit();
		//SCardCommunit->GetSCardList(this);
	}
}
void CSCardinfo::Callfunc(UINT callfunc)
{
	switch(callfunc)
	{
	case 0:MessageBox(NULL,_T("1"),_T(""),MB_OK);
		break;
	case 1:MessageBox(NULL,_T("2"),_T(""),MB_OK);
		break;
	default:MessageBox(NULL,_T("3"),_T(""),MB_OK);
		break;
	}
}
//--------------------------------------------------------------
//|
//|스마트카드 정보 저장 저장 크기에 변화가 있으면 TRUE를 반환한다
//|
//---------------------------------------------------------------
int CSCardinfo::SmartCardSetting(vecString _scard)
{
	if(_scard.size()==SCvecSize)
		return 0;
	size_t backSize = SCvecSize;
	for (int i=0; i<(int)_scard.size(); i++)
	{
		_ScardInfo sinfo;
		if(IssueSCard.size())
		{
			if(VecExistStringFind(IssueSCard,_scard[i])==FALSE)
			{
				sinfo.ReaderKey = IssueKey;
				sinfo.SCardName = _scard[i];
				IssueSCard.push_back(sinfo);
			}
		}
		else
		{
			sinfo.ReaderKey = IssueKey;
			sinfo.SCardName = _scard[i];
			IssueSCard.push_back(sinfo);
		}
	}
	for (int i=0; i<(int)IssueSCard.size(); i++)
	{
		vecStringIt it = find(_scard.begin(), _scard.end(), IssueSCard[i].SCardName);
		if(it==_scard.end())
		{
			CTempletApi<vecSCard>::DeleteVector(IssueSCard,i);
		}
	}
	SCvecSize=IssueSCard.size();
	if(backSize!=SCvecSize)
	{
		return SCvecSize;
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|스트링이 있는가를 검사(vecSCard)//스마트카드 정보 저장 벡터
//|
//---------------------------------------------------------------
BOOL CSCardinfo::VecExistStringFind(vecSCard vec ,CString  str)
{
	for(int vecloop=0; vecloop<(int)vec.size(); vecloop++)
	{
		_ScardInfo info=vec[vecloop];
		if(str.Compare(info.SCardName)==0)
			return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|운영체제로부터 스마트카드 정보를 받음
//|
//---------------------------------------------------------------
int CSCardinfo::TakeSCardList()
{
	if(SCardCommunit)
	{
		return SCardCommunit->GetSCardList(this);
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|스텝함수
//|
//---------------------------------------------------------------
void CSCardinfo::step(float _et)
{
}
//--------------------------------------------------------------
//|
//|스마트카드 디바이스 정보 저장
//|
//---------------------------------------------------------------
CString CSCardinfo::SCDeviceInfo(LPTSTR _deviceinfo)
{
	CString InVidPid="";
	if(_ISSUE->IssueThreadFind())
		return "";
	vector<CString> data;
	_STRING::Tokenize(_deviceinfo,data,"#");
//	_SFILE::logfile("--------추가된 디바이스------------------");
//	_SFILE::logfile("VPID:%s",data[1]);
//	_SFILE::logfile("리더네임:%s",data[2]);
//	_SFILE::logfile("디바이스형태:%s",data[3]);
	if(data.size()>=4)
	{
		InVidPid=data[1];
		CString compareIn = InVidPid;
		compareIn.MakeUpper();
		CString compareold = AQ20AVIDPID;
		compareold.MakeUpper();
		CString compareOMNIold = AQ20AOMNIVIDPID;
		compareOMNIold.MakeUpper();
		CString compareSLOTold = AQ20ASLOTVIDPID;
		compareSLOTold.MakeUpper();
		if(compareIn.Compare(compareold)==0||compareIn.Compare(compareOMNIold)==0||compareIn.Compare(compareSLOTold)==0)
		{
			IssueKey=data[2];
			TakeSCardList();
			_ISSUE->TakeSCardInfo(IssueSCard);
			IssueKey="";
		}
	}
	return InVidPid;
}
CString CSCardinfo::SCDeviceInfoDel(LPTSTR _deviceinfo)
{
	CString InVidPid="";
	if(_ISSUE->IssueThreadFind())
		return "";
	vector<CString> data;
	_STRING::Tokenize(_deviceinfo,data,"#");
//	_SFILE::logfile("--------삭제된 디바이스------------------");
//	_SFILE::logfile("VPID:%s",data[1]);
//	_SFILE::logfile("리더네임:%s",data[2]);
//	_SFILE::logfile("디바이스형태:%s",data[3]);
	if(data.size()>=4)
	{
		InVidPid=data[1];
		CString compareIn = InVidPid;
		compareIn.MakeUpper();
		CString compareold = AQ20AVIDPID;
		compareold.MakeUpper();
		CString compareOMNIold = AQ20AOMNIVIDPID;
		compareOMNIold.MakeUpper();
		CString compareSLOTold = AQ20ASLOTVIDPID;
		compareSLOTold.MakeUpper();
		if(compareIn.Compare(compareold)==0||compareIn.Compare(compareOMNIold)==0||compareIn.Compare(compareSLOTold)==0)
		{
			IssueKey=data[2];
			TakeSCardList();
			_ISSUE->TakeSCardInfo(IssueSCard);
			IssueKey="";
		}
	}
	return InVidPid;
}

BOOL CSCardinfo::SCardConnect(int index,DWORD& ActiveProtocol, SCARDHANDLE& hCard)
{
	if(SCardCommunit)
	{
		if(index>=0&&index<(int)IssueSCard.size())
		{
			return SCardCommunit->ScardConnect(hCard,ActiveProtocol, IssueSCard[index].SCardName);
		}
	}
	return FALSE;
}
BOOL CSCardinfo::SCardDisConnect(SCARDHANDLE hCard)
{
	if(SCardCommunit)
	{
		return SCardCommunit->ScardDisConnect(hCard);
	}
	return FALSE;
}
BOOL CSCardinfo::CommandT0(SCARDHANDLE scard,CString apdu, CString& recv, int nCount, BOOL brecv)
{
	if(SCardCommunit)
	{
		return SCardCommunit->CommandT0(scard,apdu, recv, nCount, brecv);
	}
	return FALSE;
}
BOOL CSCardinfo::CommandT1(SCARDHANDLE scard,CString apdu, CString& recv, int nCount, BOOL brecv)
{
	if(SCardCommunit)
	{
		return SCardCommunit->CommandT1(scard,apdu, recv, nCount, brecv);
	}
	return FALSE;
}
BOOL CSCardinfo::CommandAll(SCARDHANDLE scard,DWORD protocol,CString apdu, CString& recv, int nCount, BOOL brecv)
{
	if(SCardCommunit)
	{
		return SCardCommunit->CommandAll(scard,protocol,apdu, recv, nCount, brecv);
	}
	return FALSE;
}