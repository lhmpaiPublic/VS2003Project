#if !defined(AFX_ANYQUITOUSCTL_H__5755CFD4_87CB_4D59_8B58_000A62109AE7__INCLUDED_)
#define AFX_ANYQUITOUSCTL_H__5755CFD4_87CB_4D59_8B58_000A62109AE7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "define.h"
#include "structure.h"


// AnyQuitousCtl.h : Declaration of the CAnyQuitousCtrl ActiveX Control class.

/////////////////////////////////////////////////////////////////////////////
// CAnyQuitousCtrl : See AnyQuitousCtl.cpp for implementation.

class CAnyQuitousCtrl : public COleControl
{
	DECLARE_DYNCREATE(CAnyQuitousCtrl)

// Constructor
public:
	CAnyQuitousCtrl();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAnyQuitousCtrl)
	public:
	virtual void OnDraw(CDC* pdc, const CRect& rcBounds, const CRect& rcInvalid);
	virtual void DoPropExchange(CPropExchange* pPX);
	virtual void OnResetState();
	//}}AFX_VIRTUAL
	SCARD_READERSTATE	ReaderState;
	SCARD_IO_REQUEST	IO_Request;
	SCARDCONTEXT		ContextHandle;
	SCARDHANDLE			CardHandle;// = 0;

	CARDPACKET					CPacket;

	int CardConnect;// = FALSE;

	short				ReaderCount;
	BYTE				pResponseBuffer[MAX_RESPONSE];
	unsigned long		ResponseLength;
	char				ReaderName[NUMBER_OF_READERS][NAME_LENGTH];

	long			    ProtocolType;
	DWORD				ActiveProtocol;// = 0;



	BYTE	CardType[5];				// 카드 종류 (4) 

// Implementation
	int	PCSC_ProcConnect();
	BOOL PCSC_ProcEstablishContext();
	int PCSC_ICPowerOn(char* dataATR, char* dataRTN);
	int PCSC_Transmit(CARDPACKET *CPk);
	void Util_Decompress(BYTE *bySource, BYTE *byDestination, int byCount);
	void Util_Compress(BYTE *bySource, BYTE *byDestination, int byCount);
	void Util_HexToDecEndian(BYTE * byHex, BYTE * byDec, int hexSize, int decSize);
	ULONG Util_DecToHex(BYTE *byDec, BYTE *byHex, int decSize, int hexSize, int Type);
	//드라이버 검색 함수
	BOOL DriverFind();
protected:
	~CAnyQuitousCtrl();

	DECLARE_OLECREATE_EX(CAnyQuitousCtrl)    // Class factory and guid
	DECLARE_OLETYPELIB(CAnyQuitousCtrl)      // GetTypeInfo
	DECLARE_PROPPAGEIDS(CAnyQuitousCtrl)     // Property page IDs
	DECLARE_OLECTLTYPE(CAnyQuitousCtrl)		// Type name and misc status

// Message maps
	//{{AFX_MSG(CAnyQuitousCtrl)
		// NOTE - ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

// Dispatch maps
	//{{AFX_DISPATCH(CAnyQuitousCtrl)
	afx_msg BSTR ChargeInit();
	afx_msg BSTR ChargeOne(LPCTSTR randomNum, LPCTSTR strSvr, LPCTSTR money, LPCTSTR PIN);
	afx_msg BSTR ChargeTwo(LPCTSTR strR, LPCTSTR strS2);
	afx_msg BSTR ChargeComplete();
	afx_msg BSTR ReleaseLock();
	afx_msg BSTR PurchaseInit();
	afx_msg BSTR PurchaseOne(LPCTSTR strPPpsam, LPCTSTR strPSAMID, LPCTSTR strNTpsam, LPCTSTR strMoney, LPCTSTR strS2);
	afx_msg BSTR PurchaseComplete(LPCTSTR strDate, LPCTSTR strS2);
	afx_msg BSTR RecoveryInit();
	afx_msg BSTR RecoveryCompletion(LPCTSTR strNTpsam, LPCTSTR strTRTpsam, LPCTSTR strDate, LPCTSTR strS2);
	afx_msg BSTR ReadBalance();
	//}}AFX_DISPATCH
	DECLARE_DISPATCH_MAP()

	afx_msg void AboutBox();

// Event maps
	//{{AFX_EVENT(CAnyQuitousCtrl)
	//}}AFX_EVENT
	DECLARE_EVENT_MAP()

// Dispatch and event IDs
public:
	BSTR GetErrorString(WORD dw, int nMode);
	enum {
		dispidDriverInstall = 1L,	//{{AFX_DISP_ID(CAnyQuitousCtrl)
	dispidChargeInit = 1L,
	dispidChargeOne = 2L,
	dispidChargeTwo = 3L,
	dispidChargeComplete = 4L,
	dispidReleaseLock = 5L,
	dispidPurchaseInit = 6L,
	dispidPurchaseOne = 7L,
	dispidPurchaseComplete = 8L,
	dispidRecoveryInit = 9L,
	dispidRecoveryCompletion = 10L,
	dispidReadBalance = 11L,
	//}}AFX_DISP_ID
	};
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ANYQUITOUSCTL_H__5755CFD4_87CB_4D59_8B58_000A62109AE7__INCLUDED)
