#include "StdAfx.h"
#include "maindlg.h"
#include ".\maindlg.h"

LRESULT CMainDlg::OnBnClickedCapfileload(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	
	if (chakcapclear.GetCheck()==1)
	{
		vecCapFile.clear();
		BOOL returnvalue=FALSE;
		for(int check=IDC_FILE_PATH_1,i=0; i<MAX_CAPFILE; check++,i++)
		{
			CButton capcheck = GetCapCheckClass(check);
			capcheck.SetWindowText(""); capcheck.SetCheck(FALSE);
			capcheck.Detach();
		}
	}
	if(vecCapFile.size()<MAX_CAPFILE)
	{
		OPENFILENAME ofn;       // common dialog box structure
		TCHAR szFile[MAX_PATH]={0,};       // buffer for file name
		//HWND hwnd;              // owner window
		//HANDLE hf;              // file handle

		// Initialize OPENFILENAME
		ZeroMemory(&ofn, sizeof(ofn));
		ofn.lStructSize = sizeof(ofn);
		ofn.hwndOwner = m_hWnd;
		ofn.lpstrFile = szFile;
		//
		// Set lpstrFile[0] to '\0' so that GetOpenFileName does not 
		// use the contents of szFile to initialize itself.
		//
		ofn.lpstrFile[0] = '\0';
		ofn.nMaxFile = sizeof(szFile);
		ofn.lpstrFilter = _T("CAP file (*.cap)\0 *.cap\0 all file(*.*)\0 *.*\0");
		ofn.nFilterIndex = 1;
		ofn.lpstrFileTitle = NULL;
		ofn.nMaxFileTitle = 0;
		ofn.lpstrInitialDir = NULL;
		ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;

		// Display the Open dialog box. 

		if (GetOpenFileName(&ofn)==TRUE) 
		{
			CString capfind;
			capfind=szFile;
			if(capfind.Right(4).Compare(".cap")==0)
			{
				SetCapFilSave(szFile);
				initIssue.CapFileLoading(vecCapFile);
				SetCheckCapFile(vecCapFile);
			}
			else
				MessageBox("cap파일이 아닙니다");
		}
		//	hf = CreateFile(ofn.lpstrFile, GENERIC_READ,0, (LPSECURITY_ATTRIBUTES) NULL,
		//	OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL,(HANDLE) NULL);
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|리스트박스 디스플레이
//|
//---------------------------------------------------------------
void  CMainDlg::ListBoxDisplay(CString szData)
{
	listbox.AddString(szData);
	listbox.SendMessage(WM_VSCROLL, SB_BOTTOM, NULL);
}
//--------------------------------------------------------------
//|
//|캡파일을 중복해서 로딩되지 않도록 한다
//|
//---------------------------------------------------------------
void  CMainDlg::SetCapFilSave(CString szData)
{
	CString newcompare = szData;
	newcompare.MakeUpper();
	for(int capfile=0; capfile<(int)vecCapFile.size(); capfile++)
	{
		CString compare = vecCapFile[capfile];
		compare.MakeUpper();
		if(newcompare.Compare(compare)==0)
		{
			MessageBox("이미 선택된 파일입니다");
			break;
		}
	}
	if(capfile==vecCapFile.size())
		vecCapFile.push_back(szData);
}
void  CMainDlg::SetCheckCapFile(vecString szData)
{
	for(int check=IDC_FILE_PATH_1,i=0; i<MAX_CAPFILE; check++,i++)
	{
		CButton capcheck = GetCapCheckClass(check);
		capcheck.SetWindowText(szData[i]);
		capcheck.Detach();
	}
	TCHAR ph[MAX_PATH];
	TCHAR szFileName[MAX_PATH];
	memset(ph,0,sizeof(TCHAR)*MAX_PATH);
	memset(szFileName,0,sizeof(TCHAR)*MAX_PATH);
	GetCurrentDirectory(sizeof(TCHAR)*MAX_PATH, ph);
	_stprintf(szFileName,_T("%s\\%s"),ph,"CapFile.txt");
	_SFILE::CreateWriteFile(szFileName,szData);
}
void CMainDlg::MakeControl()
{
	listbox.Attach(GetDlgItem(IDC_LIST_INQUIRY));
	//칩
	Cobchip.Attach(GetDlgItem(IDC_COMBO_CHIP));
	//제휴사
	Cobcomp.Attach(GetDlgItem(IDC_COMBO_COMP));
	//발급일자
	Eddate.Attach(GetDlgItem(IDC_ISSUE_DATE));
	//시리얼
	Edcsn.Attach(GetDlgItem(IDC_CSN));
	Edcsn.SendMessage(EM_LIMITTEXT,8,0);  //길이 8로 제한
	//발급기관
	Cobpp.Attach(GetDlgItem(IDC_COMBO_PP));
	//지점
	Cobbra.Attach(GetDlgItem(IDC_COMBO_BRA));
	//카드타입
	Cobcardtype.Attach(GetDlgItem(IDC_COMBO_CARDTYPE));
	//서비스타입
	Cobservicetype.Attach(GetDlgItem(IDC_COMBO_SERVICTYPE));
	//발급인증자
	Cobissueauth.Attach(GetDlgItem(IDC_COMBO_ISSUEAUTH));
	//키 구분
	Cobkeydivide.Attach(GetDlgItem(IDC_COMBO_KEYDIVIDE));
	//FUSE 설정
	Cobfuseset.Attach(GetDlgItem(IDC_COMBO_FUSESET));
	//캡파일 초기화
	chakcapclear.Attach(GetDlgItem(IDC_CHECK_CAPFILECLEAR));
	//인스톨 설정
	//초기화 체크박스
	chakscardinit.Attach(GetDlgItem(IDC_CHECK_SCARDINIT));
	chakscardinit.SetCheck(TRUE);
	//애플릿 로드 체크박스
	chakappletload.Attach(GetDlgItem(IDC_CHECK_APPLETLOAD));
	chakappletload.SetCheck(TRUE);
	//메니지 입력 체크박스
	chakmanage.Attach(GetDlgItem(IDC_CHECK_MANAGEINSERT));
	//조회 체크박스
	chakappletdivide.Attach(GetDlgItem(IDC_CHECK_APPLETDIVIDE));
	chakappletdivide.SetCheck(TRUE);
	//삭제 다중선택 체크박스
	chakdelmultiselect.Attach(GetDlgItem(IDC_CHECK_APPMULTISELECT));
	//chakdelmultiselect.SetCheck(TRUE);

	//Capfile 디폴트 구현
	TCHAR ph[MAX_PATH];
	TCHAR szFileName[MAX_PATH];
	memset(ph,0,sizeof(TCHAR)*MAX_PATH);
	memset(szFileName,0,sizeof(TCHAR)*MAX_PATH);
	GetCurrentDirectory(sizeof(TCHAR)*MAX_PATH, ph);
	_stprintf(szFileName,_T("%s\\%s"),ph,"CapFile.txt");
	_SFILE::CreateReadFile(szFileName,vecCapFile);
	if(vecCapFile.size())
	{
		for(int cp=IDC_FILE_PATH_1,i=0; i<(int)vecCapFile.size();cp++, i++)
		{
			CButton cap = GetCapCheckClass(cp);
			cap.SetWindowText(vecCapFile[i]);
			cap.SetCheck(TRUE);
			cap.Detach();
		}
	}
	else
	{
		CString str;
		vector<int> data;
		str.LoadString(_Module.GetResourceInstance(),IDS_CAPFILE_DEFAULT);
		_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
		vecCapFile.clear();
		for(int cp=IDC_FILE_PATH_1, cpf=data[0]; cpf< data[1]+1; cp++,cpf++)
		{
			memset(szFileName,0,sizeof(TCHAR)*MAX_PATH);
			str.LoadString(_Module.GetResourceInstance(),cpf);
			_stprintf(szFileName,_T("%s\\%s"),ph,str);
			CButton cap = GetCapCheckClass(cp);
			cap.SetWindowText(szFileName);
			cap.SetCheck(TRUE);
			vecCapFile.push_back(szFileName);
			cap.Detach();
		}
		memset(szFileName,0,sizeof(TCHAR)*MAX_PATH);
		_stprintf(szFileName,_T("%s\\%s"),ph,"CapFile.txt");
		_SFILE::CreateWriteFile(szFileName,vecCapFile);
	}
}
void CMainDlg::CancelControl()
{
	listbox.Detach();
	//칩
	Cobchip.Detach();
	//제휴사
	Cobcomp.Detach();
	//발급일자
	Eddate.Detach();
	//시리얼
	Edcsn.Detach();
	//발급기관
	Cobpp.Detach();
	//지점
	Cobbra.Detach();
	//카드타입
	Cobcardtype.Detach();
	//서비스타입
	Cobservicetype.Detach();
	//발급인증자
	Cobissueauth.Detach();
	//키 구분
	Cobkeydivide.Detach();
	//FUSE 설정
	Cobfuseset.Detach();
	//캡파일 초기화
	chakcapclear.Detach();
	//인스톨 설정
	//초기화 체크박스
	chakscardinit.Detach();
	//애플릿 로드 체크박스
	chakappletload.Detach();
	//메니지 입력 체크박스
	chakmanage.Detach();
	//조회 체크박스
	chakappletdivide.Detach();
	//삭제 다중선택 체크박스
	chakdelmultiselect.Detach();
}
void CMainDlg::ManageDataInsert()
{
	//======================================================	
	//ini정보 파일
	CBIniFile maginfo(ISSUEINFO);
	TCHAR Sn[MAX_INIDATA];
	TCHAR ChipKey[MAX_INIDATA];
	TCHAR CompInfo[MAX_INIDATA];
	TCHAR CardType[MAX_INIDATA];
	TCHAR KeyDivide[MAX_INIDATA];
	maginfo.GetProfileString("Manage","SN",NULL,Sn,MAX_INIDATA);
	maginfo.GetProfileString("Manage","CHIPKEY",NULL,ChipKey,MAX_INIDATA);
	maginfo.GetProfileString("Manage","COMPINFO",NULL,CompInfo,MAX_INIDATA);
	maginfo.GetProfileString("Manage","CARDTYPE",NULL,CardType,MAX_INIDATA);
	maginfo.GetProfileString("AnyInfo","KEYDIVIDE",NULL,KeyDivide,MAX_INIDATA);
	//======================================================	
	//칩 설정
	CString str;
	vector<int> data;
	str.LoadString(_Module.GetResourceInstance(),IDS_COMBO_CHIP);
	_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
	int maxload=data[2]+1;
	for(int load = data[1]; load< maxload; load++)
	{
		CString lostr;
		vector<CString> lodata;
		lostr.LoadString(_Module.GetResourceInstance(),load);
		_STRING::Tokenize((LPSTR)(LPCTSTR)lostr, lodata);
		Cobchip.AddString(lodata[0]);
		chipdata.push_back(lodata[1]);
	}
	if(_tcslen(ChipKey))
	{
		int chipindex = Cobchip.FindString(-1,ChipKey);
		Cobchip.SendMessage(CB_SETCURSEL, chipindex, 0); 
	}
	else
		Cobchip.SendMessage(CB_SETCURSEL, data[0], 0); 
	//======================================================	
	//제휴사 설정
	str="";
	data.clear();
	str.LoadString(_Module.GetResourceInstance(),IDS_COMBO_COMP);
	_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
	maxload=data[2]+1;
	for(int load = data[1]; load< maxload; load++)
	{
		CString lostr;
		vector<CString> lodata;
		lostr.LoadString(_Module.GetResourceInstance(),load);
		_STRING::Tokenize((LPSTR)(LPCTSTR)lostr, lodata);
		Cobcomp.AddString(lodata[0]);
		compdata.push_back(lodata[1]);
	}
	if(_tcslen(CompInfo))
	{
		int comindex = Cobcomp.FindString(-1,CompInfo);
		Cobcomp.SendMessage(CB_SETCURSEL, comindex, 0); 
	}
	else
		Cobcomp.SendMessage(CB_SETCURSEL, data[0], 0); 
	//======================================================	
	//발급 일자 지정
	CString sFilecontent;
	CTime curTime= CTime::GetCurrentTime();
	sFilecontent.Format("%04d%02d%02d%02d%02d",curTime.GetYear(),curTime.GetMonth(),curTime.GetDay(),curTime.GetHour(),curTime.GetMinute());
	Eddate.SetWindowText(sFilecontent);
	//======================================================	
	//시리얼 설정
	if(_tcslen(Sn))
	{
		Edcsn.SetWindowText(Sn);
		chakmanage.SetCheck(TRUE);
	}
	else
		Edcsn.SetWindowText("00000000");
	//======================================================	
	//발급기관 설정
	str="";
	data.clear();
	str.LoadString(_Module.GetResourceInstance(),IDS_COMBO_PP);
	_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
	maxload=data[2]+1;
	for(int load = data[1]; load< maxload; load++)
	{
		CString lostr;
		vector<CString> lodata;
		lostr.LoadString(_Module.GetResourceInstance(),load);
		_STRING::Tokenize((LPSTR)(LPCTSTR)lostr, lodata);
		Cobpp.AddString(lodata[0]);
		ppdata.push_back(lodata[1]);
	}
	Cobpp.SendMessage(CB_SETCURSEL, data[0], 0); 
	//======================================================	
	//지점 설정
	str="";
	data.clear();
	str.LoadString(_Module.GetResourceInstance(),IDS_COMBO_BRA);
	_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
	maxload=data[2]+1;
	for(int load = data[1]; load< maxload; load++)
	{
		CString lostr;
		vector<CString> lodata;
		lostr.LoadString(_Module.GetResourceInstance(),load);
		_STRING::Tokenize((LPSTR)(LPCTSTR)lostr, lodata);
		Cobbra.AddString(lodata[0]);
		bradata.push_back(lodata[1]);
	}
	Cobbra.SendMessage(CB_SETCURSEL, data[0], 0); 
	//======================================================	
	//카드타입 설정
	str="";
	data.clear();
	str.LoadString(_Module.GetResourceInstance(),IDS_COMBO_CARDTYPE);
	_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
	maxload=data[2]+1;
	for(int load = data[1]; load< maxload; load++)
	{
		CString lostr;
		vector<CString> lodata;
		lostr.LoadString(_Module.GetResourceInstance(),load);
		_STRING::Tokenize((LPSTR)(LPCTSTR)lostr, lodata);
		Cobcardtype.AddString(lodata[0]);
		cardtypedata.push_back(lodata[1]);
	}
	if(_tcslen(CardType))
	{
		int cardindex = Cobcardtype.FindString(-1,CardType);
		Cobcardtype.SendMessage(CB_SETCURSEL, cardindex, 0); 
	}
	else
		Cobcardtype.SendMessage(CB_SETCURSEL, data[0], 0); 
	//======================================================	
	//서비스타입 설정
	str="";
	data.clear();
	str.LoadString(_Module.GetResourceInstance(),IDS_COMBO_SERVICTYPE);
	_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
	maxload=data[2]+1;
	for(int load = data[1]; load< maxload; load++)
	{
		CString lostr;
		vector<CString> lodata;
		lostr.LoadString(_Module.GetResourceInstance(),load);
		_STRING::Tokenize((LPSTR)(LPCTSTR)lostr, lodata);
		Cobservicetype.AddString(lodata[0]);
		servictypedata.push_back(lodata[1]);
	}
	Cobservicetype.SendMessage(CB_SETCURSEL, data[0], 0); 
	//======================================================	
	//발급인증자 설정
	str="";
	data.clear();
	str.LoadString(_Module.GetResourceInstance(),IDS_COMBO_ISSUEAUTH);
	_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
	maxload=data[2]+1;
	for(int load = data[1]; load< maxload; load++)
	{
		CString lostr;
		vector<CString> lodata;
		lostr.LoadString(_Module.GetResourceInstance(),load);
		_STRING::Tokenize((LPSTR)(LPCTSTR)lostr, lodata);
		Cobissueauth.AddString(lodata[0]);
		issueauthdata.push_back(lodata[1]);
	}
	Cobissueauth.SendMessage(CB_SETCURSEL, data[0], 0); 
	//======================================================
	//키 구분 설정
	str="";
	data.clear();
	str.LoadString(_Module.GetResourceInstance(),IDS_COMBO_KEYDIVIDE);
	_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
	maxload=data[2]+1;
	for(int load = data[1]; load< maxload; load++)
	{
		CString lostr;
		vector<CString> lodata;
		lostr.LoadString(_Module.GetResourceInstance(),load);
		_STRING::Tokenize((LPSTR)(LPCTSTR)lostr, lodata);
		Cobkeydivide.AddString(lodata[0]);
	}
	if(_tcslen(KeyDivide))
	{
		int keyindex = Cobkeydivide.FindString(-1,KeyDivide);
		Cobkeydivide.SendMessage(CB_SETCURSEL, keyindex, 0); 
	}
	else
		Cobkeydivide.SendMessage(CB_SETCURSEL, data[0], 0); 
	//======================================================
	//======================================================
	//FUSE 설정
	str="";
	data.clear();
	str.LoadString(_Module.GetResourceInstance(),IDS_COMBO_FUSESET);
	_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
	maxload=data[2]+1;
	for(int load = data[1]; load< maxload; load++)
	{
		CString lostr;
		vector<CString> lodata;
		lostr.LoadString(_Module.GetResourceInstance(),load);
		_STRING::Tokenize((LPSTR)(LPCTSTR)lostr, lodata);
		Cobfuseset.AddString(lodata[0]);
	}
	Cobfuseset.SendMessage(CB_SETCURSEL, data[0], 0); 
	//======================================================
}
void CMainDlg::GetManageData(CString& data)
{
	CString temp="";
	CString setstr="";
	data="";
	//칩 데이터
	data=chipdata[Cobchip.GetCurSel()];
	//제휴사코드
	data+=compdata[Cobcomp.GetCurSel()];
	//발급 년 지정
	GetDlgItemText(IDC_ISSUE_DATE,temp);
	data+=temp.Mid(2,2);
	//일련번호
	GetDlgItemText( IDC_CSN, temp );
	if (8 != temp.GetLength())
	{
		MessageBox("발급일련번호 길이 에러");
	}
	data+=temp;
	INT64 cha;
	cha=_tstoi64(temp)+1;
	setstr.Format("%08d",cha);
	Edcsn.SetWindowText(setstr);
	//발급기관 코드
	data+=ppdata[Cobpp.GetCurSel()];
	//발급지점 코드
	data+=bradata[Cobbra.GetCurSel()];
	//발급일자
	GetDlgItemText( IDC_ISSUE_DATE, temp );
	data+=temp.Mid(0,8);
	//카드 종류
	data+=cardtypedata[Cobcardtype.GetCurSel()];
	//서비스 종류 코드
	data+=servictypedata[Cobservicetype.GetCurSel()];
	//발급 인증자
	data+=issueauthdata[Cobissueauth.GetCurSel()];
}
//칩 코드 설정 상태에 따른 초기화 키값을 설정한다
int CMainDlg::GetChipCode()
{
	int chip = Cobchip.GetCurSel();
	return IDS_ISSUE_AQ20A0804+Cobchip.GetCurSel();
}
CString CMainDlg::GetKeyTypeString()
{
	CString keytype;
	Cobkeydivide.GetWindowText(keytype);
	return keytype;
}
BOOL CMainDlg::ChackCapFind(CString path)
{
	BOOL returnvalue=FALSE;
	for(int check=IDC_FILE_PATH_1,i=0; i<MAX_CAPFILE; check++,i++)
	{
		CString getcap="";
		CButton capcheck = GetCapCheckClass(check);
		capcheck.GetWindowText(getcap);
		if(path.Compare(getcap)==0)
		{
			if(capcheck.GetCheck()==1)
				returnvalue=TRUE;
			break;
		}
	}
	return returnvalue;
}
CButton CMainDlg::GetCapCheckClass(UINT res)
{
	CButton cap;
	cap.Attach(GetDlgItem(res));
	return cap;
}
LRESULT CMainDlg::OnBnClickedScardinit(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	initIssue.StartEvent(TRUE, FALSE, FALSE, FALSE);
	return 0;
}

LRESULT CMainDlg::OnBnClickedAppletinstall(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	initIssue.StartEvent(FALSE, TRUE, FALSE, FALSE);
	return 0;
}

LRESULT CMainDlg::OnBnClickedManageSetting(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString sn="";
	Edcsn.GetWindowText(sn);
	if(sn.Compare("00000000")==0)
	{
		MessageBox("Chip SN을 설정하세요");
	}
	else
		initIssue.StartEvent(FALSE, FALSE, TRUE, FALSE);
	return 0;
}
LRESULT CMainDlg::OnBnClickedButton1(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	listbox.ResetContent();
	initIssue.StartEvent((chakscardinit.GetCheck()==1), (chakappletload.GetCheck()==1), (chakmanage.GetCheck()==1), (chakappletdivide.GetCheck()==1));
	return 0;
}
LRESULT CMainDlg::OnBnClickedInquiry(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	listbox.ResetContent();
	initIssue.StartEvent(FALSE, FALSE, FALSE, TRUE);
	return 0;
}
LRESULT CMainDlg::OnBnClickedCheckManageinsert(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(chakmanage.GetCheck()==1)
	{
		CString sn="";
		Edcsn.GetWindowText(sn);
		if(sn.Compare("00000000")==0)
		{
			MessageBox("Chip SN을 설정하세요");
			chakmanage.SetCheck(FALSE);
		}
	}
	return 0;
}

LRESULT CMainDlg::OnBnClickedAppdelete(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	listbox.ResetContent();
	vecDelApp Delapp;
	_AppletDelete Thread0;
	Thread0.Threadindex=THREAD_0;
	_AppletDelete Thread1;
	Thread1.Threadindex=THREAD_1;
	_AppletDelete Thread2;
	Thread2.Threadindex=THREAD_2;
	_AppletDelete Thread3;
	Thread3.Threadindex=THREAD_3;
	_AppletDelete Thread4;
	Thread4.Threadindex=THREAD_4;
	for(int del = 0; del < (int)DelCol.size(); del++)
	{
		switch(DelCol[del].item)
		{
		case THREAD_0:Thread0.Appkind.push_back((APPLETKIND)DelCol[del].subitem);
			break;
		case THREAD_1:Thread1.Appkind.push_back((APPLETKIND)DelCol[del].subitem);
			break;
		case THREAD_2:Thread2.Appkind.push_back((APPLETKIND)DelCol[del].subitem);
			break;
		case THREAD_3:Thread3.Appkind.push_back((APPLETKIND)DelCol[del].subitem);
			break;
		case THREAD_4:Thread4.Appkind.push_back((APPLETKIND)DelCol[del].subitem);
			break;
		}
	}
	if(Thread0.Appkind.size())
		Delapp.push_back(Thread0);
	if(Thread1.Appkind.size())
		Delapp.push_back(Thread1);
	if(Thread2.Appkind.size())
		Delapp.push_back(Thread2);
	if(Thread3.Appkind.size())
		Delapp.push_back(Thread3);
	if(Thread4.Appkind.size())
		Delapp.push_back(Thread4);
	if(Delapp.size())
		initIssue.AppletDel(Delapp);
	return 0;
}
#define DELGRAUND_COLOR RGB(255,0,0)
#define DELTEXT_COLOR RGB(255,255,255)
void CMainDlg::DelListApplet(int Threadindex, int Appkind)
{
	int Isitem = DelAppSameFind(Threadindex,Appkind);
	if(Isitem!=-1)
	{
		if(chakdelmultiselect.GetCheck()==1)
			MultiDelSelectAppIInfo(Threadindex);
		else
			DelSelectAppIInfo(Isitem);
	}
	else
	{
		if(chakdelmultiselect.GetCheck()==1)
			MultiAddSelectAppInfo(Threadindex);
		else
			AddSelectAppInfo(Threadindex,Appkind);
	}
}
void CMainDlg::DelColorRollback()
{
	for(int colrol = 0; colrol <(int) DelCol.size(); colrol++)
	{
		m_wndDivideListCtrl.SetItemColours(DelCol[colrol].item,DelCol[colrol].subitem,DelCol[colrol].grand_rgb,DelCol[colrol].text_rgb);
	}
	DelCol.clear();
}
int CMainDlg::DelAppSameFind(int item, int subitem)
{
	int col;
	for(col = 0; col <(int) DelCol.size(); col++)
	{
		if(DelCol[col].item==item&&DelCol[col].subitem==subitem)	
			return col;
	}
	return -1;
}
LRESULT CMainDlg::OnCbnSelchangeComboFuseset(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	PostMessage(WM_FUSECHANG,0,0);
	return 0;
}
LRESULT CMainDlg::OnFuseChange(UINT /*uMsg*/, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
{
	TCHAR FuseInfo[MAX_INIDATA];
	memset(FuseInfo,0,MAX_INIDATA);
	Cobfuseset.GetWindowText(FuseInfo,MAX_INIDATA);
	initIssue.FuseSet(_tcscmp(FuseInfo,"TRUE")==0);
	return 0;
}
void CMainDlg::AddSelectAppInfo(int Threadindex, int Appkind)
{
	//선택된 영역의 색 정보 저장
	AppletColor Col;
	Col.item=Threadindex;
	Col.subitem=Appkind;
	m_wndDivideListCtrl.GetItemColours(Threadindex,Appkind,Col.grand_rgb,Col.text_rgb);
	DelCol.push_back(Col);
	//선택된 영역의 색을 바꾼다(삭제 색으로 변경)
	m_wndDivideListCtrl.SetItemColours(Threadindex,Appkind,DELGRAUND_COLOR,DELTEXT_COLOR);
	m_wndDivideListCtrl.SetFocusSubItem(FALSE);
}
void CMainDlg::DelSelectAppIInfo(int DelItem)
{
	//색 정보를 되돌린다(원래 있던 색으로 돌린다)
	m_wndDivideListCtrl.SetItemColours(DelCol[DelItem].item,DelCol[DelItem].subitem,DelCol[DelItem].grand_rgb,DelCol[DelItem].text_rgb);
	m_wndDivideListCtrl.SetFocusSubItem(FALSE);
	//벡터 삭제 함수
	CTempletApi<vecDelColback>::DeleteVector(DelCol, DelItem);
}
void CMainDlg::MultiAddSelectAppInfo(int Threadindex)
{
	for(int ap = 1; ap < APPLET_DIVEDESIZE; ap++)
	{
		int Isitem = DelAppSameFind(Threadindex,ap);
		if(Isitem==-1)
		{
			AddSelectAppInfo(Threadindex,ap);
		}
	}
}
void CMainDlg::MultiDelSelectAppIInfo(int Threadindex)
{
	for(int ap = 1; ap < APPLET_DIVEDESIZE; ap++)
	{
		int Isitem = DelAppSameFind(Threadindex,ap);
		if(Isitem!=-1)
		{
			DelSelectAppIInfo(Isitem);
		}
	}
}
