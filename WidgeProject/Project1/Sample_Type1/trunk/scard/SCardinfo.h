#ifndef __SCARDINFO_H__
#define __SCARDINFO_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CSCardCommunit;
#define  MAX_KEY 5
class CSCardinfo
{
	vecSCard IssueSCard;
	CString IssueKey;
	size_t SCvecSize;
	CSCardCommunit* SCardCommunit;
public:
	//생성자
	CSCardinfo(void);
	//소멸자
	~CSCardinfo(void);
	//스마트카드 정보 초기화 함수
	void init();
	//인터페이스 함수에서 임의 함수 호출하기 위해 만든 함수
	void Callfunc(UINT callfunc);
	//스마트카드 정보를 저장하기 위한 함수
	int SmartCardSetting(vecString _scard);
	//스마트카드 정보 저장 변수에 값이 스트링이 있는가 검사
	BOOL VecExistStringFind(vecSCard vec ,CString  str);
	//스트카드 정보를 리스트 컨트롤에 보여주기 위한 함수
	int TakeSCardList();
	// 스텝함수
	void step(float _et);
	//스마트카드의 정보가 운영체제에서 인식하였다는 메시지가 들어올 때 저장하기 위해 호출
	CString SCDeviceInfo(LPTSTR _deviceinfo);
	//스마트카드 정보가 운영체제에서 삭제되었다는 메시지가 올 때 삭제하기 위해 호출
	CString SCDeviceInfoDel(LPTSTR _deviceinfo);
	//스마트카드 스래드별로 연겨를 맺는 함수
	BOOL SCardConnect(int index,DWORD& ActiveProtocol, SCARDHANDLE& hCard);
	//스마트카드 연결을 해지하기 위해 호출
	BOOL SCardDisConnect(SCARDHANDLE hCard);
	//T0 사용시
	BOOL CommandT0(SCARDHANDLE scard, CString apdu, CString& recv, int nCount=0, BOOL brecv=0);
	//T1 사용 시
	BOOL CommandT1(SCARDHANDLE scard, CString apdu, CString& recv, int nCount=0, BOOL brecv=0);
	//T0, T1 사용하는 드라이버에 따라 사용하기 위한 함수
	BOOL CommandAll(SCARDHANDLE scard,DWORD Protocol, CString apdu, CString& recv, int nCount=0, BOOL brecv=0);
};
#endif//#ifndef __SCARDINFO_H__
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
//void CSCardIssue::LoadSCardInfo(int index)
//{
//	SCARDHANDLE scard=0;
//	DWORD protocal;
//	if(_SCARD->SCardConnect(index,protocal,scard))
//	{
//		CString Chipnum;
//		CString version;
//		CString info;
//		CString te;
//		if(_SCARD->CommandAll(scard,protocal,_SCAPDU::Mang_Roots,te))
//		{
//			if(_SCARD->CommandAll(scard,protocal,_SCAPDU::Mang_Chipnums,Chipnum,16,TRUE))
//			{
//				if(_SCARD->CommandAll(scard,protocal,_SCAPDU::Mang_AppVersions,version,4,TRUE))
//				{
//					if(_SCARD->CommandAll(scard,protocal,_SCAPDU::Mang_Info,info,34,TRUE))
//					{
//						CString chm=Chipnum;
//						EnterCriticalSection(&g_CriticalSection);
//						_SFILE::logfile(_T("%d번스래드:칩종류:%s"),index,chm.Mid(0,2)==_T("01")?_T("M350"):chm.Mid(0,2)==_T("02")?_T("AQ20"):_T("AQ20A"));
//						_SFILE::logfile(_T("%d번스래드:제휴사코드:%s"),index,chm.Mid(2,4));
//						_SFILE::logfile(_T("%d번스래드:발급년도:20%s"),index,chm.Mid(6,2));
//						_SFILE::logfile(_T("%d번스래드:칩시리얼:%s"),index,chm.Mid(8,8));
//						LeaveCriticalSection(&g_CriticalSection);//  크리티컬세션 작업 종료
//						EnterCriticalSection(&g_CriticalSection);
//						CString vr = version;
//						_SFILE::logfile(_T("%d번스래드:버전:%s"),index,vr.Mid(0,4));
//						LeaveCriticalSection(&g_CriticalSection);//  크리티컬세션 작업 종료
//						EnterCriticalSection(&g_CriticalSection);
//						CString ifo=info;
//						_SFILE::logfile(_T("%d번스래드:발급기관:%s"),index,ifo.Mid(0,6)==_T("000001")?_T("애니쿼터스"):_T("모름"));
//						_SFILE::logfile(_T("%d번스래드:발급인증기관:%s"),index,ifo.Mid(6,4)==_T("0001")?_T("애니쿼터스"):_T("모름"));
//						_SFILE::logfile(_T("%d번스래드:날짜:%s"),index,ifo.Mid(10,8));
//						LeaveCriticalSection(&g_CriticalSection);//  크리티컬세션 작업 종료
//						EnterCriticalSection(&g_CriticalSection);
//						CString cty=ifo.Mid(18,4);
//						_SFILE::logfile(_T("%d번스래드:카드타입:%s"),index,cty==_T("0001")?_T("티머니"):cty==_T("0002")?_T("티머니메모리"):cty==_T("0003")?_T("스마트메모리"):_T("PokoPlug"));
//						LeaveCriticalSection(&g_CriticalSection);//  크리티컬세션 작업 종료
//						EnterCriticalSection(&g_CriticalSection);
//						CString serv=ifo.Mid(22,4);
//						_SFILE::logfile(_T("%d번스래드:카드서비스타입:%s"),index,cty==_T("0001")?_T("POKO"):cty==_T("0002")?_T("HSIT"):cty==_T("0003")?_T("NeT"):_T("AnyQ"));
//						LeaveCriticalSection(&g_CriticalSection);//  크리티컬세션 작업 종료
//					}
//				}
//			}
//		}
//		_SCARD->SCardDisConnect(scard);
//	}
//}
