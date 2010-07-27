#if !defined(AFX_SCARDMANAGER_H__8B4A93FB_F34D_49B8_92E1_AD9B7BE74700__INCLUDED_)
#define AFX_SCARDMANAGER_H__8B4A93FB_F34D_49B8_92E1_AD9B7BE74700__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// PC/SC header files
#include "winscard.h"
#include "scarderr.h"
#include "DES.h"
#include "seedx.h"

/////////////////////////////////////////////////////////////////////////////
// SCardManager window

class SCardManager : public CWnd
{
// Construction
public:
	SCardManager();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SCardManager)
	//}}AFX_VIRTUAL

// Implementation
public:
	CString m_szAtr;
	HWND g_DlgHandle;
	int Seed_Encrypt(int nMode,BYTE* inData,int nLen,BYTE nKey[]);
	int wrt_CapFileInfo(CString sMsg);
	int wrt_logfile(CString sMsg, int rLen, BYTE Data[]);
	int m_SCardTransmit_Byte(int sCnt, BYTE *sByte, BYTE *rByte);
	CString m_SCardTransmit_Text(CString szPacket,CString szData);
	int ReqMsg(CString szText);
	void ErrorMsg(CString szText);
	void ShowMsg(CString szText);
	CString StrToEnc(CString szSour, CString szKey, int nFlag);
	BOOL InsertValueCheck(CString szData);
	BOOL NumberValueCheck(CString szData);
	CString MakeRandomNumber(int nCnt);
	CString CommTrans(CString szSendData);
	CString m_SCardListReaders();
	void m_SCardDisconnect();
	BYTE SendBuf[255];
	BYTE RecvBuf[255];
	int PackTrim(CString szSource);
	CString m_SCardTransmit(CString szData);
	DWORD SCardProtocol;
	void m_SCardGetStatus(LPCTSTR lpstReader);
	CString m_csResult;
	SCARDHANDLE hCardHandle;
	SCARDCONTEXT hContext;
	long m_SCardConnect(LPCTSTR lpstReader);
	int m_FillReaderComboBox(CComboBox *combobox);
	LONG m_SCardEstablishContext();
	virtual ~SCardManager();

	// Generated message map functions
protected:
	CString m_csReaderList;
	WCHAR szReader[256];
	WCHAR szCard[256];
	LPTSTR ReaderTemp;
	OPENCARDNAME_EX dlgStruct;
	//{{AFX_MSG(SCardManager)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SCARDMANAGER_H__8B4A93FB_F34D_49B8_92E1_AD9B7BE74700__INCLUDED_)
