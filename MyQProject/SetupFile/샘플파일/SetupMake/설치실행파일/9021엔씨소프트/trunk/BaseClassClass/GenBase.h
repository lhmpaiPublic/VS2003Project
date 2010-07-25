#ifndef __HM_GENBASE_H__
#define __HM_GENBASE_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CGenBase
{
public:
	//생성자
	CGenBase(void);
	//소멸자
	virtual ~CGenBase(void);
/***********************초기화 함수*****************************************/
	//초기화 함수
	virtual BOOL init();
	//dll이 로드 되면서 초기화 되어져야할 dlg 클래스
	virtual BOOL reinit();
	//스텝 함수
	virtual BOOL initMenu();
/*************진행 함수**************************************************/
	virtual void step(BYTE et=0);
	virtual void Draw();
	virtual BOOL CallFunc(UINT flag);
};
#endif//#ifndef __HM_GENBASE_H__