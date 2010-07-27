// DeleteDriverDlg.h : 헤더 파일
//

#pragma once
#include "afxwin.h"


// CDeleteDriverDlg 대화 상자
class CDeleteDriverDlg : public CDialog
{
// 생성
public:
	CDeleteDriverDlg(CWnd* pParent = NULL);	// 표준 생성자

// 대화 상자 데이터
	enum { IDD = IDD_DELETEDRIVER_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원


// 구현
protected:
	HICON m_hIcon;

	// 메시지 맵 함수를 생성했습니다.
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	CStatic m_inform;
	afx_msg void OnClose();
	afx_msg void OnBnClickedButtonClose();
	afx_msg void OnBnClickedButtonDelete();
	CButton m_buttonclose;
	CButton m_buttondelete;
	CFont* font;
};
