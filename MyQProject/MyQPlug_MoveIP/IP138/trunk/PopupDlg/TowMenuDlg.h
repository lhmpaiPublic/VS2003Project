#ifndef __TOWMENUDLG_H__
#define __TOWMENUDLG_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  TWOMENU_EDITMAXNUM	2
#define  TWO_URLLISTMAX		8
// CTowMenuDlg 대화 상자입니다.
class CDlgControl;
class CTowMenuDlg : public CDialog
{
	DECLARE_DYNAMIC(CTowMenuDlg)

public:
	CTowMenuDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CTowMenuDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_TOWMENUDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CLBListBox mListBox;

	BOOL bEnableDlg;
	BOOL bDataLoad;
	CImage SkinImage;
	int Width;
	int Height;
	POINT Skinpos;
	POINT Winpos;
	int Listindex;
	vector<CString> UrlList;

	BOOL SettingMask(DWORD mask);

	void initListLoadOne(void (CDlgControl::*f)(DWORD , RECT* ),POINT pos);
	void (CDlgControl::*pfunc)(DWORD flag, RECT* r);
	virtual BOOL OnInitDialog();
	void DlgClose();
	void Clicked(DWORD flag,RECT* r);
	void EditSetting(DWORD Id, DWORD pos);
	void ListSetting();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnBnClickedButInsert();
	afx_msg void OnBnClickedBut0();
	afx_msg void OnBnClickedButDelete();
	afx_msg void OnBnClickedButGo();
	LRESULT OnSelChangeListBox(WPARAM wParam, LPARAM lParam);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnEnSetfocusEditUrl();
	CHoverButton mExit;
	CHoverButton mButInsert;
	CHoverButton mButDelete;
	CHoverButton mButGo;
	afx_msg HRESULT OnEnterSizeMove(WPARAM wParam, LPARAM lParam);
	afx_msg HRESULT OnExitSizeMove(WPARAM wParam, LPARAM lParam);
};
#endif //__TOWMENUDLG_H__