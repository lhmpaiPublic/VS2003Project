// Crypt.cpp: implementation of the CCrypt class.
//
//////////////////////////////////////////////////////////////////////

#include "StdAfx.h"
#include "Crypt.h"

#pragma comment(lib, "Advapi32.lib")

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CCrypt::CCrypt()
{
	m_hProv = NULL;
	m_hHash = NULL;
	m_hKey	= NULL;
}

CCrypt::~CCrypt()
{
	Destroy();
}

BOOL CCrypt::Init()
{
	HCRYPTPROV hProv;
	
	if (!::CryptAcquireContext(&hProv, NULL, MS_DEF_PROV, PROV_RSA_FULL, 0))
	{
		if (!::CryptAcquireContext(&hProv, NULL, MS_DEF_PROV, PROV_RSA_FULL, CRYPT_NEWKEYSET))
		{
			throw ::GetLastError();
		}
	}
	::CryptReleaseContext(hProv, 0);

	return TRUE;
}

BOOL CCrypt::Create(LPBYTE pHashData, DWORD dwHashDataLen)
{
	ASSERT(!m_hProv && !m_hHash && !m_hKey);

	try
	{
		Init();
		if (!::CryptAcquireContext(&m_hProv, NULL, NULL, PROV_RSA_FULL, 0))
			throw ::GetLastError();
		if (!::CryptCreateHash(m_hProv, CALG_MD5, NULL, 0, &m_hHash))
			throw ::GetLastError();
		if (!::CryptHashData(m_hHash, (LPBYTE)pHashData, dwHashDataLen, 0))
			throw ::GetLastError();
		if (!::CryptDeriveKey(m_hProv, CALG_RC4, m_hHash, CRYPT_EXPORTABLE, &m_hKey))
			throw ::GetLastError();
	}
	catch (DWORD dwError)
	{
		ErrorMessage(dwError);
		return FALSE;
	}

	return TRUE;
}

void CCrypt::Destroy()
{
	if (m_hKey)
		::CryptDestroyKey(m_hKey);
	if (m_hHash)
		::CryptDestroyHash(m_hHash);
	if (m_hProv)
		::CryptReleaseContext(m_hProv, 0);
	m_hProv = NULL;
	m_hHash = NULL;
	m_hKey	= NULL;
}

BOOL CCrypt::Encrypt(LPBYTE lpBuffer, DWORD& dwBufferLen, BOOL bFanal)
{
	ASSERT(m_hProv && m_hHash && m_hKey);

	try
	{
		if (!::CryptEncrypt(m_hKey, NULL, bFanal, 0, lpBuffer, &dwBufferLen, dwBufferLen))
			throw ::GetLastError();
	}
	catch (DWORD dwError)
	{
		ErrorMessage(dwError);
		return FALSE;
	}

	return TRUE;
}

BOOL CCrypt::Decrypt(LPBYTE lpBuffer, DWORD& dwBufferLen, BOOL bFanal)
{
	ASSERT(m_hProv && m_hHash && m_hKey);

	try
	{
		if (!::CryptDecrypt(m_hKey, NULL, bFanal, 0, (LPBYTE)lpBuffer, &dwBufferLen))
			throw GetLastError();
	}
	catch (DWORD dwError)
	{
		ErrorMessage(dwError);
		return FALSE;
	}

	return TRUE;
}

void CCrypt::ErrorMessage(DWORD dwError)
{
	LPVOID lpMsgBuf;
	::FormatMessage( 
		FORMAT_MESSAGE_ALLOCATE_BUFFER | 
		FORMAT_MESSAGE_FROM_SYSTEM | 
		FORMAT_MESSAGE_IGNORE_INSERTS,
		NULL,
		dwError,
		MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), // Default language
		(LPTSTR) &lpMsgBuf,
		0,
		NULL 
	);
	::MessageBox(NULL, (LPCTSTR)lpMsgBuf, "Error", MB_OK | MB_ICONINFORMATION);
	::LocalFree(lpMsgBuf);
}
