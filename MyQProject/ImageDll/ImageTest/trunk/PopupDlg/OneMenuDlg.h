
#ifndef __ONEMENUDLG_H__
#define __ONEMENUDLG_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// COneMenuDlg 대화 상자입니다.
#define  ONEMENU_ONE	0x01
#define  ONEMENU_TOW	0x02
#define  ONEMENU_THREE	0x04
#define  ONEMENU_FOUR	0x08
#define  ONEMENU_FIVE	0x10
#define  ONEMENU_SIX	0x20

#define  ONECLICK_EIGHT	 8


#define  MAX_BUTNUM	12

class CDlgControl;
class COneMenuDlg : public CDialog
{
	DECLARE_DYNAMIC(COneMenuDlg)

public:
	COneMenuDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~COneMenuDlg();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_ONEMENUDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	BOOL bEnableDlg;
	CImage SkinImage;
	int Width;
	int Height;
	POINT Skinpos;
	POINT Winpos;
	//리스트 Select flag
	WORD SelectFlag;
	virtual BOOL OnInitDialog();
	//팝업1창
	void initLoadOne(void (CDlgControl::*f)(DWORD , RECT* ),POINT pos);
	//팝업2창
	void initLoadTow(void (CDlgControl::*f)(DWORD , RECT* ),POINT pos);
	//팝업3창
	void initLoadThree(void (CDlgControl::*f)(DWORD , RECT* ),POINT pos);
	//팝업4창
	void initLoadFour(void (CDlgControl::*f)(DWORD , RECT* ),POINT pos);
	//팝업5창
	void initLoadFive(void (CDlgControl::*f)(DWORD , RECT* ),POINT pos);
	//팝업6창
	void initLoadSix(void (CDlgControl::*f)(DWORD , RECT* ),POINT pos);
	//마스크 세팅
	BOOL SettingMask(DWORD mask);
	//창을 죽인다
	void DlgClose();
	afx_msg void OnClose();
	afx_msg void OnPaint();
	CHoverButton mButHana;
	CHoverButton mButDul;
	CHoverButton mButSett;
	CHoverButton mButNet;
	CHoverButton mButDasos;
	CHoverButton mButausos;
	CHoverButton mButIrgob;
	CHoverButton mButaudal;
	CHoverButton mButAhob;
	CHoverButton mButaul;
	CHoverButton mButaulhana;
	CHoverButton mButauldul;
	CHoverButton mExitbut;
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnBnClickedDlgonebutexit();
	//CDlgControl클래그 함수를 포인터로 함수를 실행 시키기 해 선언
	void (CDlgControl::*pfunc)(DWORD flag, RECT* r);
	//버튼이 클릭 되었을때
	void Clicked(DWORD flag,RECT* r);
	//버튼 클릭 시 예외 플래그 설정 시 작동 함수
	void AssertExeClick(CHoverButton* but);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnBnClickedButdlgone4();
	afx_msg void OnBnClickedButdlgone1();
	afx_msg void OnBnClickedButdlgone2();
	afx_msg void OnBnClickedButdlgone3();
	afx_msg void OnBnClickedButdlgone5();
	afx_msg void OnBnClickedButdlgone6();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnBnClickedButdlgone7();
	afx_msg void OnBnClickedButdlgone8();
	afx_msg HRESULT OnEnterSizeMove(WPARAM wParam, LPARAM lParam);
	afx_msg HRESULT OnExitSizeMove(WPARAM wParam, LPARAM lParam);
};
#endif //__ONEMENUDLG_H__