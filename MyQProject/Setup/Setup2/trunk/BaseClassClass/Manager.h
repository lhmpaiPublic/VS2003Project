#ifndef __HM_MANAGER_H__
#define __HM_MANAGER_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CManager
{
public:
	//생성자
	CManager(void);
	//소멸자
	virtual ~CManager(void);
/**************************메니져 저장  변수 ******************************/
	deque<CManager*> dqManager;
	virtual void SetManger(CManager* Manager);
/***********************초기화 함수*****************************************/
	//초기화 함수
	virtual void init();
	//dll이 로드 되면서 초기화 되어져야할 dlg 클래스
	virtual void reinit();
	//스텝 함수
	virtual void initMenu();
	virtual BOOL SetImageChang(UINT nID,UINT* GetnID);
/*************진행 함수**************************************************/
	virtual void CallDlg(char Flag);
	virtual void step(BYTE et=0);
	virtual void Draw();
};
#endif//#ifndef __HM_MANAGER_H__