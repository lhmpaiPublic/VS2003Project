// TCPClientDlg.h : 헤더 파일
//

#pragma once

#define  BUFSIZE 4096
// CTCPClientDlg 대화 상자
class CWnd;
class CTCPClientDlg : public CDialog
{
// 생성
public:
#pragma pack(1)
	typedef struct _ProtoInfo
	{
		char name[64];
		size_t len;
	}INFO;
	char buf[BUFSIZE+1];
#pragma pack()
	CTCPClientDlg(CWnd* pParent = NULL);	// 표준 생성자

// 대화 상자 데이터
	enum { IDD = IDD_TCPCLIENT_DIALOG };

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
	// 통신로드 쓰래드 이벤트
	bool loopstop;
	BOOL SetLoop();
	BOOL dataLoop();
	BOOL StopLoop();
	BOOL loop();
	HANDLE hThread;
	static DWORD WINAPI ClientMain(LPVOID param);

	SOCKET sock; //소켓객체 생성
	//에디트핸들, 버튼핸들
	CWnd* hEditSend;
	CWnd* hEditrecv;
	CWnd* hOkButton;
	CWnd* hOkButton2;
	CWnd* hConnetButton;
	CWnd* hDisConnectButton;
	HANDLE hReadEvent, hWriteEvent; // 이벤트객체
	u_short port;
	CString ip;
	void DisplayText(char* fmt,...);
	void err_quit(char* msg);
	void err_display(char* msg);
	int recvn(SOCKET s, char* buf, int len , int flags);
protected:
	virtual void OnOK();
public:
	afx_msg void OnBnClickedBConnect();
	afx_msg void OnBnClickedBDisconnect();
	afx_msg void OnBnClickedBRemove();
	afx_msg void OnBnClickedEnable();
	afx_msg void OnBnClickedDisable();
};
