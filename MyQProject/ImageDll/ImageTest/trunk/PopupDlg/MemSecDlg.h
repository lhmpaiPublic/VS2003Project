
#ifndef __MEMSECDLG_H__
#define __MEMSECDLG_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


// CMemSecDlg 대화 상자입니다.

#define  MEMSEC_RIDIOMAXNUM  2
class CDlgControl;
class CMemSecDlg : public CDialog
{
	DECLARE_DYNAMIC(CMemSecDlg)

public:
	CMemSecDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CMemSecDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_MEMSECDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	BOOL bSetttingSecurity;
	BOOL bEnableDlg;
	BOOL bDataLoad;
	CImage SkinImage;
	CButton* Ridio[MEMSEC_RIDIOMAXNUM];
	int Width;
	int Height;
	POINT Skinpos;
	POINT Winpos;
	BOOL SettingMask(DWORD mask);
	void DlgClose();
	void (CDlgControl::*pfunc)(DWORD flag, RECT* r);
	void initActive(void (CDlgControl::*f)(DWORD , RECT* ),POINT pos);
	void RidioSetting(DWORD Id, DWORD pos);
	void Clicked(DWORD flag, RECT* r);

	virtual BOOL OnInitDialog();
	CHoverButton mExit;
	CHoverButton mButOk;
	afx_msg void OnPaint();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnBnClickedMemsec0();
	afx_msg void OnBnClickedMemsec1();
	afx_msg HRESULT OnEnterSizeMove(WPARAM wParam, LPARAM lParam);
	afx_msg HRESULT OnExitSizeMove(WPARAM wParam, LPARAM lParam);
	afx_msg void OnBnClickedMemsec2();
	afx_msg void OnBnClickedMemsec3();
};
#endif // __MEMSECDLG_H__