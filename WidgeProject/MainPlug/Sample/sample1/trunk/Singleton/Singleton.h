#ifndef __SINGLETON_H__
#define __SINGLETON_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

template<typename TClass>
class CDlgSingleton : public myTDlg
{
private:
	static TClass* m_pInstance;
	void (TClass::*_init)();
	void (TClass::*_Show)();
	void (TClass::*_Hide)();
	void (TClass::*_SetPos)();
	void (TClass::*_Callfunc)(UINT);
	void (TClass::*_step)(float _et);
public:
	//持失切
	  CDlgSingleton(void)
	  {
	  }
	  //社瑚切
	  virtual ~CDlgSingleton(void)
	  {
	  }
	  virtual void init()
	  {
		  if(_init)
			  (*m_pInstance.*_init)();
	  }
	  virtual void Show()
	  {
		  if(_Show)
			  (*m_pInstance.*_Show)();
	  }
	  virtual void Hide()
	  {
		  if(_Hide)
			  (*m_pInstance.*_Hide)();
	  }
	  virtual void SetPos()
	  {
		  if(_SetPos)
			  (*m_pInstance.*_SetPos)();
	  }
	  virtual void Callfunc(UINT callfunc)
	  {
		  if(_Callfunc)
			  (*m_pInstance.*_Callfunc)(callfunc);
	  }
	  virtual void step(float _et)
	  {
		  if(_step)
			  (*m_pInstance.*_step)(_et);
	  }
	  static TClass* getInstance(void)
	  {
		  if(TRUE==::IsBadReadPtr(m_pInstance,sizeof(TClass)))
			  m_pInstance = new TClass();
	  }
	  static void releaseInstance(void)
	  {
		  if(FALSE==::IsBadReadPtr(m_pInstance,sizeof(TClass)))
			  delete m_pInstance;
		  m_pInstance =  NULL;
	  }
	  void Setinit(void(TClass::*_func)())
	  {
		  _init=_func;
	  }
	  void SetShow(void(TClass::*_func)())
	  {
		  _Show=_func;
	  }
	  void SetHide(void(TClass::*_func)())
	  {
		  _Hide=_func;
	  }
	  void SetCallfunc(void(TClass::*_func)(UINT))
	  {
		  _Callfunc=_func;
	  }
	  void Setstep(void(TClass::*_func)(float))
	  {
		  _step=_func;
	  }
};
#endif//#ifndef __SINGLETON_H__
