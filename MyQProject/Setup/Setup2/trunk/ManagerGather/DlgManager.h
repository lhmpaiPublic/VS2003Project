#ifndef __DLGMANAGER_H__
#define __DLGMANAGER_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CDLGManager : public CManager
{
public:
	//생성자
	CDLGManager(void);
	//소멸자
	~CDLGManager(void);
/**************************메니져 저장  변수 ******************************/

/***********************초기화 함수*****************************************/
	//초기화 함수
	void init();
	//dll이 로드 되면서 초기화 되어져야할 dlg 클래스
	void reinit();
	//스텝 함수
	void initMenu();
/*************진행 함수**************************************************/
	void step(BYTE et=0);
	void Draw();
	void CallDlg(char Flag);
/*************dlg 클래스 변수*********************************************************/
	map<UINT, CBaseDlg*> Dlg;
	static CManager* Manager;

};
#endif//#ifndef __DLGMANAGER_H__