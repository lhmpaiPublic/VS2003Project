
#include "stdAfx.h"
#include "SCardIssue.h"
#include "IssueApdu.h"
#include "../scard/SmartCardApdu.h"

//생성자
CSCardIssue::CSCardIssue(void):
pList(NULL),
pDivideList(NULL),
bFuse(FALSE),
DeviceLoopSize(0)
{
	for (int num=0; num<MAX_THREAD; num++)
	{
		chiploop[num]=FALSE;
		appletloop[num]=FALSE;
		inquiryloop[num]=FALSE;
		bIssue[num]=FALSE;
		mangsetloop[num]=FALSE;
		appdelloop[num]=FALSE;
		mybiinfoloop[num]=FALSE;
	}
}
//소멸자
CSCardIssue::~CSCardIssue(void)
{
	for (int num=0; num<MAX_THREAD; num++)
	{
		loop[num]=0;
		SetEvent(thEvent[num]);
	}
	Applet.clear();
	WaitForMultipleObjects(MAX_THREAD, hThreads, TRUE, INFINITE);
	for (int num=0; num<MAX_THREAD; num++)
	{
		if(hThreads[num])
		{
			CloseHandle(hThreads[num]);hThreads[num]=NULL;
		}
		if(thEvent[num])
		{
			CloseHandle(thEvent[num]); thEvent[num]=NULL;
		}
		if(waitEvent[num])
		{
			CloseHandle(waitEvent[num]); waitEvent[num]=NULL;
		}
	}
}
void CSCardIssue::init(vecString capdata)
{
	pList = CMainDlg::mdlg->GetList();
	pDivideList = CMainDlg::mdlg->GetDivideList();
	BackupLIstColor();

	Applet.clear();
	//삭제 아이템 초기화
	for(int init = 0; init<MAX_THREAD; init++)
	{
		Delappkind[init].clear();
	}
	for(int capload = 0; capload<(int)capdata.size(); capload++)
	{
		CapFileLoadding(capdata[capload]);
	}
}
void CSCardIssue::BackupLIstColor()
{
	for(int ap = 1; ap < APPLET_DEVICELISTSIZE; ap++)
	{
		ListColorBackup col;
		pList->GetItemColours(0,ap,col.grand_rgb,col.text_rgb);
		vecListColor.push_back(col);
	}
	for(int ap = 1; ap < APPLET_DIVEDESIZE; ap++)
	{
		ListColorBackup col;
		pDivideList->GetItemColours(0,ap,col.grand_rgb,col.text_rgb);
		vecDivideListColor.push_back(col);
	}
}
void CSCardIssue::FuseSet(BOOL _bFuse)
{
	bFuse=_bFuse;
}
void CSCardIssue::MakeThread()
{
	memset(dwThId, 0, sizeof(dwThId)/sizeof(dwThId[0]));
	memset(hThreads, 0, sizeof(hThreads)/sizeof(hThreads[0]));
	memset(thEvent, 0, sizeof(thEvent)/sizeof(thEvent[0]));
	memset(waitEvent, 0, sizeof(waitEvent)/sizeof(waitEvent[0]));
	memset(loop, 1, sizeof(loop)/sizeof(loop[0]));
	for (int num = 0; num<MAX_THREAD; num++)
	{
		thEvent[num] = CreateEvent(NULL, FALSE, FALSE, NULL);
		waitEvent[num] = CreateEvent(NULL, FALSE, FALSE, NULL);
		hThreads[num]=CreateThread(NULL, 0, ThreadFunc, (LPVOID)num,0, &dwThId[num]);
		SetThreadPriority(hThreads[num], THREAD_PRIORITY_HIGHEST);
	}
}
DWORD WINAPI CSCardIssue::ThreadFunc(LPVOID param)
{
//***********인덱스 키값******************************************************/
	int indexvalue = (int)param;
	CStaticDataInitCriticalSectionLock sec;
	sec.Lock();
	CString dt;
	dt.Format("*.%d번스래드 시작--", indexvalue);
	CMainDlg::mdlg->ListBoxDisplay(_T(dt));
	sec.Unlock();
//**************************************************************************/
	_ISSUE->IssueFunc(indexvalue);
	return 0;
}
int slep[MAX_THREAD]={1,200,400,600,800};
void CSCardIssue::IssueFunc(int index)
{
//*****************초기화 작업을 한다*********************************//

	BOOL bNext;
//********************************************************************//
	while (TRUE)
	{
		WaitForSingleObject(thEvent[index], INFINITE);
		if(!loop[index])
			break;
		_TIMEC::SetWait(waitEvent[index], slep[index]);
		bNext=TRUE;
		initListColor(index);
		if(chiploop[index])
		{
			bNext = InitChip(index);
		}
		if(appletloop[index]&&bNext)
		{
			bNext = SCardIssue(index);
		}
		if(mangsetloop[index]&&bNext)
		{
			bNext = MangCardData(index);
		}
		if(appdelloop[index])
		{
			bNext = AppletDel(index);
		}
		if(inquiryloop[index]&&bNext)
		{
			AppletRead(index);
			LoadSCardInfo(index);
		}
		if(mybiinfoloop[index])
		{
			MybiAppletInfo(index);
		}

		chiploop[index]=FALSE;
		appletloop[index]=FALSE;
		mangsetloop[index]=FALSE;
		inquiryloop[index]=FALSE;
		appdelloop[index]=FALSE;
		mybiinfoloop[index]=FALSE;
		bIssue[index]=FALSE;
	}
}
BOOL CSCardIssue::IssueThreadFind()
{
	for(int dv = 0; dv<DeviceLoopSize; dv++)
	{
		if(bIssue[dv])
			return TRUE;
	}
	return FALSE;
}
int CSCardIssue::TakeSCardInfo(vecSCard vSCard)
{
	initDivideListColor();
	initListColor();
	for(int sc = 0; sc<(int)vSCard.size(); sc++)
	{
		pList->SetItemText(sc, 1, vSCard[sc].ReaderKey );
		pList->SetItemText(sc, 2, vSCard[sc].SCardName );
	}
	DeviceLoopSize=(int)vSCard.size();
	pList->Invalidate();
	return 0;
}
void CSCardIssue::initDivideListColor()
{
	for (int num=0; num<MAX_THREAD; num++)
	{
		pDivideList->SetItemText(num, 1, _T("None") );
		pDivideList->SetItemColours(num,1,vecDivideListColor[0].grand_rgb,vecDivideListColor[0].text_rgb);
		pDivideList->SetItemText(num, 2, _T("None") );
		pDivideList->SetItemColours(num,2,vecDivideListColor[1].grand_rgb,vecDivideListColor[1].text_rgb);
		pDivideList->SetItemText(num, 3, _T("None") );
		pDivideList->SetItemColours(num,3,vecDivideListColor[2].grand_rgb,vecDivideListColor[2].text_rgb);
		pDivideList->SetItemText(num, 4, _T("None") );
		pDivideList->SetItemColours(num,4,vecDivideListColor[3].grand_rgb,vecDivideListColor[3].text_rgb);
	}
	pDivideList->Invalidate();
}
void CSCardIssue::initListColor()
{
	for (int num=0; num<MAX_THREAD; num++)
	{
		pList->SetItemText(num, 1, _T("None") );
		pList->SetItemColours(num,1,vecDivideListColor[0].grand_rgb,vecDivideListColor[0].text_rgb);
		pList->SetItemText(num, 2, _T("None") );
		pList->SetItemColours(num,2,vecDivideListColor[1].grand_rgb,vecDivideListColor[1].text_rgb);
		pList->SetItemText(num, 3, _T("None") );
		pList->SetItemColours(num,3,vecDivideListColor[2].grand_rgb,vecDivideListColor[2].text_rgb);
		pList->SetItemText(num, 4, _T("0") );
		pList->SetItemColours(num,4,vecDivideListColor[3].grand_rgb,vecDivideListColor[3].text_rgb);
	}
	pList->Invalidate();
}
void CSCardIssue::initListColor(int index)
{
	pList->SetItemColours(index,1,vecDivideListColor[0].grand_rgb,vecDivideListColor[0].text_rgb);
	pList->SetItemColours(index,2,vecDivideListColor[1].grand_rgb,vecDivideListColor[1].text_rgb);
	pList->SetItemColours(index,3,vecDivideListColor[2].grand_rgb,vecDivideListColor[2].text_rgb);
	pList->SetItemText(index, 3, _T("None") );
	pList->SetItemColours(index,4,vecDivideListColor[3].grand_rgb,vecDivideListColor[3].text_rgb);
	pList->Invalidate();
}
void CSCardIssue::SetDivideListColor(int index, int column, BOOL bIsApplet, CString str)
{
	COLORREF rgbgrand, rgbtext;
	if(bIsApplet)
	{
		rgbgrand=RGB(0,255,0);rgbtext=RGB(255,255,255);
	}
	else
	{
		rgbgrand=RGB(0,0,255);rgbtext=RGB(255,255,0);
	}
	pDivideList->SetItemText(index, column, _T(str) );
	pDivideList->SetItemColours(index,column,rgbgrand,rgbtext);
	pDivideList->Invalidate();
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
#define COMPANY_NULL "0000"
int CSCardIssue::CompanyPrograssString(int index, CString str)
{
	pList->SetItemText(index, 3, str);
	if(str.Right(4).Compare(COMPANY_NULL)==0)
		pList->SetItemColours(index,3,0x000000FF,0x0000FF00);
	else
		pList->SetItemColours(index,3,0x0000FF00,0x00FFFFFF);
	pList->Invalidate();
	return 0;
}
void CSCardIssue::CardMoneyInfo(int index, CString str)
{
	pList->SetItemText(index, 3, str);
	pList->SetItemColours(index,3,0x0000FF00,0x00FFFFFF);
	pList->Invalidate();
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
void CSCardIssue::StartEvent(BOOL binit, BOOL bapp, BOOL bMag, BOOL bquiry, BOOL bmybiinfo)
{
	initDivideListColor();
	for (int num=0; num<DeviceLoopSize; num++)
	{
		if(bIssue[num]==FALSE)
		{
			if(binit)
				chiploop[num]=TRUE;
			if(bapp)
				appletloop[num]=TRUE;
			if(bMag)
				mangsetloop[num]=TRUE;
			if(bquiry)
				inquiryloop[num]=TRUE;
			if(bmybiinfo)
				mybiinfoloop[num]=TRUE;
			bIssue[num]=TRUE; SetEvent(thEvent[num]); 
		}
	}
}
void CSCardIssue::DelEvent(vecDelApp Appdel)
{
	for(int init = 0; init<MAX_THREAD; init++)
	{
		Delappkind[init].clear();
	}
	for(int del = 0; del<(int)Appdel.size(); del++)
	{
		int loop = Appdel[del].Threadindex;
		Delappkind[loop].resize(Appdel[del].Appkind.size());
		copy(Appdel[del].Appkind.begin(),Appdel[del].Appkind.end(),Delappkind[loop].begin());
		if(bIssue[loop]==FALSE)
		{
			appdelloop[loop]=TRUE;
			inquiryloop[loop]=TRUE;
			bIssue[loop]=TRUE; SetEvent(thEvent[loop]); 
		}
	}
}
BOOL CSCardIssue::InitChipCommand(SCARDHANDLE scard, DWORD protocol)
{
	CString AQ20AKey;
	CString te;
	//칩 코드에 따라서 발급 칩 코드가 틀려짐
	int uchip = CMainDlg::mdlg->GetChipCode();
	AQ20AKey.LoadString(_Module.GetResourceInstance(),uchip);
	if(_SCARD->CommandAll(scard,protocol,AQ20AKey,te))
	{
		return TRUE;
	}
	return FALSE;
}
BOOL CSCardIssue::InitChip(int index)
{
	BOOL returnvalue=FALSE;
	SCARDHANDLE scard=0;
	DWORD protocal;
	BOOL bChipError=FALSE;
	if(_SCARD->SCardConnect(index,protocal,scard))
	{
		CString te;
		CString str;
		vector<int> data;
		int vecloop=0;
		int chip=0;
		int step,progress=0;
		PrograssSetting(index,progress);
		_TIMEC::SetWait(waitEvent[index], 1);
		PrograssString(index,_T("초기화"));
		_TIMEC::SetWait(waitEvent[index], 1);
		//발급키 설정 상태를 콤보박스에서 불러 오기 위한 부분
		data.clear();
		CString strKey;
		strKey.LoadString(_Module.GetResourceInstance(),IDS_COMBO_KEYDIVIDE);
		_STRING::Tokenize((LPSTR)(LPCTSTR)strKey, data);
		int maxload=data[2]+1;
		for(int load = data[1], intkey = IDS_ISSUE_INITTESTKEY; load< maxload; load++, intkey++)
		{
			CString lostr;
			lostr.LoadString(_Module.GetResourceInstance(),load);
			if(CMainDlg::mdlg->GetKeyTypeString().Compare(lostr)==0)
			{
				str.LoadString(_Module.GetResourceInstance(),intkey);
				break;
			}
		}
		data.clear();
		_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
		//프로그래스 바 진행 설정
		//키에 따른 분류가 있음
		step = 100/((data[5]-data[0])+1);
		if(InitChipCommand(scard,protocal))
		{
			vecloop=data[1]+1;
			for(chip = data[0]; chip< vecloop; chip++)
			{
				str.LoadString(_Module.GetResourceInstance(),chip);
				if(_SCARD->CommandAll(scard,protocal,str,te)==FALSE)
				{
					break;	
				}
				PrograssSetting(index,(progress*step));
				_TIMEC::SetWait(waitEvent[index], 1);
				progress++;
			}
			if(chip==vecloop)
			{
				vecloop=data[3]+1;
				for(chip = data[2]; chip< vecloop; chip++)
				{
					str.LoadString(_Module.GetResourceInstance(),chip);
					if(_SCARD->CommandAll(scard,protocal,str,te)==FALSE)
					{
						break;	
					}
					PrograssSetting(index,(progress*step));
					_TIMEC::SetWait(waitEvent[index], 1);
					progress++;
				}
			}
			if(chip==vecloop)
			{
				vecloop=data[5]+1;
				for(chip = data[4]; chip< vecloop; chip++)
				{
					str.LoadString(_Module.GetResourceInstance(),chip);
					if(_SCARD->CommandAll(scard,protocal,str,te)==FALSE)
					{
						break;	
					}
					PrograssSetting(index,(progress*step));
					_TIMEC::SetWait(waitEvent[index], 1);
					progress++;
				}
				returnvalue=TRUE;
			}
			if(bFuse&&chip==vecloop)
			{
				returnvalue=TRUE;
				vecloop=data[7]+1;
				for(chip = data[6]; chip< vecloop; chip++)
				{
					str.LoadString(_Module.GetResourceInstance(),chip);
					if(_SCARD->CommandAll(scard,protocal,str,te)==FALSE)
					{
						break;	
					}
				}
				returnvalue=TRUE;
			}
		}
		else
		{
			bChipError=TRUE;
		}
		_SCARD->SCardDisConnect(scard);
		if(bChipError==FALSE&&returnvalue==FALSE)
		{
			PrograssString(index,_T("초기화 실패"));
			PrograssSetting(index,0);
		}
		else if(bChipError)
		{
			PrograssString(index,_T("칩구분 에러"));
			PrograssSetting(index,0);
		}
		else
		{
			CStaticDataInitCriticalSectionLock sec;
			sec.Lock();
			CString dt;
			dt.Format("*.%d번스래드==> 초기화 완료--", index);
			CMainDlg::mdlg->ListBoxDisplay(_T(dt));
			sec.Unlock();

			PrograssSetting(index,100);
			PrograssString(index,_T("초기화 성공"));
		}
	}
	return returnvalue;
}

COMPONENT_DATA CSCardIssue::FindInformation(CString szToken, int nPos, BYTE szReadFile[], long lDataSize)
{
	int nNewPos=-1;
	COMPONENT_DATA pComponent;
	memset(&pComponent,0,sizeof(COMPONENT_DATA));
	memcpy(pComponent.name,szToken,szToken.GetLength());
	nNewPos = _STRING::BinaryToken(0,szReadFile,(LPSTR&)szToken,szToken.GetLength(),lDataSize);
	if ( nNewPos < 0 )
	{
		return pComponent; //컴포넌트 파일이 없어도 저장은 해둔다
	}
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
	memcpy( pComponent.szData , &szReadFile[nNewPos] , nInformLen+3 ) ; //Tag와 길이 더한 길이 인듯
	//nNewPos = nNewPos + nInformLen + 3 ;	                            // 다음 cap 위치        
	return pComponent;
}
BOOL CSCardIssue::CapFileLoadding(CString fName)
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
		APPLET_DATA appdat;
		memset(&appdat,0,sizeof(APPLET_DATA));
		for(chip = data[0]; chip<= data[1]; chip++)
		{
			str.LoadString(_Module.GetResourceInstance(),chip);
			appdat.data.push_back(FindInformation(str,0,bytecap,readlen));
		}
		returnvalue=TRUE;
		memcpy(appdat.name,fName,fName.GetLength());
		SetComponent(appdat);
		Applet.push_back(appdat);
	}
	delete[] bytecap;bytecap=NULL;
	return returnvalue;
}
BOOL CSCardIssue::SetComponent(APPLET_DATA& appdat)
{
	BOOL returnvalue=FALSE;
	int nLen = 0;

	COMPONENT_DATA pComponent1, pComponent4;
	CString comp;
	comp.LoadString(_Module.GetResourceInstance(),IDS_CAPFILE_HEADER);
	GetCapcompo(appdat,comp, pComponent1);
	comp.LoadString(_Module.GetResourceInstance(),IDS_CAPFILE_APPLET);
	GetCapcompo(appdat,comp, pComponent4);

	CString szAppletAID, szString;
	CString  szAIDTemp,s;
	memset( appdat.Component , 0x00 , MAX_PATH) ;
	appdat.CompoLen = 0 ;
	nLen = pComponent1.szData[12] + 1 ;
	appdat.appLen = nLen - 1;
	memcpy( appdat.Component , &pComponent1.szData[12] , nLen ) ; // Package AID
	appdat.CompoLen += nLen ;

	// Appelt aid
	nLen = pComponent4.szData[4] + 1 ;
	memcpy( &appdat.Component[appdat.CompoLen] , &pComponent4.szData[4] , nLen ) ; // Package AID
	appdat.CompoLen += nLen ;
	nLen = pComponent4.szData[4] + 1 ;
	memcpy( &appdat.Component[appdat.CompoLen] , &pComponent4.szData[4] , nLen ) ; // Package AID
	appdat.CompoLen += nLen ;
	return returnvalue;
}
BOOL CSCardIssue::FindApplet(SCARDHANDLE scard, DWORD protocol, APPLETAPPLINK select)
{
	CString te;
	if(_SCARD->CommandAll(scard,protocol,_ISSUEAPDU::IssueLink(select),te))
	{
		return TRUE;
	}
	return FALSE;
}
BOOL CSCardIssue::SelectMainManager(SCARDHANDLE scard, DWORD protocol)
{
	CString te;
	if(_SCARD->CommandAll(scard,protocol,_ISSUEAPDU::IssueLink(ISSUE_LINK_GET_MANAGER),te))
	{
		return TRUE;
	}
	return FALSE;
}
vecString CSCardIssue::AppletParsing(CString str)
{
	int len=0;
	vecString vecApplet;
	vecApplet.clear();
	while(str.GetLength()>len)
	{
		CString applen = str.Mid(len,2);
		len+=2;
		int napplen=atoi(applen)*2;
		CString AppletAid = str.Mid(len,napplen);
		len+=napplen;
		vecApplet.push_back(AppletAid);
		len+=4;
	}
	return vecApplet;
}
BOOL CSCardIssue::AppletFind(CString str, vecString vecapplet)
{
	vecStringIt it = find(vecapplet.begin(),vecapplet.end(),str);
	if(it!=vecapplet.end())
	{
		return TRUE;
	}
	return FALSE;
}
void CSCardIssue::AppletRead(int index)
{
	SCARDHANDLE scard=0;
	DWORD protocal;
	if(_SCARD->SCardConnect(index,protocal,scard))
	{
		if(SelectMainManager(scard,protocal))
		{
			CString te;
			if(InitExternalAuth(scard,protocal,te,0,TRUE))
			{
				vecString appl;
				appl.clear();
				if(_SCARD->CommandAll(scard,protocal,_ISSUEAPDU::Issue_Findapplet_Commend,te,0,TRUE))
				{
					appl=AppletParsing(te);
				}
				if(AppletFind(_ISSUEAPDU::Issue_Key_App_Aid,appl))
					SetDivideListColor(index,1,TRUE,"있다");
				else
					SetDivideListColor(index,1,FALSE);
				if(AppletFind(_ISSUEAPDU::Issue_Certi_Sign_App_Aid,appl))
					SetDivideListColor(index,2,TRUE,"있다");
				else
					SetDivideListColor(index,2,FALSE);
				if(AppletFind(_ISSUEAPDU::Issue_Mang_App_Aid,appl))
					SetDivideListColor(index,3,TRUE,"있다");
				else
					SetDivideListColor(index,3,FALSE);
				if(AppletFind(_ISSUEAPDU::Issue_Mybi_Real_App_Aid,appl))
					SetDivideListColor(index,4,TRUE,"있다(R)");
				else if(AppletFind(_ISSUEAPDU::Issue_Mybi_Test_App_Aid,appl))
					SetDivideListColor(index,4,TRUE,"있다(T)");
				else
					SetDivideListColor(index,4,FALSE);
			}
		}
		CStaticDataInitCriticalSectionLock sec;
		sec.Lock();
		CString dt;
		dt.Format("*.%d번스래드==> 애플릿 조회 완료--", index);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		sec.Unlock();
		_SCARD->SCardDisConnect(scard);
	}
}

BOOL CSCardIssue::InitExternalAuth(SCARDHANDLE scard, DWORD protocol, CString& rete, int relen, BOOL bredt)
{
	int nRet = 0 , nLen = 0 , nLen1 = 0 , L = 0 ;
	BYTE HostRandom[10] , MAC_Data[10] ,CardRandom[10],CardCryptogram[10], RetData[4];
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
	{
		HostRandom[i] = rand() % 0xff ;
	}
	CString hex;
	CString randomapdu;
	_TYPE::ChangeHexCord(HostRandom,8,hex);
	randomapdu = _ISSUEAPDU::CertiRandomLink(hex);
	CString te;
	if(SelectMainManager(scard,protocol))
	{
		if(_SCARD->CommandAll(scard,protocol,randomapdu,te,0,TRUE))
		{
			LPBYTE cardDest;
			cardDest = new BYTE[te.GetLength()+1];
			_TYPE::ChangeHexCord(te,cardDest);
			memcpy( CardRandom		, &cardDest[0x0c] , 8 ) ;
			memcpy( CardCryptogram	, &cardDest[0x14] , 8 ) ;
			delete[] cardDest;

			CString enc;
			CString mac;
			BYTE Kenc[20] , Kmac[20] ;
			memset( Kenc , 0x00 , 20 ) ;
			memset( Kmac , 0x00 , 20 ) ;
			UINT enc_resourcetype,mac_resourcetype;
			//마이비 키와 테스트 키 만 구분
			CString KeyDivide;
			KeyDivide.LoadString(_Module.GetResourceInstance(),IDS_COMBO_KEYDIVIDE_MYBI);
			if(CMainDlg::mdlg->GetKeyTypeString().Compare(KeyDivide)==0)
			{
				enc_resourcetype=IDS_CERTI_MYBIKEY_KENC;mac_resourcetype=IDS_CERTI_MYBIKEY_KMAC;
			}
			else
			{
				enc_resourcetype=IDS_CERTI_TESTKEY_KENC;mac_resourcetype=IDS_CERTI_TESTKEY_KMAC;
			}
			enc.LoadString(_Module.GetResourceInstance(),enc_resourcetype);
			_TYPE::ChangeHexCord(enc,Kenc);
			mac.LoadString(_Module.GetResourceInstance(),mac_resourcetype);
			_TYPE::ChangeHexCord(enc,Kmac);

			memset( szTemporary , 0x00 , 20 ) ;
			memset( szResult , 0x00 , 20 ) ;
			memset( szData , 0x00 , 20 ) ;

			nRet = _DES->SessionKeyGeneration_SCP02(CardRandom, HostRandom , Kenc , szSessionKey ) ;


			memcpy( szData		, HostRandom , 8 ) ;	// generate card cryptogram data
			memcpy( &szData[8]	, CardRandom , 8 ) ;

			nRet = _DES->VOP_MAC( szResult , szData , szSessionKey , 16 ) ;

			//AppendLog_Byte( szResult , 8 ) ;

			if ( memcmp( szResult , CardCryptogram , 8 ) != 0 )
			{
				return FALSE;
			}
			memset( szData , 0x00 , 20 ) ;
			memset( szResult , 0x00 , 20 ) ;
			memcpy( szData		, CardRandom , 8 ) ;	// generate input data for host cryptogram data
			memcpy( &szData[8]	, HostRandom , 8 ) ;
			nRet = _DES->VOP_MAC( szResult , szData , szSessionKey , 16 ) ;

			memset( S , 0x00 , 48 ) ;
			S[0] = 0x84 ;
			S[1] = 0x82 ;
			S[2] = 0x00 ;
			S[3] = 0x00 ;
			S[4] = 0x10 ;
			memcpy( &S[5] , &szResult[0] , 8 ) ; 
			memset( szSessionKey , 0x00 , 20 ) ;
			nRet = _DES->MAC_KeyGeneration_SCP02( CardRandom , HostRandom , Kmac , szSessionKey ) ;
			memset( szResult , 0x00 , 20 ) ;
			nRet = _DES->VOP_MAC_SCP02( szResult , S , szSessionKey , 13 ) ;
			memcpy( &S[13] , szResult , 8 ) ;
			nLen = 21 ;

			CString apdu;
			_TYPE::ChangeHexCord(S,nLen,apdu);
			if(_SCARD->CommandAll(scard,protocol,apdu,rete,relen,bredt))
			{
				return TRUE;
			}
		}
	}
	return FALSE;
}

int CSCardIssue::LoadHeader(int index, SCARDHANDLE scard, DWORD protocol,COMPONENT_DATA pComponent,int capTotallen)
{
	int nLen = 0;
	BYTE szAID[30];
	memset(szAID,0x00, 30);
	nLen = pComponent.szData[12]+1;
	memcpy(&szAID[0],&pComponent.szData[12],nLen);
	CString compare;
	BYTE szCardData[MAX_PATH];
	_TYPE::ChangeHexCord(&szAID[0],6,compare);
	//공인인증서 예외 처리 부분
	if(compare.Compare(_ISSUEAPDU::Issue_CertiApp)==0)
	{
		memset( szCardData , 0x00 , MAX_PATH ) ;
		CString szString = "08A000000003000000000000";
		int len = szString.GetLength()/2;
		_TYPE::ChangeHexCord(szString,szCardData);
		memcpy(&szAID[nLen],&szCardData[0],len);
		nLen+=len;
	}
	else
		nLen+=4;
	InstallForLoad(scard,protocol,szAID,nLen);

	BYTE szTemp[4];
	memset( szTemp , 0x00 , 4 ) ;
	memcpy( szTemp , (unsigned char*)&capTotallen , 2 ) ;
	memset( szCardData , 0x00 , MAX_PATH ) ;

	szCardData[0] = 0xC4 ;	// tag
	szCardData[1] = 0x82 ;	// applet size > 0xff
	szCardData[2] = szTemp[1] ;
	szCardData[3] = szTemp[0] ;
	memcpy(&szCardData[4] , &pComponent.szData[0] , pComponent.nLen ) ;
	if(CapFileLoad(scard,protocol,szCardData,0x00, 0x00,pComponent.nLen+4))
		return 1;
	else
		return 0;

}
int CSCardIssue::CapTotalSize(APPLET_DATA appdat)
{
	//토탈 데이타 크기를 구할 때 Descriptor.cap파일 크기를 제외 하고 구한다
	int total=0;
	CString findcap;
	findcap.LoadString(_Module.GetResourceInstance(),IDS_CAPFILE_DESCRIPTOR);
	vecCap tempcap = appdat.data;
	for(int i = 0; i<(int)tempcap.size(); i++)
	{
		if(findcap.Compare(tempcap[i].name)!=0)
			total+=tempcap[i].nLen;
	}
	return total;
}
#define MAXCAPSEND	0x80
int CSCardIssue::LoadMultipleLine(int index, SCARDHANDLE scard, DWORD protocol, COMPONENT_DATA pComponent, int P2)
{
	int nLen = pComponent.nLen;
	BYTE szCardData[MAXCAPSEND] ;
	CString findcap;
	findcap.LoadString(_Module.GetResourceInstance(),IDS_CAPFILE_DESCRIPTOR);
	int cap=0x00;
	int datalen=0;
	int whilecount=0;
	while(nLen)
	{
		memset(szCardData , 0x00 , MAXCAPSEND) ;
		if(nLen>MAXCAPSEND)
		{
			memcpy( &szCardData[0] , &pComponent.szData[whilecount*MAXCAPSEND] , MAXCAPSEND ) ;
			datalen=MAXCAPSEND;
			nLen = nLen - MAXCAPSEND ;
			cap=0x00;
		}
		else
		{
			if(findcap.Compare(pComponent.name)==0)
				cap=MAXCAPSEND;
			else
				cap=0x00;
			memcpy( &szCardData[0] , &pComponent.szData[whilecount*MAXCAPSEND] , nLen) ;
			datalen=nLen;
			nLen=0;
		}
		if(CapFileLoad(scard, protocol, szCardData , cap , P2+whilecount, datalen )==FALSE)
			break;			
		whilecount++;
	}
	if(!nLen)
		return whilecount+P2 ;
	else
		return 0;
}
BOOL CSCardIssue::CapFileLoad(SCARDHANDLE scard, DWORD protocol, BYTE szData[] , int P1 , int P2 , int nLen )
{
	BYTE Sdata[MAX_PATH];
	CString te;
	CString apdu;
	memset( Sdata , 0x00 , MAX_PATH ) ;

	Sdata[0] = 0x80 ;
	Sdata[1] = 0xE8 ;
	Sdata[2] = P1 ;
	Sdata[3] = P2 ;
	Sdata[4] = nLen ;
	memcpy( &Sdata[5] , &szData[0] , nLen ) ;

	_TYPE::ChangeHexCord(Sdata,nLen+5,apdu);
	if(_SCARD->CommandAll(scard,protocol,apdu,te))
	{
		return TRUE;
	}
	return FALSE ;
}
BOOL CSCardIssue::SCardIssue(int index)
{
	SCARDHANDLE scard=0;
	DWORD protocol;
	int apploop=0;
	BOOL bsucced=FALSE;
	if(_SCARD->SCardConnect(index,protocol,scard))
	{
		CString te;
		vecApplet tempApplet;
		tempApplet.clear();

		CStaticDataInitCriticalSectionLock sec;
		sec.Lock();
		tempApplet.resize(Applet.size());
		copy(Applet.begin(),Applet.end(),tempApplet.begin());
		sec.Unlock();
		if(InitExternalAuth(scard,protocol,te,0,TRUE))
		{
			for (apploop=0; apploop<(int)Applet.size(); apploop++)
			{
				bsucced=TRUE;
				if(CMainDlg::mdlg->ChackCapFind(Applet[apploop].name))
				{
					if(AppletIssue(index, scard, protocol, tempApplet[apploop])==FALSE)
					{
						bsucced=FALSE; break;
					}
				}
			}
			tempApplet.clear();
		}
	}
	_SCARD->SCardDisConnect(scard);
	if(bsucced)
	{
		CStaticDataInitCriticalSectionLock sec;
		sec.Lock();
		CString dt;
		dt.Format("*.%d번스래드==> 애플릿로드 완료--", index);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		sec.Unlock();

		PrograssString(index,"애플릿로드 성공");
		_TIMEC::SetWait(waitEvent[index], 1);
	}
	else
	{
		PrograssString(index,"애플릿로드 실패");
		_TIMEC::SetWait(waitEvent[index], 1);
	}
	return bsucced;
}
BOOL CSCardIssue::AppletIssue(int index, SCARDHANDLE scard, DWORD protocol, APPLET_DATA appdat)
{
	CString AppKind=AppletKind(appdat);
	PrograssString(index,AppKind+"로드 시작");
	PrograssSetting(index,0);
	_TIMEC::SetWait(waitEvent[index], 1);
	CString te;
	vecCap tempcap=appdat.data;
	int lencap = CapTotalSize(appdat);
	CString head;
	int nRet=0;
	head.LoadString(_Module.GetResourceInstance(),IDS_CAPFILE_HEADER);
	int prograss=100/(int)tempcap.size()+1;
	for(int loop = 0; loop<(int)tempcap.size(); loop++)
	{
		COMPONENT_DATA pCompo = tempcap[loop];
		if(head.Compare(pCompo.name)==0)
			nRet=LoadHeader(index,scard,protocol,pCompo,lencap);
		else
			nRet = LoadMultipleLine(index, scard,protocol,pCompo,nRet);
		if(!nRet)
			break;
		PrograssSetting(index,prograss*loop);
		_TIMEC::SetWait(waitEvent[index], 1);
	}
	if(nRet)
	{
		if(AppletRegister(scard,protocol,appdat))
		{
			CStaticDataInitCriticalSectionLock sec;
			sec.Lock();
			CString dt;
			dt.Format("*.%d번스래드==> %s 로드 완료--",index, AppKind);
			CMainDlg::mdlg->ListBoxDisplay(_T(dt));
			sec.Unlock();

			PrograssString(index,AppKind+"로드 성공");
			PrograssSetting(index,100);
			_TIMEC::SetWait(waitEvent[index], 1);
			return TRUE;
		}
	}
	PrograssString(index,AppKind+"로드 실패");
	_TIMEC::SetWait(waitEvent[index], 1);
	return FALSE;
}
BOOL CSCardIssue::GetCapcompo(APPLET_DATA appdat,CString capstring, COMPONENT_DATA& pComponent)
{
	BOOL b=FALSE;
	memset(&pComponent,0,sizeof(pComponent));
	vecCap tempcap = appdat.data;
	for(int i=0; i<(int)tempcap.size();i++)
	{
		if(capstring.Compare(tempcap[i].name)==0)
		{
			pComponent=tempcap[i];
			b=TRUE;
			break;
		}
     }
	return b;
}

BOOL CSCardIssue::AppletRegister(SCARDHANDLE scard, DWORD protocol,APPLET_DATA appdat)
{
	int nLen = 0 , nRLen = 0, nPos=0, nRet=0;

	CString szAppletAID, szString;
	CString  szAIDTemp,s;
	BYTE szCardData[MAX_PATH];
	memset(szCardData,0x00,MAX_PATH);
	nPos = appdat.CompoLen;
	memcpy(szCardData,appdat.Component,nPos);
	
	BYTE byAIDTemp[30];
	BYTE Applet[64];
	memset(Applet,0x00,64);
	nRLen = appdat.appLen;
	memcpy(Applet,&appdat.Component[1],nRLen);
	s ="";
	s = _TYPE::Changbytetohex(Applet,nRLen);
	//for (int i=0;i<nRLen;i++)
	//{
	//	szAIDTemp.Format("%0.2x",szCardData[i+1]);
	//	s = s + szAIDTemp;
	//}
	//
	//s.MakeUpper();

	//Applet별 파라미터 등록
	if (s == _ISSUEAPDU::Issue_Certi_Sign_Pkg_Aid) //공인인증서 서명용
	{                   
     	//01 00 0B C9 09 05 01 02 03 04 05 06 07 08 00 -공인인증서	
		//01 00 0B C9 09 2F 00 00 00 00
		//szAIDTemp = "01000BC9095F000000000000000000";  //비밀번호 오류횟수 95회
		szAIDTemp = "01000BC90905000000000000000000";  //비밀번호 오류횟수 05회  
		memset(byAIDTemp, 0x00, sizeof(byAIDTemp));
		_TYPE::ChangeHexCord(szAIDTemp,byAIDTemp);
		memcpy(&szCardData[nPos], &byAIDTemp[0],15);
		nPos = nPos + szAIDTemp.GetLength()/2;
	}
	else if (s == _ISSUEAPDU::Issue_Key_Pkg_Aid) //공인인증서 키 분배용 배포
	{
     	//01 00 0B C9 09 05 01 02 03 04 05 06 07 08 00 -공인인증서
		//szAIDTemp = "01000BC9095F000000000000000000";    //비밀번호 오류횟수 95회
		szAIDTemp = "01000BC90905000000000000000000";    //비밀번호 오류횟수 05회
		memset(byAIDTemp, 0x00, sizeof(byAIDTemp));
		_TYPE::ChangeHexCord(szAIDTemp,byAIDTemp);
		memcpy(&szCardData[nPos], &byAIDTemp[0],15);
		nPos = nPos + szAIDTemp.GetLength()/2;
	}
	else if(s == _ISSUEAPDU::Issue_Mybi_Real_Pkg_Aid)//Mybi
	{
	    //01 00 06 C9 04 03 03 14 34 00 - MYBi
		szAIDTemp = "010006C9040303143400";  //9
		memset(byAIDTemp, 0x00,  sizeof(byAIDTemp));
		_TYPE::ChangeHexCord(szAIDTemp,byAIDTemp);
		memcpy(&szCardData[nPos], &byAIDTemp[0],szAIDTemp.GetLength()/2);
		nPos = nPos + szAIDTemp.GetLength()/2;
	}
	else if(s == _ISSUEAPDU::Issue_Mybi_Test_Pkg_Aid)//MybiTest
	{
		//01 00 06 C9 04 03 03 14 34 00 - MYBi
		szAIDTemp = "010006C9040303143400";  //9
		memset(byAIDTemp, 0x00,  sizeof(byAIDTemp));
		_TYPE::ChangeHexCord(szAIDTemp,byAIDTemp);
		memcpy(&szCardData[nPos], &byAIDTemp[0],szAIDTemp.GetLength()/2);
		nPos = nPos + szAIDTemp.GetLength()/2;
	}
	else if(s == _ISSUEAPDU::Issue_Mang_Pkg_Aid) //메니지
	{
		szAIDTemp = "010002C90000";
		memset(byAIDTemp, 0x00,  sizeof(byAIDTemp));
		_TYPE::ChangeHexCord(szAIDTemp,byAIDTemp);
		memcpy(&szCardData[nPos], &byAIDTemp[0],szAIDTemp.GetLength()/2);
		nPos = nPos + szAIDTemp.GetLength()/2;
	}

	nRet = Register(scard, protocol,  szCardData , nPos ) ;
	if ( nRet < 1 )
	{
		return 0;
	}	
	//Applet별 파라미터 등록
	if ((s == _ISSUEAPDU::Issue_Certi_Sign_Pkg_Aid)   || //*공인인증서 서명용
		(s == _ISSUEAPDU::Issue_Key_Pkg_Aid))      //*공인인증서 키 분배용 배포
	{ 
		//Register 다음 1
		CString szString = "80F28000024F00";	
		CString te;
		if(_SCARD->CommandAll(scard,protocol,szString,te))
		{
			//Register 다음 2
			szString = "80F24000024F00";	
			if(_SCARD->CommandAll(scard,protocol,szString,te))
			{
				//Register 다음 3
				szString = "80F21000024F00";	
				if(_SCARD->CommandAll(scard,protocol,szString,te))
				{
					return TRUE;
				}
			}
		}
	}
	else
		return TRUE;
	return FALSE;
}
int CSCardIssue::Register(SCARDHANDLE scard, DWORD protocol,  BYTE szData[] , int nLen)
{
	BYTE Sdata[MAX_PATH];
	CString te;
	CString apdu;
	memset( Sdata , 0x00 , MAX_PATH ) ;

	Sdata[0] = 0x80 ;
	Sdata[1] = 0xE6 ;
	Sdata[2] = 0x0C ;
	Sdata[3] = 0x00 ;
	Sdata[4] = nLen ;
	memcpy( &Sdata[5] , &szData[0] , nLen ) ;
	_TYPE::ChangeHexCord(Sdata,nLen+5,apdu);
	if(_SCARD->CommandAll(scard,protocol,apdu,te))
	{
		return 1;
	}
	return 0 ;
}
int CSCardIssue::InstallForLoad(SCARDHANDLE scard, DWORD protocol,  BYTE szData[] , int nLen)
{
	BYTE Sdata[MAX_PATH];
	CString te;
	CString apdu;
	memset( Sdata , 0x00 , MAX_PATH ) ;

	Sdata[0] = 0x80 ;
	Sdata[1] = 0xE6 ;
	Sdata[2] = 0x02 ;
	Sdata[3] = 0x00 ;
	Sdata[4] = nLen ;
	memcpy( &Sdata[5] , &szData[0] , nLen ) ;
	_TYPE::ChangeHexCord(Sdata,nLen+5,apdu);
	if(_SCARD->CommandAll(scard,protocol,apdu,te))
	{
		return 1;
	}
	return 0 ;
}
int CSCardIssue::InsertMangCardData(SCARDHANDLE scard, DWORD protocol,CString szData)
{
	CString szString;
	int     nRet = 0;
	CString te;
	//Manage Applet Issuer Key
	BYTE	pbData[16]    = {0x70,0x6C,0x67,0x4B,0x4C,0x37,0x6A,0x4A,0x6F,0x74,0x69,0x75,0x51,0x79,0x6E,0x41};

	//Step 2
	//Manage Applet Issure Key 인증
	if(Man_Authentication(scard, protocol,pbData))
	{
		//Step 3-00CA001108
		szString = "00DA001108" + szData.Mid(0,16);	
		szString.MakeUpper();
		if(_SCARD->CommandAll(scard,protocol,szString,te))
		{
			CMainDlg::mdlg->ListBoxDisplay("메니지 데이터1 성공");			
			//Step 4
			szString = "00DA00220111";	
			szString.MakeUpper();
			if(_SCARD->CommandAll(scard,protocol,szString,te))
			{
				CMainDlg::mdlg->ListBoxDisplay("메니지 데이터2 성공");			
				//Step 5-00B0810011
				szString = "00D6810011" + szData.Mid(16,30) + "0000";	
				szString.MakeUpper();
				if(_SCARD->CommandAll(scard,protocol,szString,te))
				{
					CMainDlg::mdlg->ListBoxDisplay("메니지 데이터3 성공");	
					return 1;
				}
			}
		}
	}
	return 0;
}
BOOL CSCardIssue::InitChipFind(int index)
{
	SCARDHANDLE scard=0;
	DWORD protocol;
	BOOL returnvalue=FALSE;
	if(_SCARD->SCardConnect(index,protocol,scard))
	{
		CString AQ20AKey;
		CString te;
		//칩 코드에 따라서 발급 칩 코드가 틀려짐
		int uchip = CMainDlg::mdlg->GetChipCode();
		AQ20AKey.LoadString(_Module.GetResourceInstance(),uchip);
		if(_SCARD->CommandAll(scard,protocol,AQ20AKey,te))
		{
			returnvalue = TRUE;
		}
	}
	_SCARD->SCardDisConnect(scard);
	return returnvalue;
}
BOOL CSCardIssue::MangCardData(int index)
{
	BOOL returnvalue=FALSE;
	CString dt="";
	if(InitChipFind(index))
	{
		SCARDHANDLE scard=0;
		DWORD protocol;
		if(_SCARD->SCardConnect(index,protocol,scard))
		{

			CStaticDataInitCriticalSectionLock sec;
			sec.Lock();
			CString getdat;
			CMainDlg::mdlg->GetManageData(getdat);
			if(InsertMangCardData(scard,protocol,getdat))
			{
				returnvalue=TRUE;
				dt.Format("*.%d번스래드==> 메니지 데이터 입력 완료--", index);
				CMainDlg::mdlg->ListBoxDisplay(_T(dt));
			}
			sec.Unlock();

		}
		_SCARD->SCardDisConnect(scard);
	}
	else
	{
		dt="";
		dt.Format("*.%d번스래드==> 메니지 데이터 입력 칩구분 에러--", index);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		PrograssString(index,"메니지 칩 구분 에러");
		_TIMEC::SetWait(waitEvent[index], 1);
	}
	return returnvalue;
}
//메니지 ISSUE 키 인증
int CSCardIssue::Man_Authentication(SCARDHANDLE scard, DWORD protocol, BYTE szKey[])
{
	int i;
	BYTE HostRandom[20], szCardRandom[20], szSessionKey[20], szSessionCrypto[20], szExtAuthCrypto[20];
	int SW1 = 0, SW2 =0;
	BYTE szData[20] ;
	int nRet = 0 , nLen = 0;
	BYTE S[48];


	//File Select - 00A4040007D4106511935450
	CString te;
	CString apdu;
	if(_SCARD->CommandAll(scard,protocol,_SCAPDU::Mang_Roots,te))
	{
		//Request CardRandom - Get Challenge
		//00 84 00 00 10
		memset(S, 0x00, 48);
		S[0] = 0x00 ;
		S[1] = 0x84 ;
		S[2] = 0x00 ;
		S[3] = 0x00 ;
		S[4] = 0x10 ;
		nLen = 5;


		_TYPE::ChangeHexCord(S,nLen,apdu);
		if(_SCARD->CommandAll(scard,protocol,apdu,te,0,TRUE))
		{
			memset(szCardRandom, 0x00, 20);
			_TYPE::ChangeHexCord(te,szCardRandom);
			//Make HostRandom
			memset(HostRandom, 0x00, 20);
			srand(0xff) ;
			for ( i = 0 ; i < 16 ; i++ )
				HostRandom[i] = rand() % 0xff ;

			//SessionKey Create
			memset(szSessionKey, 0x00, 20);
			_SEEDX->Man_SessionKeyGeneration( szCardRandom, HostRandom, szKey, szSessionKey);

			//Session Key Cryptogram
			memset(szSessionCrypto, 0x00, 20);
			memcpy(szSessionCrypto, szCardRandom, 16);
			_SEEDX->Seed_Encrypt( 0, szSessionCrypto, 16, szSessionKey);
			//Create Session
			//90 8A 00 81 14
			memset(S, 0x00, 48);
			S[0] = 0x90 ;
			S[1] = 0x8A ;
			S[2] = 0x00 ;
			S[3] = 0x82 ;	//Issuer Key =81, User Key=82
			S[4] = 0x14 ;

			memcpy(&S[5],  &HostRandom[0], 16);
			memcpy(&S[21], szSessionCrypto, 4);
			nLen = 25;
			apdu="";
			_TYPE::ChangeHexCord(S,nLen,apdu);
			if(_SCARD->CommandAll(scard,protocol,apdu,te))
			{
				//Request CardRandom - Get Challenge
				//00 84 00 00 10
				memset(S, 0x00, 48);
				S[0] = 0x00 ;
				S[1] = 0x84 ;
				S[2] = 0x00 ;
				S[3] = 0x00 ;
				S[4] = 0x10 ;
				nLen = 5;

				apdu="";
				_TYPE::ChangeHexCord(S,nLen,apdu);
				if(_SCARD->CommandAll(scard,protocol,apdu,te,0,TRUE))
				{
					memset(szCardRandom, 0x00, 20);
					_TYPE::ChangeHexCord(te,szCardRandom);
					//Make External Cryptogram
					memset(szData, 0x00, 20);
					memcpy(&szData[0], &szKey[0], 16);
					_SEEDX->Seed_Encrypt( 0, szData, 16, szSessionKey);

					memset(szExtAuthCrypto, 0x00, 20);
					memcpy(&szExtAuthCrypto[0], &szCardRandom[0], 16);
					_SEEDX->Seed_Encrypt( 0, szExtAuthCrypto, 16, szData);

					//External Authentication
					//00 82 00 81 04
					memset(S, 0x00, 48);
					S[0] = 0x00 ;
					S[1] = 0x82 ;
					S[2] = 0x00 ;
					S[3] = 0x81 ;	//Issuer Key =81, User Key=82
					S[4] = 0x04 ;

					memcpy(&S[5],  &szExtAuthCrypto[0], 4);
					nLen = 9;

					apdu="";
					_TYPE::ChangeHexCord(S,nLen,apdu);
					if(_SCARD->CommandAll(scard,protocol,apdu,te))
					{
						return 1;
					}
				}
			}
		}
	}
	return 0;
}
CString CSCardIssue::AppletKind(APPLET_DATA appdat)
{
	int nRLen = 0;
	CString  szAIDTemp,s;

	BYTE Applet[64];
	memset(Applet,0x00,64);
	nRLen = appdat.appLen;
	memcpy(Applet,&appdat.Component[1],nRLen);
	s ="";
	s = _TYPE::Changbytetohex(Applet,nRLen);
	//Applet별 파라미터 등록
	if (s == _ISSUEAPDU::Issue_Certi_Sign_Pkg_Aid) //공인인증서 서명용
	{ 
		return "공인인증서 서명용";
	}
	else if (s == _ISSUEAPDU::Issue_Key_Pkg_Aid) //공인인증서 키 분배용 배포
	{
		return "공인인증서 키분배용";
	}
	else if(s == _ISSUEAPDU::Issue_Mybi_Real_Pkg_Aid)//Mybi
	{
		return "마이비";
	}
	else if(s == _ISSUEAPDU::Issue_Mybi_Test_Pkg_Aid)//Mybitest
	{
		return "마이비테스트";
	}
	else if(s == _ISSUEAPDU::Issue_Mang_Pkg_Aid) //메니지
	{
		return "메니지";
	}
	return "";
}
void CSCardIssue::CapFileLoading(vecString cappath)
{
	if(Applet.size()>cappath.size())
		Applet.clear();
	for(int capload = 0; capload<(int)cappath.size(); capload++)
	{
		BOOL bNoCap=TRUE;
		for(int ap=0; ap<(int)Applet.size(); ap++)
		{
			if(cappath[capload].Compare(Applet[ap].name)==0)
			{
				bNoCap=FALSE;break;
			}
		}
		if(bNoCap)
			CapFileLoadding(cappath[capload]);
	}
}
void CSCardIssue::LoadSCardInfo(int index)
{
	SCARDHANDLE scard=0;
	DWORD protocal;
	if(_SCARD->SCardConnect(index,protocal,scard))
	{
		CStaticDataInitCriticalSectionLock sec;
		sec.Lock();
		CString dt="";
		dt.Format(_T("=*.%d번스래드==============="), index);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		CString Chipnum;
		CString version;
		CString info;
		CString te;
		if(_SCARD->CommandAll(scard,protocal,_SCAPDU::Mang_Roots,te))
		{
			if(_SCARD->CommandAll(scard,protocal,_SCAPDU::Mang_Chipnums,Chipnum,16,TRUE))
			{
				CString chm=Chipnum;
				dt="";
				dt.Format(_T("제휴사코드:%s"),chm.Mid(2,4));
				CompanyPrograssString(index,dt);
				dt="";
				dt.Format(_T("칩종류:%s"),chm.Mid(0,2)==_T("01")?_T("M350"):chm.Mid(0,2)==_T("02")?_T("AQ20"):chm.Mid(0,2)==_T("03")?_T("AQ20A(0804)"):_T("AQ20A(1012)"));
				CMainDlg::mdlg->ListBoxDisplay(_T(dt));
				dt="";
				dt.Format(_T("발급년도:20%s"),chm.Mid(6,2));
				CMainDlg::mdlg->ListBoxDisplay(_T(dt));
				dt="";
				dt.Format(_T("칩시리얼:%s"),chm.Mid(8,8));
				CMainDlg::mdlg->ListBoxDisplay(_T(dt));
			}
			if(_SCARD->CommandAll(scard,protocal,_SCAPDU::Mang_Info,info,34,TRUE))
			{
				CString ifo=info;
				//_SFILE::logfile(_T("%d번스래드:발급기관:%s"),index,ifo.Mid(0,6)==_T("000001")?_T("애니쿼터스"):_T("모름"));
				//_SFILE::logfile(_T("%d번스래드:발급인증기관:%s"),index,ifo.Mid(6,4)==_T("0001")?_T("애니쿼터스"):_T("모름"));
				//_SFILE::logfile(_T("%d번스래드:날짜:%s"),index,ifo.Mid(10,8));
				CString cty=ifo.Mid(18,4);
				dt="";
				dt.Format(_T("카드타입:%s"),cty==_T("0001")?_T("티머니"):cty==_T("0002")?_T("티머니메모리"):cty==_T("0003")?_T("스마트메모리"):_T("PokoPlug"));
				CMainDlg::mdlg->ListBoxDisplay(_T(dt));
				CString serv=ifo.Mid(22,4);
				dt="";
				dt.Format(_T("카드서비스타입:%s"),cty==_T("0001")?_T("POKO"):cty==_T("0002")?_T("HSIT"):cty==_T("0003")?_T("NeT"):_T("AnyQ"));
				CMainDlg::mdlg->ListBoxDisplay(_T(dt));
			}
		}
		dt="";
		dt.Format(_T("*.%d번스래드==> 메니지 데이터 확인 완료--"), index);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		sec.Unlock();
		_SCARD->SCardDisConnect(scard);
	}
}

BOOL CSCardIssue::AppletDel(int index)
{
	SCARDHANDLE scard=0;
	DWORD protocol;
	int apploop=0;
	BOOL brevalue = FALSE;
	if(_SCARD->SCardConnect(index,protocol,scard))
	{
		BOOL bmykind = FindApplet(scard,protocol,ISSUE_LINK_GET_MYBI);
		CString te;
		if(InitExternalAuth(scard,protocol,te,0,TRUE))
		{
			for(int delloop=0; delloop<(int)Delappkind[index].size();delloop++)
			{
				vecString AppID = AppletDelKind(Delappkind[index][delloop],scard,protocol);
				if(DeleteApplet(index, scard,protocol,AppID))
					brevalue = TRUE;
			}
		}
	}
	_SCARD->SCardDisConnect(scard);
	if(brevalue==TRUE)
	{
		PrograssString(index,"애플릿 삭제 성공");
		_TIMEC::SetWait(waitEvent[index], 1);
	}
	else
	{
		PrograssString(index,"애플릿 삭제 실패");
		_TIMEC::SetWait(waitEvent[index], 1);
	}
	return brevalue;
}
BOOL CSCardIssue::DeleteApplet(int index, SCARDHANDLE scard, DWORD protocol, vecString vecDelApp)
{
	int delsize = (int)vecDelApp.size();
	BOOL loopValue = FALSE;
	CString AppStr="";
	if(delsize==2)
	{
		int step,progress=0;
		PrograssSetting(index,progress);
		AppStr = AppletKind(vecDelApp[1]);
		PrograssString(index,AppStr + "애플릿 삭제 시작");
		_TIMEC::SetWait(waitEvent[index], 1);
		step=100/delsize+1;
		CString Issuemybi = _ISSUEAPDU::Issue_Mybi_Real_Pkg_Aid;
		PrograssSetting(index,step*progress++);
		for(int app=0; app<delsize; app++)
		{
			CString Deldt="80E400";
			if(vecDelApp[app].Left(12).Compare(Issuemybi.Left(12)) == 0)//Mybi
			{
				Deldt+="80";
			}
			else
			{
				Deldt+="00";
			}
			CString szlen="";
			szlen.Format("%02X",(vecDelApp[app].GetLength()/2)+2);
			Deldt+=szlen;
			Deldt+="4F";
			szlen="";
			szlen.Format("%02X",(vecDelApp[app].GetLength()/2));
			Deldt+=szlen;
			Deldt+=vecDelApp[app];
			CString te;
			if(_SCARD->CommandAll(scard,protocol,Deldt,te))
			{
				PrograssSetting(index,step*progress++);
				_TIMEC::SetWait(waitEvent[index], 1);
				loopValue = TRUE;
			}
		}
	}
	if(loopValue==TRUE)
	{
		CStaticDataInitCriticalSectionLock sec;
		sec.Lock();
		CString dt;
		dt.Format("*.%d번스래드==> %s애플릿 삭제  완료--", index, AppStr);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		sec.Unlock();
		PrograssSetting(index,100);
	}
	return loopValue ;
}

vecString CSCardIssue::AppletDelKind(APPLETKIND appkind, SCARDHANDLE scard, DWORD protocol)
{
	vecString AppDelData;
	AppDelData.clear();
	switch(appkind)
	{
	case APPKIND_CERTIK:
		AppDelData.push_back(_ISSUEAPDU::Issue_Key_App_Aid);AppDelData.push_back(_ISSUEAPDU::Issue_Key_Pkg_Aid);
		break;
	case APPKIND_CERTIS:
		AppDelData.push_back(_ISSUEAPDU::Issue_Certi_Sign_App_Aid); AppDelData.push_back(_ISSUEAPDU::Issue_Certi_Sign_Pkg_Aid);
		break;
	case APPKIND_MANI:
		AppDelData.push_back(_ISSUEAPDU::Issue_Mang_App_Aid);AppDelData.push_back(_ISSUEAPDU::Issue_Mang_Pkg_Aid);
		break;
	case APPKIND_MYBI:
		{
			CString te;
			vecString appl;
			appl.clear();
			if(_SCARD->CommandAll(scard,protocol,_ISSUEAPDU::Issue_Findapplet_Commend,te,0,TRUE))
			{
				appl=AppletParsing(te);
			}
			if(AppletFind(_ISSUEAPDU::Issue_Mybi_Real_App_Aid,appl))
			{
				AppDelData.push_back(_ISSUEAPDU::Issue_Mybi_Real_App_Aid);AppDelData.push_back(_ISSUEAPDU::Issue_Mybi_Real_Pkg_Aid);
			}
			else
			{
				AppDelData.push_back(_ISSUEAPDU::Issue_Mybi_Test_App_Aid);AppDelData.push_back(_ISSUEAPDU::Issue_Mybi_Test_Pkg_Aid);
			}
		}break;
	}
	return AppDelData;
}
CString CSCardIssue::AppletKind(CString app)
{
	if (app == _ISSUEAPDU::Issue_Certi_Sign_Pkg_Aid) //공인인증서 서명용
	{ 
		return "공인인증서 서명용";
	}
	else if (app == _ISSUEAPDU::Issue_Key_Pkg_Aid) //공인인증서 키 분배용 배포
	{
		return "공인인증서 키분배용";
	}
	else if(app == _ISSUEAPDU::Issue_Mybi_Real_Pkg_Aid)//Mybi
	{
		return "마이비";
	}
	else if(app == _ISSUEAPDU::Issue_Mybi_Test_Pkg_Aid)//Mybitest
	{
		return "마이비테스트";
	}
	else if(app == _ISSUEAPDU::Issue_Mang_Pkg_Aid) //메니지
	{
		return "메니지";
	}
	return "";
}
//마이비 카드
void CSCardIssue::MybiAppletInfo(int index)
{
	SCARDHANDLE scard=0;
	DWORD protocal;
	if(_SCARD->SCardConnect(index,protocal,scard))
	{
		CStaticDataInitCriticalSectionLock sec;
		sec.Lock();
		if(MybSelectTransmit(index, scard,protocal))
		{
			MybiCardInfo(index, scard,protocal);
			MybiTransactionInfo(scard,protocal);
			MybiRIDInfo(scard,protocal);
			//IsMybiLock(scard,protocal);
			//ReleaseMybiLock(scard,protocal);
			GetRecoverydata(scard,protocal);
		}
		CString dt;
		dt.Format("*.%d번스래드==> 마이비카드 정보 조회 완료--", index);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		sec.Unlock();
		_SCARD->SCardDisConnect(scard);
	}
}
BOOL CSCardIssue::MybSelectTransmit(int index, SCARDHANDLE scard, DWORD protocol)
{
	CString te;
	BOOL b=FALSE;
	if(_SCARD->CommandAll(scard,protocol,_ISSUEAPDU::IssueLink(ISSUE_LINK_GET_MANAGER),te))
	{
		if(_SCARD->CommandAll(scard,protocol,_ISSUEAPDU::MybiAppletSelect(ISSUE_LINK_GET_MYBI),te))
		{
			b = 1; SetDivideListColor(index,4,TRUE,"R카드");
		}
		else if(_SCARD->CommandAll(scard,protocol,_ISSUEAPDU::MybiAppletSelect(ISSUE_LINK_GET_TESTMYBI),te))
		{

			b = 2; SetDivideListColor(index,4,TRUE,"T카드");
		}
		else
		{
			SetDivideListColor(index,4,FALSE);
		}
		CString dt;
		dt.Format("*.%d번스래드==>마이비 %s--", index,b==0?"카드없음":b==1?"리얼카드":"테스트카드");
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
	}
	return b;
}
void CSCardIssue::MybiCardInfo(int index, SCARDHANDLE scard, DWORD protocol)
{
	CString Mydtapdu="905E000025";
	CString te;
	if(_SCARD->CommandAll(scard,protocol,Mydtapdu,te,0,TRUE))
	{
		CString dt="";
		ULONGLONG value= _TYPE::StringChangeULong(te.Mid(0,6));
		dt.Format("발급사번호:%s=>%d",te.Mid(0,6),value);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";
		value= _TYPE::StringChangeULong(te.Mid(6,10));
		dt.Format("카드번호%s=>%lu",te.Mid(6,10),value);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";
		value= _TYPE::StringChangeULong(te.Mid(44,8));
		dt.Format("충전한도:%s=>%lu원",te.Mid(44,8),value);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";
		value= _TYPE::StringChangeULong(te.Mid(52,8));
		dt.Format("잔액:%s=>%lu원",te.Mid(52,8),value);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";
		CString money;
		money.Format("잔액:%lu원",value);
		CardMoneyInfo(index,money);
	}
}
void CSCardIssue::MybiTransactionInfo(SCARDHANDLE scard, DWORD protocol)
{
	CString Mydtapdu="00B201340F";
	CString te;
	if(_SCARD->CommandAll(scard,protocol,Mydtapdu,te,0,TRUE))
	{
		CString dt="";
		ULONGLONG value= _TYPE::StringChangeULong(te.Mid(6,4));
		dt.Format("이전거래카운트:%s=>%d번",te.Mid(6,4),value);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";
		value= _TYPE::StringChangeULong(te.Mid(10,8));
		dt.Format("이전거래후잔액:%s=>%lu원",te.Mid(10,8),value);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";
		value= _TYPE::StringChangeULong(te.Mid(18,8));
		dt.Format("이전거래금액%s=>%lu원",te.Mid(18,8),value);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";
	}
}
void CSCardIssue::MybiRIDInfo(SCARDHANDLE scard, DWORD protocol)
{
	CString Mydtapdu="00CA012405";
	CString te;
	if(_SCARD->CommandAll(scard,protocol,Mydtapdu,te,0,TRUE))
	{
		CString dt="";
		ULONGLONG value= _TYPE::StringChangeULong(te.Mid(0,6));
		dt.Format("발급지역코드:%s=>%d",te.Mid(0,6),value);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";
		value= _TYPE::StringChangeULong(te.Mid(6,12));
		dt.Format("발급사코드:%s=>%lu",te.Mid(6,12),value);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";
		value= _TYPE::StringChangeULong(te.Mid(18,2));
		dt.Format("옵션%s=>%d",te.Mid(18,2),value);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";
	}
}
void CSCardIssue::IsMybiLock(SCARDHANDLE scard, DWORD protocol)
{
	CString Mydtapdu="9058000000";
	CString te;
	if(_SCARD->CommandAll(scard,protocol,Mydtapdu,te))
	{
		CString dt="";
		dt.Format("MybiCard Lock");
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";
	}
}
void CSCardIssue::ReleaseMybiLock(SCARDHANDLE scard, DWORD protocol)
{
	CString Mydtapdu="905A000000";
	CString te;
	if(_SCARD->CommandAll(scard,protocol,Mydtapdu,te))
	{
		CString dt="";
		dt.Format("MybiCard UnLock");
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";
	}
}
void CSCardIssue::GetRecoverydata(SCARDHANDLE scard, DWORD protocol)
{
	CString Mydtapdu="905002002E";
	CString te;
	if(_SCARD->CommandAll(scard,protocol,Mydtapdu,te,0,TRUE))
	{
		CString dt="";
		ULONGLONG value= _TYPE::StringChangeULong(te.Mid(24,6));
		dt.Format("발급사코드:%s=>%d",te.Mid(24,6),value);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";

		value= _TYPE::StringChangeULong(te.Mid(30,10));
		dt.Format("카드번호:%s=>%lu",te.Mid(30,10),value);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";

		value= _TYPE::StringChangeULong(te.Mid(4,4));
		dt.Format("거래카운트:%s=>%d",te.Mid(4,4),value);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";

		value= _TYPE::StringChangeULong(te.Mid(40,8));
		dt.Format("거래전잔액:%s=>%lu원",te.Mid(40,8),value);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";

		value= _TYPE::StringChangeULong(te.Mid(0,2));
		dt.Format("알고리즘버전:%s=>%d",te.Mid(0,2),value);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";

		value= _TYPE::StringChangeULong(te.Mid(2,2));
		dt.Format("키버전:%s=>%d",te.Mid(2,2),value);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";

		dt.Format("카드생성난수:%s",te.Mid(8,16));
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";

		value= _TYPE::StringChangeULong(te.Mid(84,8));
		dt.Format("S1:%s=>%lu",te.Mid(84,8),value);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";

		value= _TYPE::StringChangeULong(te.Mid(48,4));
		dt.Format("전자화폐거래일련번호:%s=>%d",te.Mid(48,4),value);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";

		value= _TYPE::StringChangeULong(te.Mid(52,8));
		dt.Format("거래전총구매금액:%s=>%lu원",te.Mid(52,8),value);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";

		value= _TYPE::StringChangeULong(te.Mid(60,8));
		dt.Format("거래전PSAM ID:%s=>%lu",te.Mid(60,8),value);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";

		value= _TYPE::StringChangeULong(te.Mid(68,8));
		dt.Format("PSAM거래일련번호:%s=>%lu",te.Mid(68,8),value);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";

		value= _TYPE::StringChangeULong(te.Mid(76,8));
		dt.Format("거래금액:%s=>%lu원",te.Mid(76,8),value);
		CMainDlg::mdlg->ListBoxDisplay(_T(dt));
		dt="";
	}
}