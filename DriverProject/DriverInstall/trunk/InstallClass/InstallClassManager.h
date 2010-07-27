#ifndef __MANAGER_INSTALLCLASSMANAGER_H__
#define __MANAGER_INSTALLCLASSMANAGER_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
class CInstallClassManager : public CManager
{
public:
	//생성자
	CInstallClassManager(void);
	//소멸자
	~CInstallClassManager(void);
/**************************변수 ******************************/
public:
	static BOOL bUnInstall;
	static BOOL bDriverInstall;
/***********************초기화 함수*****************************************/
	//초기화 함수
	BOOL init();
	//dll이 로드 되면서 초기화 되어져야할 dlg 클래스
	BOOL reinit();
	//스텝 함수
	BOOL initMenu();
/*************진행 함수**************************************************/
	void step(BYTE et=0);
	void Draw();
	void CallDlg(char Flag);
/*************dlg 클래스 변수*********************************************************/
	vector<CBaseDlg*> MemDlg;
/*****************************일반함수********************************************/
	void initLoadImage();
	void DeleteItemAll(void);
	void initDlgClass();
	void DeleteDlgClass();
	BOOL IsDriverExamination(LPCTSTR sys,LPCTSTR DeviceName);
};
#endif//#ifndef __MANAGER_INSTALLCLASSMANAGER_H__