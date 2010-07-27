// IdPassChage.h: interface for the IdPassChage class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_IDPASSCHAGE_H__3A9A0B39_5B32_4800_BA27_AC5160A53D39__INCLUDED_)
#define AFX_IDPASSCHAGE_H__3A9A0B39_5B32_4800_BA27_AC5160A53D39__INCLUDED_

#include "PopAutoLoginDlg.h"	// Added by ClassView
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class IdPassChage  
{
public:
	CString IdPassKey(CString url, CString id, CString pass);
	CString encrypt(CString param);
	IdPassChage();
	virtual ~IdPassChage();

protected:
	CString m_key;
	CPopAutoLoginDlg m_AutoLogin;
};

#endif // !defined(AFX_IDPASSCHAGE_H__3A9A0B39_5B32_4800_BA27_AC5160A53D39__INCLUDED_)
