#ifndef __TEMPLATEENCRPDES_H__
#define __TEMPLATEENCRPDES_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

template<typename TClass>
class CTemplateEncrypDES : public myTDESEncrypt
{
private:
	TClass* DESObject; 
	void (TClass::*_Callfunc)(UINT);
	void (TClass::*_step)(float _et);
public:
	//持失切
	CTemplateEncrypDES(void):
	DESObject(NULL),
	_Callfunc(NULL),
	_step(NULL)
	{
	}
	//社瑚切
	virtual ~CTemplateEncrypDES(void)
	{
		ReleaseClase();
	}
	virtual void Callfunc(UINT callfunc)
	{
		if(_Callfunc)
			(*DESObject.*_Callfunc)(callfunc);
	}
	virtual void step(float _et=0)
	{
		if(_step)
			(*DESObject.*_step)(_et);
	}
	void SetClass(TClass* _classObject)
	{
		DESObject=_classObject;
	}
	TClass* GetClass()
	{
		return DESObject;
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
		if(DESObject)
		{
			delete DESObject; DESObject=NULL;
		}
	}
};
#endif//#ifndef __TEMPLATEENCRPDES_H__