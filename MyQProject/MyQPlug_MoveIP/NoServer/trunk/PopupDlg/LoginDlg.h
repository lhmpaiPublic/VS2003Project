#ifndef __LOGINDLG_H__
#define __LOGINDLG_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  LOGINDLG_MAIN		0x01
#define  LOGINDLG_SECURITY	0x02


class CDlgControl;
// CLoginDlg 대화 상자입니다.

class CLoginDlg : public CDialog
{
	DECLARE_DYNAMIC(CLoginDlg)

public:
	CLoginDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CLoginDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_LOGINDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	BOOL bEnableDlg;
	//리스트 Select flag
	WORD SelectFlag;
	CImage SkinImage;
	int Width;
	int Height;
	POINT Skinpos;
	POINT Winpos;
	BOOL SettingMask(DWORD mask);
	void DlgClose();
	void SecurityDlgClose();
	void (CDlgControl::*pfunc)(DWORD flag,RECT* r);
	void initActive_Main(void (CDlgControl::*f)(DWORD , RECT* ),POINT pos);
	void initActive_Security(void (CDlgControl::*f)(DWORD , RECT* ),POINT pos);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	CHoverButton mExit;
	CHoverButton mButOk;
	CHoverButton mButModify;
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnBnClickedLogindlg0();
	afx_msg void OnBnClickedLogindlg1();
	afx_msg void OnBnClickedLogindlg2();
	CString mPass;
	void EditSetting(DWORD Id, DWORD pos);
	void Clicked(DWORD flag,RECT* r);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg HRESULT OnEnterSizeMove(WPARAM wParam, LPARAM lParam);
	afx_msg HRESULT OnExitSizeMove(WPARAM wParam, LPARAM lParam);
	BOOL SmartCardConnectFindding();
};
#endif //__LOGINDLG_H__