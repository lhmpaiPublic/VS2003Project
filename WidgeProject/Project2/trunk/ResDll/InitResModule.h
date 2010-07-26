
#ifndef __INITRESMODULE_H__
#define __INITRESMODULE_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  _RESCLASS  CInitResModule::GetClass()
#define  _RESMODULE _RESCLASS->GetInstance()
class CInitResModule
{
	HMODULE hModule;
	static CInitResModule* my;
public:
	//持失切
	CInitResModule(void);
	//社瑚切
	~CInitResModule(void);
	static CInitResModule* GetClass()
	{
		return my;
	}
	void initModule(LPCTSTR strModule);
	void ReleaseModule();
	HMODULE GetInstance();
};
#endif// __INITRESMODULE_H__ 
