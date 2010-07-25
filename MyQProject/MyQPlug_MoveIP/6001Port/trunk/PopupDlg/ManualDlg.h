#ifndef __MANUALDLG_H__
#define __MANUALDLG_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// CManualDlg 대화 상자입니다.
class CDlgControl;
class CManualDlg : public CDialog
{
	DECLARE_DYNAMIC(CManualDlg)

public:
	CManualDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CManualDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_MANUALDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:

	BOOL bEnableDlg;
	DWORD DataLoad;
	CImage SkinImage;
	int Width;
	int Height;
	POINT Skinpos;
	POINT Winpos;
	BOOL SettingMask(DWORD mask);
	void DlgClose();
	void (CDlgControl::*pfunc)(DWORD flag, RECT* r);
	void initActive(void (CDlgControl::*f)(DWORD , RECT*),POINT pos, DWORD source);
	void Clicked(DWORD flag,RECT* r);

	afx_msg void OnPaint();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	CHoverButton mExitbut;
	CHoverButton mbutF;
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnBnClickedManualbutExit();
	afx_msg void OnBnClickedManualbut1();
	afx_msg HRESULT OnEnterSizeMove(WPARAM wParam, LPARAM lParam);
	afx_msg HRESULT OnExitSizeMove(WPARAM wParam, LPARAM lParam);
};
#endif //__MANUALDLG_H__