#ifndef __TEMPLATESCARDISSUE_H__
#define __TEMPLATESCARDISSUE_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

template<typename TClass>
class CTemplateSCardIssue : public myTSCardIssue
{
private:
	TClass* SCardIssueObject; 
	void (TClass::*_Callfunc)(UINT);
	int (TClass::*_TakeScardInfo)(vecSCard vSCard);
	int (TClass::*_DeleteScardInfo)(int _index);
	int (TClass::*_PrograssSetting)(int _index, int _bar);
	int (TClass::*_PrograssString)(int _index, CString _str);
	void (TClass::*_IssueFunc)(int _index);
	BOOL (TClass::*_IssueThreadFind)();
	void (TClass::*_step)(float _et);
public:
	//持失切
	CTemplateSCardIssue(void):
	SCardIssueObject(NULL),
	_Callfunc(NULL),
	_TakeScardInfo(NULL),
	_DeleteScardInfo(NULL),
	_PrograssSetting(NULL),
	_PrograssString(NULL),
	_IssueFunc(NULL),
	_IssueThreadFind(NULL),
	_step(NULL)
	{
	}
	//社瑚切
	virtual ~CTemplateSCardIssue(void)
	{
		ReleaseClase();
	}
	virtual void Callfunc(UINT callfunc)
	{
		if(_Callfunc)
			(*SCardIssueObject.*_Callfunc)(callfunc);
	}
	virtual int TakeSCardInfo(vecSCard vSCard)
	{
		if(_TakeScardInfo)
			return (*SCardIssueObject.*_TakeScardInfo)(vSCard);
		return 0;
	}
	virtual int DeleteSCardInfo(int index)
	{
		if(_DeleteScardInfo)
			return (*SCardIssueObject.*_DeleteScardInfo)(index);
		return 0;
	}
	virtual int PrograssSetting(int index, int bar)
	{
		if(_PrograssSetting)
			return (*SCardIssueObject.*_PrograssSetting)(index, bar);
		return 0;
	}
	virtual int PrograssString(int index, CString str)
	{
		if(_PrograssSetting)
			return (*SCardIssueObject.*_PrograssString)(index, str);
		return 0;
	}
	virtual void IssueFunc(int index)
	{
		if(_IssueFunc)
			(*SCardIssueObject.*_IssueFunc)(index);
	}
	virtual BOOL IssueThreadFind()
	{
		if(_IssueThreadFind)
			return (*SCardIssueObject.*_IssueThreadFind)();
		return FALSE;
	}
	virtual void step(float _et=0)
	{
		if(_step)
			(*SCardIssueObject.*_step)(_et);
	}
	void SetClass(TClass* _classObject)
	{
		SCardIssueObject=_classObject;
	}
	TClass* GetClass()
	{
		return SCardIssueObject;
	}
	void SetCallfunc(void(TClass::*_func)(UINT))
	{
		_Callfunc=_func;
	}
	void SetTakeScardInfo(int(TClass::*_func)(vecSCard))
	{
		_TakeScardInfo=_func;
	}
	void SetDeleteScardInfo(int(TClass::*_func)(int))
	{
		_DeleteScardInfo=_func;
	}
	void SetPrograssSetting(int(TClass::*_func)(int, int))
	{
		_PrograssSetting=_func;
	}
	void SetPrograssString(int(TClass::*_func)(int, CString))
	{
		_PrograssString=_func;
	}
	void SetIssueFunc(void(TClass::*_func)(int))
	{
		_IssueFunc=_func;
	}
	void SetIssueThreadFind(BOOL(TClass::*_func)())
	{
		_IssueThreadFind=_func;
	}
	void Setstep(void(TClass::*_func)(float))
	{
		_step=_func;
	}
	void ReleaseClase()
	{
		if(SCardIssueObject)
		{
			delete SCardIssueObject; SCardIssueObject=NULL;
		}
	}
};
#endif//#ifndef __TEMPLATESCARDISSUE_H__