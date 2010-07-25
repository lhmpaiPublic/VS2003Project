#ifndef __MEMORYCONTROLDLG_H__
#define __MEMORYCONTROLDLG_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  MEMORY_MAXBUTNUM	8

// CMemoryControlDlg 대화 상자입니다.
class CDlgControl;
class CMemoryControlDlg : public CDialog
{
	DECLARE_DYNAMIC(CMemoryControlDlg)

public:
	CMemoryControlDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CMemoryControlDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_MEMORYCONTROLDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	// 종료버튼
	CHoverButton mExitbut;
	CHoverButton mButHana;
	CHoverButton mButDul;
	CHoverButton mButSett;
	CHoverButton mButNet;
	CHoverButton mButDasos;
	CHoverButton mButAusos;
	CHoverButton mButIrgob;
	CHoverButton mButAudal;
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnPaint();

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
	afx_msg void OnBnClickedMemcondlgbutExit();
	afx_msg void OnBnClickedMemcondlgbut1();
	afx_msg void OnBnClickedMemcondlgbut2();
	afx_msg HRESULT OnEnterSizeMove(WPARAM wParam, LPARAM lParam);
	afx_msg HRESULT OnExitSizeMove(WPARAM wParam, LPARAM lParam);
};
#endif //__MEMORYCONTROLDLG_H__