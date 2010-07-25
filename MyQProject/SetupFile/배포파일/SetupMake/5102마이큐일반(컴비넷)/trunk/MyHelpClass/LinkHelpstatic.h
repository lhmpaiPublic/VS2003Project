
#ifndef __LINKHELPSTATIC_H__
#define __LINKHELPSTATIC_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  _LINK  CLinkHelpstatic
class CLinkHelpstatic
{
public:
	//持失切
	CLinkHelpstatic(void);
	//社瑚切
	~CLinkHelpstatic(void);
	static int shellexelink(CString linkstring,BOOL bPost,CString postdata);
	static BOOL MyPostUrl(CString sUrl,CString hidedata);
	static HRESULT GetPostData(LPVARIANT pvPostData,CString postdata);
	//static CString idandpass_encode(CString mUserid,CString mPass);
};
#endif// __LINKHELPSTATIC_H__
