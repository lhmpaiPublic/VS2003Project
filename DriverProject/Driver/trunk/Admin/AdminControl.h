
#ifndef __ADMINCONTROL_H__
#define __ADMINCONTROL_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  _ADMIN  CAdminControl
class CAdminControl
{
public:
	//持失切
	CAdminControl(void);
	//社瑚切
	~CAdminControl(void);
	static void AdminPowerUp();
	static BOOL AddAceToWindowStation(HWINSTA hwinsta, PSID psid);
	static BOOL AddAceToDesktop(HDESK hdesk, PSID psid);
	static BOOL GetLogonSID (HANDLE hToken, PSID *ppsid); 
	static VOID FreeLogonSID (PSID *ppsid);
	static BOOL StartInteractiveClientProcess (LPTSTR lpCommandLine);
	//
	static BOOL ChangeFileSecurity(const char* path);
	static BOOL AddToACL(PACL pACL, const char* AccountName);
};
#endif// __ADMINCONTROL_H__
