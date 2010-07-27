
#include "stdAfx.h"
#include "SCardIssue.h"
#include "IssueApdu.h"
#include "../scard/SmartCardApdu.h"

CRITICAL_SECTION CSCardIssue::g_CriticalSection;
//생성자
CSCardIssue::CSCardIssue(void):
pList(NULL),
bFuse(FALSE)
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
	pList->GetItemColours(0,3,back_rgbBackground,back_rgbText);
	_SFILE::logfile("%p",back_rgbBackground);
	pList->GetItemColours(0,4,back_rgbBackground4,back_rgbText4);
	_SFILE::logfile("%p",back_rgbBackground4);
	/*BYTE HostRandom[8];
	CString reStr;
	memset(HostRandom,0x00,8);
	srand(0xff) ;
	for ( int i = 0 ; i < 8 ; i++ )
	{
		HostRandom[i] = rand() % 0xff ;
		_SFILE::logfile("0x%X",HostRandom[i]);
	}
	_TYPE::ChangeHexCord(HostRandom,8,reStr);
	CapFileLoadding(0,"C:\\Program Files\\AnyQuitos\\Issue\\마이비\\080222.MyQ Certi(K).cap");
	CapFileLoadding(1,"C:\\Program Files\\AnyQuitos\\Issue\\마이비\\081215.MyQ Certi(S).cap");
	CapFileLoadding(2,"C:\\Program Files\\AnyQuitos\\Issue\\마이비\\080222.MyQ Mang.cap");
	CapFileLoadding(3,"C:\\Program Files\\AnyQuitos\\Issue\\마이비\\081208.MYbiEP_real.cap");*/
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
		LoadSCardInfo(index);
		//InitChip(index);
		//AppletRead(index);
	}
}
int CSCardIssue::TakeSCardInfo(vecSCard vSCard)
{
	for (int num=0; num<MAX_THREAD; num++)
	{
		pList->SetItemText(num, 1, _T("None") );
		pList->SetItemText(num, 2, _T("None") );
		pList->SetItemText(num, 3, _T("None") );
		pList->SetItemColours(num,3,back_rgbBackground,back_rgbText);
		pList->SetItemColours(num,4,back_rgbBackground4,back_rgbText4);
	}
	for(int sc = 0; sc<(int)vSCard.size(); sc++)
	{
		pList->SetItemText(sc, 1, vSCard[sc].ReaderKey );
		pList->SetItemText(sc, 2, vSCard[sc].SCardName );
		LoadSCardInfo(sc);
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
#define SUCCEEDNUM "5102"
#define FAILEDNUM  "5001"
int CSCardIssue::PrograssString(int index, CString str)
{
	pList->SetItemText(index, 3, str);
	if(str.Compare(SUCCEEDNUM)==0)
		pList->SetItemColours(index,3,0x0000FF00,0x00FFFFFF);
	else if(str.Compare(FAILEDNUM)==0)
		pList->SetItemColours(index,3,0x000000FF,0x0000FF00);
	else
	{
		pList->SetItemColours(index,3,0x000000FF,0x00FFFF00);
		pList->SetItemColours(index,4,0x000000FF,0x00FFFF00);
	}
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
BOOL CSCardIssue::InitChip(int index)
{
	BOOL returnvalue=FALSE;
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
		int vecloop;
		int chip=0;
		PrograssString(index,_T("초기화"));
		Sleep(1);
		CString AQ20AKey;
		//AQ20AKey.LoadString(_Module.GetResourceInstance(),IDS_ISSUE_AQ20A1012);
		AQ20AKey.LoadString(_Module.GetResourceInstance(),IDS_ISSUE_AQ20A0804);
		str.LoadString(_Module.GetResourceInstance(),IDS_ISSUE_INITMYBKEY);
		_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
		if(bFuse)// 퓨즈를 걸때는 루프를 2단계 더 실행한다
			vecloop=data[2]+1; //루프를 1번 더 돌아야 원하는 값을 얻는다
		else
			vecloop=data[1]+1;
		step = 100/(vecloop-data[0]);
		if(_SCARD->CommandAll(scard,protocal,AQ20AKey,te))
		{
			for(chip = data[0]; chip< vecloop; chip++)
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
		if(chip!=vecloop)
		{
			PrograssString(index,_T("초기화 실패"));
		}
		else
		{
			PrograssSetting(index,100);
			PrograssString(index,_T("초기화 성공"));
			returnvalue=TRUE;
		}
		Sleep(1000);
	}
	return returnvalue;
}

int CSCardIssue::FindInformation(int selectcap,CString szToken, int nPos, BYTE szReadFile[], long lDataSize)
{
	_SFILE::logfile("%s",szToken);
	int nNewPos=-1;
	COMPONENT_DATA pComponent;
	nNewPos = _STRING::BinaryToken(0,szReadFile,(LPSTR&)szToken,szToken.GetLength(),lDataSize);

	if ( nNewPos < 0 )
		return 0;
	int nLen = 0 ,  nTag = 0 , nInformLen = 0 , nCapPos = 0 ;
	BYTE szLen[4] ;
	memset( szLen , 0x00 , 4 ) ;
	pComponent.nTag = szReadFile[nNewPos] ;			// TAG -> 0x01
	szLen[0] = szReadFile[nNewPos+2] ;		// Length ( Header.cap 전체 길이 )
	szLen[1] = szReadFile[nNewPos+1] ;

	//	nNewPos += 2 ;	
	memcpy( (char*)&nInformLen , szLen , 2 ) ;
	pComponent.nLen = nInformLen + 3 ;			// TAG -> 0x01

	//	nNewPos += 2 ;
	memcpy( pComponent.szData , &szReadFile[nNewPos] , nInformLen+3 ) ;
	nNewPos = nNewPos + nInformLen + 3 ;	// 다음 cap 위치
	LoadCap[selectcap].push_back(pComponent);
	return nNewPos;
}
BOOL CSCardIssue::CapFileLoadding(int selectcap,CString fName)
{
	BOOL returnvalue=FALSE;
	CString str;
	int chip=0;
	vector<int> data;
	str.LoadString(_Module.GetResourceInstance(),IDS_CAPFILE_FOR);
	_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);

	LPBYTE bytecap;
	DWORD readlen = _SFILE::readfile(fName,bytecap);
	if(readlen)
	{
		for(chip = data[0]; chip<= data[1]; chip++)
		{
			str.LoadString(_Module.GetResourceInstance(),chip);
			FindInformation(selectcap,str,0,bytecap,readlen);
		}
		returnvalue=TRUE;
	}
	delete[] bytecap;bytecap=NULL;
	return returnvalue;
}
BOOL CSCardIssue::FindApplet(SCARDHANDLE scard, DWORD protocol, APPLETAPPLINK select)
{
	CString te;
	if(_SCARD->CommandAll(scard,protocol,_ISSUEAPDU::IssueLink(ISSUE_LINK_GET_MANAGER),te))
	{
		if(_SCARD->CommandAll(scard,protocol,_ISSUEAPDU::IssueLink(select),te))
		{
			return TRUE;
		}
	}
	return FALSE;
}

BOOL CSCardIssue::AppletRead(int index)
{
	BOOL returnvalue=FALSE;
	SCARDHANDLE scard=0;
	DWORD protocal;
	if(_SCARD->SCardConnect(index,protocal,scard))
	{
		if(FindApplet(scard,protocal,ISSUE_LINK_GET_CERTIK))
		{
			EnterCriticalSection(&g_CriticalSection);
			_SFILE::logfile("%d스래드:공인인증서 서명용 애플릿 있다",index);
			LeaveCriticalSection(&g_CriticalSection);//  크리티컬세션 작업 종료
		}
		if(FindApplet(scard,protocal,ISSUE_LINK_GET_CERTIS))
		{
			EnterCriticalSection(&g_CriticalSection);
			_SFILE::logfile("%d스래드:공인인증서 키분배용 애플릿 있다",index);
			LeaveCriticalSection(&g_CriticalSection);//  크리티컬세션 작업 종료
		}
		if(FindApplet(scard,protocal,ISSUE_LINK_GET_MANI))
		{
			EnterCriticalSection(&g_CriticalSection);
			_SFILE::logfile("%d스래드:메니지 애플릿 있다",index);
			LeaveCriticalSection(&g_CriticalSection);//  크리티컬세션 작업 종료
		}
		if(FindApplet(scard,protocal,ISSUE_LINK_GET_MYBI))
		{
			EnterCriticalSection(&g_CriticalSection);
			_SFILE::logfile("%d스래드:마이비 리얼 애플릿 있다",index);
			LeaveCriticalSection(&g_CriticalSection);//  크리티컬세션 작업 종료
		}
		_SCARD->SCardDisConnect(scard);
	}
	return TRUE;
}

BOOL CSCardIssue::InitExternalAuth(SCARDHANDLE scard, DWORD protocol)
{
	/*
	int nRet = 0 , nLen = 0 , nLen1 = 0 , L = 0 ;
	BYTE HostRandom[10] , CardRandom[10] , MAC_Data[10] , RetData[4] , CardCryptogram[10] ;
	BYTE S[48] , D[128] , szTemporary[20] , szSessionKey[20] , szResult[20] ;
	BYTE szData[20] ;

	memset( RetData , 0x00 , 4 ) ;
	memset( S , 0x00 , 48 ) ;
	memset( D , 0x00 , 128 ) ;
	memset( HostRandom , 0x00 , 10 ) ;
	memset( CardRandom , 0x00 , 10 ) ;
	memset( MAC_Data , 0x00 , 10 ) ;
	memset( CardCryptogram , 0x00 , 10 ) ;
	memset( szSessionKey , 0x00 , 20 ) ;

	srand(0xff) ;
	for ( int i = 0 ; i < 8 ; i++ )
		HostRandom[i] = rand() % 0xff ;
	CString recv;

	//00 A4 00 00 02 3F 00
	S[0] = 0x80 ;
	S[1] = 0x50 ;	// Init Update Instruction
	S[2] = 0x00 ;
	S[3] = 0x00 ;
	S[4] = 0x08 ;
	memcpy( &S[5] , &HostRandom[0] , 8 ) ;
	nLen = 13 ;

	CString hex;
	_TYPE::ChangeHexCord(HostRandom,8,hex);
	_ISSUEAPDU::CertiRandomLink(hex);
	CString te;
	if(_SCARD->CommandAll(scard,protocol,_ISSUEAPDU::CertiRandomLink(hex),te,0,TRUE))
	{
	}
	CString te;
	if(_SCARD->CommandAll(scard,protocol,_ISSUEAPDU::IssueLink(ISSUE_LINK_GET_MANAGER),te))
	{
		if(_SCARD->CommandAll(scard,protocol,_ISSUEAPDU::CertiRandomLink(hex),te,0,TRUE))
		{
			return TRUE;
		}
	}

//	nRet = SCManager.m_SCardTransmit_Byte(nLen,&S[0],&D[0]);
	memcpy( &RetData[0] , &D[nRet-2] , 2 ) ;

	if ( nRet < 1 )
	{
		return -100 ;
	}

	unsigned char OKValue[4] ;
	int SW1 = 0 , SW2 = 0 ;
	OKValue[0] = 0x90 ;
	OKValue[1] = 0x00 ;

	SW1 = RetData[0] ;
	SW2 = RetData[1] ;

	if ( SW1 == 0x61 )
	{
		nRet = GetResponse_Data(SW2, &Dest[0]) ;
		RetData[0] = 0x90 ;
		RetData[1] = 0x00 ;
	}
	else if ((SW1 == 0x90 ) && (nRet > 2))
	{
		memcpy( &Dest[0] , &D[0] , nRet ) ;
	}
	else
	{
		nRet = 0 ;
		return nRet ;
	}


	// Host Random은 이미 구함 // Host Random
	memcpy( CardRandom		, &Dest[0x0c] , 8 ) ;
	memcpy( CardCryptogram	, &Dest[0x14] , 8 ) ;
	memset( szTemporary , 0x00 , 20 ) ;
	memset( szResult , 0x00 , 20 ) ;
	memset( szData , 0x00 , 20 ) ;

	nRet = SessionKeyGeneration_SCP02( CardRandom , HostRandom , Kenc , szSessionKey ) ;
	//nRet = SessionKeyGeneration( CardRandom , HostRandom , Kenc , szSessionKey ) ;
	//AppendLog_Byte( szSessionKey , 8 ) ;

	memcpy( szData		, HostRandom , 8 ) ;	// generate card cryptogram data
	memcpy( &szData[8]	, CardRandom , 8 ) ;

	nRet = VOP_MAC( szResult , szData , szSessionKey , 16 ) ;

	//AppendLog_Byte( szResult , 8 ) ;

	if ( memcmp( szResult , CardCryptogram , 8 ) != 0 )
	{
		AfxMessageBox("Crypto Error") ;
		return -1 ;
	}


	memset( szData , 0x00 , 20 ) ;
	memset( szResult , 0x00 , 20 ) ;

	memcpy( szData		, CardRandom , 8 ) ;	// generate input data for host cryptogram data
	memcpy( &szData[8]	, HostRandom , 8 ) ;

	nRet = VOP_MAC( szResult , szData , szSessionKey , 16 ) ;

	//AppendLog_Byte( szResult , 8 ) ;

	memset( S , 0x00 , 48 ) ;
	S[0] = 0x84 ;
	S[1] = 0x82 ;
	S[2] = 0x00 ;
	S[3] = 0x00 ;
	S[4] = 0x10 ;
	memcpy( &S[5] , &szResult[0] , 8 ) ; 

	memset( szSessionKey , 0x00 , 20 ) ;

	nRet = MAC_KeyGeneration_SCP02( CardRandom , HostRandom , Kmac , szSessionKey ) ;
	//nRet = SessionKeyGeneration( CardRandom , HostRandom , Kmac , szSessionKey ) ;


	memset( szResult , 0x00 , 20 ) ;
	nRet = VOP_MAC_SCP02( szResult , S , szSessionKey , 13 ) ;
	//nRet = VOP_MAC( szResult , S , szSessionKey , 13 ) ;
	memcpy( &S[13] , szResult , 8 ) ;

	nLen = 21 ;

//	nRet = SCManager.m_SCardTransmit_Byte(nLen,&S[0],&D[0]);

	if ( nRet < 1 )
	{
		return -100 ;
	}
	memcpy( &RetData[0] , &D[0] , 2 ) ;
	SW1 = RetData[0] ;
	SW2 = RetData[1] ;
	if ( memcmp( &RetData[0] , &OKValue[0] , 2 ) == 0 )
		memcpy( &Dest[0] , &D[2] , nLen ) ;

*/
	return FALSE;
}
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
				CString chm=Chipnum;
				EnterCriticalSection(&g_CriticalSection);
				PrograssString(index,chm.Mid(2,4));
				_SFILE::logfile(_T("%d번스래드:칩종류:%s"),index,chm.Mid(0,2)==_T("01")?_T("M350"):chm.Mid(0,2)==_T("02")?_T("AQ20"):_T("AQ20A"));
				_SFILE::logfile(_T("%d번스래드:발급년도:20%s"),index,chm.Mid(6,2));
				_SFILE::logfile(_T("%d번스래드:칩시리얼:%s"),index,chm.Mid(8,8));
				LeaveCriticalSection(&g_CriticalSection);//  크리티컬세션 작업 종료
			}
			if(_SCARD->CommandAll(scard,protocal,_SCAPDU::Mang_Info,info,34,TRUE))
			{
				EnterCriticalSection(&g_CriticalSection);
				CString ifo=info;
				_SFILE::logfile(_T("%d번스래드:발급기관:%s"),index,ifo.Mid(0,6)==_T("000001")?_T("애니쿼터스"):_T("모름"));
				_SFILE::logfile(_T("%d번스래드:발급인증기관:%s"),index,ifo.Mid(6,4)==_T("0001")?_T("애니쿼터스"):_T("모름"));
				_SFILE::logfile(_T("%d번스래드:날짜:%s"),index,ifo.Mid(10,8));
				CString cty=ifo.Mid(18,4);
				_SFILE::logfile(_T("%d번스래드:카드타입:%s"),index,cty==_T("0001")?_T("티머니"):cty==_T("0002")?_T("티머니메모리"):cty==_T("0003")?_T("스마트메모리"):_T("PokoPlug"));
				CString serv=ifo.Mid(22,4);
				_SFILE::logfile(_T("%d번스래드:카드서비스타입:%s"),index,cty==_T("0001")?_T("POKO"):cty==_T("0002")?_T("HSIT"):cty==_T("0003")?_T("NeT"):_T("AnyQ"));
				LeaveCriticalSection(&g_CriticalSection);//  크리티컬세션 작업 종료
			}
		}
		_SCARD->SCardDisConnect(scard);
	}
}