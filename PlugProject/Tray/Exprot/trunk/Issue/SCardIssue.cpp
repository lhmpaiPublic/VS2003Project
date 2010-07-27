
#include "stdAfx.h"
#include "SCardIssue.h"
#include "../scard/SmartCardApdu.h"

CRITICAL_SECTION CSCardIssue::g_CriticalSection;
//생성자
CSCardIssue::CSCardIssue(void):
pList(NULL)
{
}
//소멸자
CSCardIssue::~CSCardIssue(void)
{
	for (int num=0; num<MAX_THREAD; num++)
	{
		loop[num]=0;
		SetEvent(thEvent[num]);
	}
	WaitForMultipleObjects(MAX_THREAD, hThreads, TRUE, INFINITE);
	for (int num=0; num<MAX_THREAD; num++)
	{
		if(hThreads[num])
		{
			CloseHandle(hThreads[num]);hThreads[num]=NULL;
		}
	}
}
void CSCardIssue::init()
{
	pList = CMainDlg::mdlg->GetList();
}
void CSCardIssue::MakeThread()
{
	InitializeCriticalSection(&g_CriticalSection);//  초기화해주고
	memset(dwThId, 0, sizeof(dwThId)/sizeof(dwThId[0]));
	memset(hThreads, 0, sizeof(hThreads)/sizeof(hThreads[0]));
	memset(thEvent, 0, sizeof(thEvent)/sizeof(thEvent[0]));
	memset(loop, 1, sizeof(loop)/sizeof(loop[0]));
	for (int num = 0; num<MAX_THREAD; num++)
	{
		thEvent[num] = CreateEvent(NULL, FALSE, FALSE, NULL);
		hThreads[num]=CreateThread(NULL, 0, ThreadFunc, (LPVOID)num,0, &dwThId[num]);
		SetThreadPriority(hThreads[num], THREAD_PRIORITY_HIGHEST);
	}
}
DWORD WINAPI CSCardIssue::ThreadFunc(LPVOID param)
{
	EnterCriticalSection(&g_CriticalSection);
	_SFILE::logfile(_T("쓰래드시작"));
	LeaveCriticalSection(&g_CriticalSection);//  크리티컬세션 작업 종료
//***********인덱스 키값******************************************************/
	int indexvalue = (int)param;
//**************************************************************************/
	_ISSUE->IssueFunc(indexvalue);
	return 0;
}
void CSCardIssue::IssueFunc(int index)
{
//*****************초기화 작업을 한다*********************************//


//********************************************************************//
	while (TRUE)
	{
		WaitForSingleObject(thEvent[index], INFINITE);
		if(!loop[index])
			break;
		//LoadSCardInfo(index);
		InitChip(index);
	}
}
int CSCardIssue::TakeSCardInfo(vecSCard vSCard)
{
	for (int num=0; num<MAX_THREAD; num++)
	{
		pList->SetItemText(num, 1, _T("None") );
		pList->SetItemText(num, 2, _T("None") );
	}
	for(int sc = 0; sc<(int)vSCard.size(); sc++)
	{
		pList->SetItemText(sc, 1, vSCard[sc].ReaderKey );
		pList->SetItemText(sc, 2, vSCard[sc].SCardName );
	}
	pList->Invalidate();
	return 0;
}
int CSCardIssue::DeleteSCardInfo(int index)
{
	pList->SetItemText(index, 1, _T("None") );
	pList->SetItemText(index, 2, _T("None") );
	pList->Invalidate();
	return 0;
}
int CSCardIssue::PrograssSetting(int index, int bar)
{
#ifdef _UNICODE
	wostringstream osItemText;
#else
	ostringstream osItemText;
#endif
	osItemText.str( _T( "" ) );
	osItemText << ( bar );
	pList->SetItemText( index, 4, osItemText.str().c_str() );
	pList->Invalidate();
	return 0;
}
int CSCardIssue::PrograssString(int index, CString str)
{
	pList->SetItemText(index, 3, str);
	pList->Invalidate();
	return 0;
}
void CSCardIssue::Callfunc(UINT callfunc)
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
void CSCardIssue::StartEvent()
{
	for (int num=0; num<MAX_THREAD; num++)
	{
		SetEvent(thEvent[num]);
	}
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
void CSCardIssue::LoadSCardInfo(int index)
{
	SCARDHANDLE scard=0;
	DWORD protocal;
	if(_SCARD->SCardConnect(index,protocal,scard))
	{
		CString Chipnum;
		CString version;
		CString info;
		CString te;
		if(_SCARD->CommandAll(scard,protocal,_SCAPDU::Mang_Roots,te))
		{
			if(_SCARD->CommandAll(scard,protocal,_SCAPDU::Mang_Chipnums,Chipnum,16,TRUE))
			{
				if(_SCARD->CommandAll(scard,protocal,_SCAPDU::Mang_AppVersions,version,4,TRUE))
				{
					if(_SCARD->CommandAll(scard,protocal,_SCAPDU::Mang_Info,info,34,TRUE))
					{
						CString chm=Chipnum;
						EnterCriticalSection(&g_CriticalSection);
						_SFILE::logfile(_T("%d번스래드:칩종류:%s"),index,chm.Mid(0,2)==_T("01")?_T("M350"):chm.Mid(0,2)==_T("02")?_T("AQ20"):_T("AQ20A"));
						_SFILE::logfile(_T("%d번스래드:제휴사코드:%s"),index,chm.Mid(2,4));
						_SFILE::logfile(_T("%d번스래드:발급년도:20%s"),index,chm.Mid(6,2));
						_SFILE::logfile(_T("%d번스래드:칩시리얼:%s"),index,chm.Mid(8,8));
						LeaveCriticalSection(&g_CriticalSection);//  크리티컬세션 작업 종료
						EnterCriticalSection(&g_CriticalSection);
						CString vr = version;
						_SFILE::logfile(_T("%d번스래드:버전:%s"),index,vr.Mid(0,4));
						LeaveCriticalSection(&g_CriticalSection);//  크리티컬세션 작업 종료
						EnterCriticalSection(&g_CriticalSection);
						CString ifo=info;
						_SFILE::logfile(_T("%d번스래드:발급기관:%s"),index,ifo.Mid(0,6)==_T("000001")?_T("애니쿼터스"):_T("모름"));
						_SFILE::logfile(_T("%d번스래드:발급인증기관:%s"),index,ifo.Mid(6,4)==_T("0001")?_T("애니쿼터스"):_T("모름"));
						_SFILE::logfile(_T("%d번스래드:날짜:%s"),index,ifo.Mid(10,8));
						LeaveCriticalSection(&g_CriticalSection);//  크리티컬세션 작업 종료
						EnterCriticalSection(&g_CriticalSection);
						CString cty=ifo.Mid(18,4);
						_SFILE::logfile(_T("%d번스래드:카드타입:%s"),index,cty==_T("0001")?_T("티머니"):cty==_T("0002")?_T("티머니메모리"):cty==_T("0003")?_T("스마트메모리"):_T("PokoPlug"));
						LeaveCriticalSection(&g_CriticalSection);//  크리티컬세션 작업 종료
						EnterCriticalSection(&g_CriticalSection);
						CString serv=ifo.Mid(22,4);
						_SFILE::logfile(_T("%d번스래드:카드서비스타입:%s"),index,cty==_T("0001")?_T("POKO"):cty==_T("0002")?_T("HSIT"):cty==_T("0003")?_T("NeT"):_T("AnyQ"));
						LeaveCriticalSection(&g_CriticalSection);//  크리티컬세션 작업 종료
					}
				}
			}
		}
		_SCARD->SCardDisConnect(scard);
	}
}
void CSCardIssue::InitChip(int index)
{
	SCARDHANDLE scard=0;
	DWORD protocal;
	if(_SCARD->SCardConnect(index,protocal,scard))
	{
		int step,progress=0;
		PrograssSetting(index,progress);
		Sleep(1);
		CString te;
		CString str;
		vector<int> data;
		int chip=0;
		PrograssString(index,_T("초기화"));
		Sleep(1);
		CString AQ20AKey;
		AQ20AKey.LoadString(_Module.GetResourceInstance(),IDS_ISSUE_AQ20A1012);
		str.LoadString(_Module.GetResourceInstance(),IDS_ISSUE_INITMYBKEY);
		_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
		step = 100/(data[1]-data[0]);
		if(_SCARD->CommandAll(scard,protocal,AQ20AKey,te))
		{
			for(chip = data[0]; chip<= data[1]; chip++)
			{
				str.LoadString(_Module.GetResourceInstance(),chip);
				if(_SCARD->CommandAll(scard,protocal,str,te)==FALSE)
				{
					break;	
				}
				PrograssSetting(index,(progress*step));
				Sleep(10);
				progress++;
			}
		}
		_SCARD->SCardDisConnect(scard);
		if(chip!=data[1]+1)
			PrograssString(index,_T("초기화 실패"));
		else
		{
			PrograssSetting(index,100);
			PrograssString(index,_T("초기화 성공"));
		}

		Sleep(1000);
	}
}