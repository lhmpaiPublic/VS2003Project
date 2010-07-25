// Crypt.h: interface for the CCrypt class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SEEDMANAGER_H__2EBFE763_50A2_44BD_B3B3_4D8A5E0F9F82__INCLUDED_)
#define AFX_SEEDMANAGER_H__2EBFE763_50A2_44BD_B3B3_4D8A5E0F9F82__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CSeedManager
{
public:
	CSeedManager();
	virtual ~CSeedManager();
	CString PinDeCrypt(BYTE* userkey,CString pin);
};

#endif // !defined(AFX_SEEDMANAGER_H__2EBFE763_50A2_44BD_B3B3_4D8A5E0F9F82__INCLUDED_)
