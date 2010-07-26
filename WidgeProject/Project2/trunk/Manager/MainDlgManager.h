
#ifndef __MAINDLGMANAGER_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __MAINDLGMANAGER_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  _MAINMANAGER  CMainDlgManager::GetClass()
class CMainDlgManager : public MainManagerInterface
{
	static MainManagerInterface* my;
	CCircleMath cire;
	vector<CMySubDialog*> sDlg;
public:
	static MainManagerInterface* GetClass()
	{
		return my;
	}
	//-------------인터페이스 재정의 --------------//
	virtual void step(float et);
	virtual void Draw();
	virtual	void releaseDlgManager();
	virtual void SetAnimation();
	virtual void ShowWin(int nShow=SW_SHOW);
	//---------------------------------------------------//
	CMainDlgManager();
	~CMainDlgManager();
	void initMainDlgManager(HWND hWnd, DlgRepoInterface* DlgRepository);
};
#endif// __MAINDLGMANAGER_B7A15A9D01DC403996FC45F7F92F52D3_H__
