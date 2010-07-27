#ifndef __TEMPLATESCARD_H__
#define __TEMPLATESCARD_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
template<typename TClass>
class CTemplateSCard : public myTSCard
{
private:
	TClass* SCardObject; 
	void (TClass::*_Callfunc)(UINT);
	int (TClass::*_TakeScardInfo)();
	CString (TClass::*_ScardInfo)(LPTSTR);
	CString (TClass::*_ScardInfoDel)(LPTSTR);
	void (TClass::*_step)(float);
	BOOL (TClass::*_SCardConnect)(int,DWORD&,SCARDHANDLE&);
	BOOL (TClass::*_SCardDisConnect)(SCARDHANDLE);
	BOOL (TClass::*_CommandT0)(SCARDHANDLE,CString,CString&,int, BOOL);
	BOOL (TClass::*_CommandT1)(SCARDHANDLE,CString,CString&,int, BOOL);
	BOOL (TClass::*_CommandAll)(SCARDHANDLE,DWORD,CString,CString&,int, BOOL);
public:
	//持失切
	CTemplateSCard(void):
	SCardObject(NULL),
	_Callfunc(NULL),
	_TakeScardInfo(NULL),
	_ScardInfo(NULL),
	_step(NULL),
	_SCardConnect(NULL),
	_SCardDisConnect(NULL),
	_CommandT0(NULL),
	_CommandT1(NULL)
	{
	}
	//社瑚切
	virtual ~CTemplateSCard(void)
	{
		ReleaseClase();
	}
	virtual void Callfunc(UINT callfunc)
	{
		if(_Callfunc)
			(*SCardObject.*_Callfunc)(callfunc);
	}
	virtual int TakeSCardInfo()
	{
		if(_TakeScardInfo)
			return (*SCardObject.*_TakeScardInfo)();
		return 0;
	}
	virtual CString SCardInfo(LPTSTR _info)
	{
		if(_ScardInfo)
			return (*SCardObject.*_ScardInfo)(_info);
		return "";
	}
	virtual CString SCardInfoDel(LPTSTR _info)
	{
		if(_ScardInfoDel)
			return (*SCardObject.*_ScardInfoDel)(_info);
		return "";
	}
	virtual void step(float _et=0)
	{
		if(_step)
			(*SCardObject.*_step)(_et);
	}
	virtual BOOL SCardConnect(int index,DWORD& ActiveProtocol, SCARDHANDLE& hCard)
	{
		if(_SCardConnect)
			return (*SCardObject.*_SCardConnect)(index,ActiveProtocol, hCard);
		return FALSE;
	}
	virtual BOOL SCardDisConnect(SCARDHANDLE hCard)
	{
		if(_SCardDisConnect)
			return (*SCardObject.*_SCardDisConnect)(hCard);
		return FALSE;
	}
	virtual BOOL CommandT0(SCARDHANDLE scard, CString apdu, CString& recv, int nCount=0, BOOL brecv=0)
	{
		if(_CommandT0)
			return (*SCardObject.*_CommandT0)(scard, apdu, recv, nCount, brecv);
		return FALSE;
	}
	virtual BOOL CommandT1(SCARDHANDLE scard,CString apdu, CString& recv, int nCount=0, BOOL brecv=0)
	{
		if(_CommandT1)
			return (*SCardObject.*_CommandT1)(scard, apdu, recv, nCount, brecv);
		return FALSE;
	}
	virtual BOOL CommandAll(SCARDHANDLE scard,DWORD protocol,CString apdu, CString& recv, int nCount=0, BOOL brecv=0)
	{
		if(_CommandAll)
			return (*SCardObject.*_CommandAll)(scard,protocol, apdu, recv, nCount, brecv);
		return FALSE;
	}
	void SetClass(TClass* _classObject)
	{
		SCardObject=_classObject;
	}
	TClass* GetClass()
	{
		return SCardObject;
	}
	void SetCallfunc(void(TClass::*_func)(UINT))
	{
		_Callfunc=_func;
	}
	void SetTakeScardInfo(int(TClass::*_func)())
	{
		_TakeScardInfo=_func;
	}
	void SetScardInfo(CString(TClass::*_func)(LPTSTR))
	{
		_ScardInfo=_func;
	}
	void SetScardInfoDel(CString(TClass::*_func)(LPTSTR))
	{
		_ScardInfoDel=_func;
	}
	void Setstep(void(TClass::*_func)(float))
	{
		_step=_func;
	}
	void SetSCardConnect(BOOL(TClass::*_func)(int,DWORD&, SCARDHANDLE&))
	{
		_SCardConnect=_func;
	}
	void SetSCardDisConnect(BOOL(TClass::*_func)(SCARDHANDLE))
	{
		_SCardDisConnect=_func;
	}
	void SetCommandT0(BOOL(TClass::*_func)(SCARDHANDLE,CString,CString&,int, BOOL))
	{
		_CommandT0=_func;
	}
	void SetCommandT1(BOOL(TClass::*_func)(SCARDHANDLE,CString,CString&,int, BOOL))
	{
		_CommandT1=_func;
	}
	void SetCommandAll(BOOL(TClass::*_func)(SCARDHANDLE,DWORD,CString,CString&,int, BOOL))
	{
		_CommandAll=_func;
	}
	void ReleaseClase()
	{
		if(SCardObject)
		{
			delete SCardObject; SCardObject=NULL;
		}
	}
};
#endif//#ifndef __TEMPLATESCARD_H__