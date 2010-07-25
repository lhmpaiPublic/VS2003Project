#ifndef __DOWNLOAD_H__
#define __DOWNLOAD_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CDataDownLoad;
class CDownload
{
public:
	//생성자
	CDownload(void);
	//소멸자
	~CDownload(void);

	CDataDownLoad* dataload;
	void init();
	//스텝 함수
	void stepLoop(BYTE et=0);
	//Draw함수
	void Draw();
	//다운로드 준비 작업을 한다 (서버와 연결 버전 체그를 한다)
	BOOL DownLoadStart();
	//위 함수에서 TRUE가 오면 다운로드를 시작 한다
	BOOL DownLoad();
	void DlgClose();
	BOOL bcomplete;

	//메인 루프 스래드
	//윈스래드 객체
	CWinThread* pThread;
	//스래드 설정
	BOOL SetThread(CDataDownLoad* d);
	//스래드 제거
	BOOL StopThread();
	//스래드 함수
	static UINT ThreadProc(LPVOID param);

	static CDownload* pDownload;
};
#endif//#ifndef __DOWNLOAD_H__