
#ifndef __SUBMENUDLGMANAGER_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __SUBMENUDLGMANAGER_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  _SUBMANAGER  CSubMenuDlgManager::GetClass()
class CSubMenuDlgManager : public SubManagerInterface 
{
	static SubManagerInterface* my;
	CAtlMap<UINT,CButtonMenuDialog*> butDlg;
	CAtlMap<UINT,CListBoxMenuDialog*> listDlg;
	CAtlMap<UINT,CInsertMenuDialog*> insertDlg; 
	CAtlMap<UINT,SubDlgInterface*> findDlg; 
	CAtlMap<UINT,SubDlgInterface*>::CPair* pPair;
public:
	static SubManagerInterface* GetClass()
	{
		return my;
	}
	//-------------인터페이스 재정의 --------------//
	virtual void step(float et);
	virtual void Draw();
	virtual	void releaseDlgManager();
	virtual void CallSubDlg(UINT nSubId);
	//---------------------------------------------------//
	CSubMenuDlgManager();
	~CSubMenuDlgManager();
	void initSubMenuDlgManager(HWND hWnd,DlgRepoInterface* DlgRepository,ButRepoInterface* _butRepository);
};
#endif// __SUBMENUDLGMANAGER_B7A15A9D01DC403996FC45F7F92F52D3_H__
