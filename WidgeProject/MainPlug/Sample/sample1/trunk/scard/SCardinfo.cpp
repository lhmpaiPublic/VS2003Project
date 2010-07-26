
#include "stdAfx.h"
#include "SCardinfo.h"
#include <atlstr.h>
#include <WinSvc.h>   //스마트카드 해더파일
#include "SCardCommunit.h"
#include "SmartCardApdu.h"

//생성자
CSCardinfo::CSCardinfo(void):
SCardCommunit(NULL),
SCConnectstr(""),
SCvecSize(0)
{
	SCard.clear();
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
		SCardCommunit->GetSCardList(this);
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
BOOL CSCardinfo::SmartCardSetting(vecString _scard)
{
	if(_scard.size()==SCvecSize)
		return FALSE;
	size_t backSize = SCvecSize;
	for (int i=0; i<(int)_scard.size(); i++)
	{
		CString instr=_scard[i];
		if(SCard.size())
		{
			vecStringIt it = find(SCard.begin(), SCard.end(), instr);
			if(it==SCard.end())
			{
				SCard.push_back(instr); 
			}
		}
		else
		{
			SCard.push_back(instr); 
		}
	}
	for (int i=0; i<(int)SCard.size(); i++)
	{
		CString delstr = SCard[i];
		vecStringIt it = find(_scard.begin(), _scard.end(), delstr);
		if(it==_scard.end())
		{
			SCard.erase (SCard.begin()+i); 
		}
	}
	SCvecSize=SCard.size();
	if(backSize!=SCvecSize)
	{
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|운영체제로부터 스마트카드 정보를 받음
//|
//---------------------------------------------------------------
void CSCardinfo::TakeSCardList()
{
	if(SCardCommunit)
	{
		SCardCommunit->GetSCardList(this);
	}
}
//--------------------------------------------------------------
//|
//|스텝함수
//|
//---------------------------------------------------------------
void CSCardinfo::step(float _floop)
{
}

//--------------------------------------------------------------
//|
//|스마트카드 메니지 정보를 저장한다
//|
//---------------------------------------------------------------
//**********************************************//
//       Chipnum Chipnum.Mid(0,16); 전체  Chipnum..Left(16);
//       Chipnum.Mid(0,2); 칩 종류 M350, AQ20, AQ20A  //Chipnum.Left(2);
//       Chipnum.Mid(2,4); 제휴사 코드 cooper
//       Chipnum.Mid(6,2)  년도 2000 + 2자리
//       Chipnum.Mid(8,8); //칩 시리얼   Chipnum.R(8);
//       version   version.Left(4); 전체
//       info      info.Mid(0,34); 전체 info.Left(34);
//       info.Mid(0,6);  발급기관(PP)  
//       info.Mid(6,4);  지점(BAR)
//       info.Mid(10,8);  날짜
//       info.Mid(18,4);  카드타입
//       info.Mid(22,4);  서비스형태 
//       info.Mid(26,8);   ?
//*************************************************//
void CSCardinfo::LoadSCardInfo()
{
	if(SCvecSize)
	{
		static LONG64 vecount=0;
		CardInfo SCTempinfo;
		CString _SCardName=SCard[0];
		if(SCardCommunit->ScardConnect(_SCardName))
		{
			CString te;
			if(SCardCommunit->CommandT0(_SCAPDU::Mang_Roots,te))
			{
				if(SCardCommunit->CommandT0(_SCAPDU::Mang_Chipnums,SCTempinfo.Chipnum,16,TRUE))
				{
					if(SCardCommunit->CommandT0(_SCAPDU::Mang_AppVersions,SCTempinfo.version,4,TRUE))
					{
						if(SCardCommunit->CommandT0(_SCAPDU::Mang_Info,SCTempinfo.info,34,TRUE))
						{
							CString chm=SCTempinfo.Chipnum;
							_SFILE::logfile(_T("칩종류:%s"),chm.Mid(0,2)==_T("01")?_T("M350"):chm.Mid(0,2)==_T("02")?_T("AQ20"):_T("AQ20A"));
							_SFILE::logfile(_T("제휴사코드:%s"),chm.Mid(2,4));
							_SFILE::logfile(_T("발급년도:20%s"),chm.Mid(6,2));
							_SFILE::logfile(_T("칩시리얼:%s"),chm.Mid(8,8));
							CString vr = SCTempinfo.version;
							_SFILE::logfile(_T("버전:%s"),vr.Mid(0,4));
							CString ifo=SCTempinfo.info;
							_SFILE::logfile(_T("발급기관:%s"),ifo.Mid(0,6)==_T("000001")?_T("애니쿼터스"):_T("모름"));
							_SFILE::logfile(_T("발급인증기관:%s"),ifo.Mid(6,4)==_T("0001")?_T("애니쿼터스"):_T("모름"));
							_SFILE::logfile(_T("날짜:%s"),ifo.Mid(10,8));
							CString cty=ifo.Mid(18,4);
							_SFILE::logfile(_T("카드타입:%s"),cty==_T("0001")?_T("티머니"):cty==_T("0002")?_T("티머니메모리"):cty==_T("0003")?_T("스마트메모리"):_T("PokoPlug"));
							CString serv=ifo.Mid(22,4);
							_SFILE::logfile(_T("카드서비스타입:%s"),cty==_T("0001")?_T("POKO"):cty==_T("0002")?_T("HSIT"):cty==_T("0003")?_T("NeT"):_T("AnyQ"));
						}
					}

				}
			}
			SCardCommunit->ReleaseCardHandle();
		}
		if(SCActiveinfo.Chipnum.Compare(SCTempinfo.Chipnum)!=0)
		{
			SCActiveinfo=SCTempinfo;
		}
	}
}