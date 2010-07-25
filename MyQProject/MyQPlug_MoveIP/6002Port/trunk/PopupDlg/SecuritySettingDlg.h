#ifndef __SECURITYSETTINGDLG_H__
#define __SECURITYSETTINGDLG_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  SECURITY_RIDIOMAXNUM  2
// CSecuritySettingDlg 대화 상자입니다.
class CDlgControl;
class CSecuritySettingDlg : public CDialog
{
	DECLARE_DYNAMIC(CSecuritySettingDlg)

public:
	CSecuritySettingDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSecuritySettingDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_SECURITYSETTINGDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	BOOL bSetttingSecurity;
	BOOL bEnableDlg;
	BOOL bDataLoad;
	CImage SkinImage;
	CButton* Ridio[SECURITY_RIDIOMAXNUM];
	int Width;
	int Height;
	POINT Skinpos;
	POINT Winpos;
	BOOL SettingMask(DWORD mask);
	void DlgClose();
	void (CDlgControl::*pfunc)(DWORD flag, RECT* r);
	void initActive(void (CDlgControl::*f)(DWORD , RECT* ),POINT pos);

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	CHoverButton mExit;
	CHoverButton mButOk;
	void Clicked(DWORD flag,RECT* r);
	void RidioSetting(DWORD Id, DWORD pos);
	void EditSetting(DWORD Id, DWORD pos);
	afx_msg void OnBnClickedSstting0();
	afx_msg void OnBnClickedSstting1();
	CHoverButton mButFind;
	afx_msg void OnBnClickedSstting2();
	afx_msg void OnBnClickedSstting3();
	afx_msg void OnBnClickedSstting4();
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg HRESULT OnEnterSizeMove(WPARAM wParam, LPARAM lParam);
	afx_msg HRESULT OnExitSizeMove(WPARAM wParam, LPARAM lParam);
};
#endif //__SECURITYSETTINGDLG_H__