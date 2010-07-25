#ifndef __AUTOLOGINDLG_H__
#define __AUTOLOGINDLG_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define AUTOLOGIN_EDITMAXNUM 3
// CAutoLoginDlg 대화 상자입니다.
class CDlgControl;
class CAutoLoginDlg : public CDialog
{
	DECLARE_DYNAMIC(CAutoLoginDlg)

public:
	CAutoLoginDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CAutoLoginDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_AUTOLOGIN };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	//오토로그인이 설정된 상태인가?
	BOOL bAutoLogin;
	CString uId;
	CString uPass;
	//
	BOOL bEnableDlg;
	BOOL bDataLoad;
	CImage SkinImage;
	int Width;
	int Height;
	POINT Skinpos;
	POINT Winpos;
	BOOL SettingMask(DWORD mask);
	void DlgClose();
	void (CDlgControl::*pfunc)(DWORD flag, RECT* r);
	void initActive(void (CDlgControl::*f)(DWORD , RECT*),POINT pos);

	afx_msg void OnPaint();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	CHoverButton mExit;
	CHoverButton mButCancel;
	CHoverButton mButOk;
	afx_msg void OnBnClickedAutologin0();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	CString mUserid;
	CString mPass;
	CString mRePass;
	void EditSetting(DWORD Id, DWORD pos);
	void Clicked(DWORD flag,RECT* r);
	afx_msg void OnBnClickedAutologin1();
	afx_msg void OnBnClickedAutologin2();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	static CAutoLoginDlg* autolog;

	void idandpass_encode();
	void resultchange(CString dt, char buf[], BOOL b);
	afx_msg HRESULT OnEnterSizeMove(WPARAM wParam, LPARAM lParam);
	afx_msg HRESULT OnExitSizeMove(WPARAM wParam, LPARAM lParam);
	BOOL SmartCardConnectFindding();
};
#endif //__AUTOLOGINDLG_H__