#ifndef __MODIFIDLG_H__
#define __MODIFIDLG_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  MODIFY_EDITMAXNUM	3
#define  MODIFYDLG_RESI		0x01
#define  MODIFYDLG_MODI		0x02

// CModifyDlg 대화 상자입니다.
class CDlgControl;
class CModifyDlg : public CDialog
{
	DECLARE_DYNAMIC(CModifyDlg)

public:
	CModifyDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CModifyDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_MODIFYDLG };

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
	void EditSetting(DWORD Id, DWORD pos);
	void (CDlgControl::*pfunc)(DWORD flag, RECT* r);
	void initActive_Resi(void (CDlgControl::*f)(DWORD , RECT* ),POINT pos);
	void initActive_Modi(void (CDlgControl::*f)(DWORD , RECT* ),POINT pos);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	CHoverButton mExit;
	CHoverButton mButOk;
	void Clicked(DWORD flag,RECT* r);
	afx_msg void OnBnClickedModify0();
	afx_msg void OnBnClickedModify1();
	CString mPass;
	CString mNewPass;
	CString mRePass;
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg HRESULT OnEnterSizeMove(WPARAM wParam, LPARAM lParam);
	afx_msg HRESULT OnExitSizeMove(WPARAM wParam, LPARAM lParam);
};
#endif //__MODIFIDLG_H__