#ifndef __TEMPLATEENCRPSEEDX_H__
#define __TEMPLATEENCRPSEEDX_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

template<typename TClass>
class CTemplateEncrypSeedx : public myTEncrypt
{
private:
	TClass* SeedxObject; 
	void (TClass::*_Callfunc)(UINT);
	void (TClass::*_step)(float _et);
public:
	//持失切
	CTemplateEncrypSeedx(void):
	SeedxObject(NULL),
	_Callfunc(NULL),
	_step(NULL)
	{
	}
	//社瑚切
	virtual ~CTemplateEncrypSeedx(void)
	{
		ReleaseClase();
	}
	virtual void Callfunc(UINT callfunc)
	{
		if(_Callfunc)
			(*SeedxObject.*_Callfunc)(callfunc);
	}
	virtual void step(float _et=0)
	{
		if(_step)
			(*SeedxObject.*_step)(_et);
	}
	void SetClass(TClass* _classObject)
	{
		SeedxObject=_classObject;
	}
	TClass* GetClass()
	{
		return SeedxObject;
	}
	void SetCallfunc(void(TClass::*_func)(UINT))
	{
		_Callfunc=_func;
	}
	void Setstep(void(TClass::*_func)(float))
	{
		_step=_func;
	}
	void ReleaseClase()
	{
		if(SeedxObject)
		{
			delete SeedxObject; SeedxObject=NULL;
		}
	}
};
#endif//#ifndef __TEMPLATEENCRPSEEDX_H__