
#include "stdAfx.h"

//持失切
CImageLoad::CImageLoad(void):
hbit(NULL)
{
}
//社瑚切
CImageLoad::~CImageLoad(void)
{
}
BOOL CImageLoad::ImageLoad(HMODULE hModule,UINT ResourceName, LPCTSTR ResourceType)
//=============================================================================
{
	BOOL bResult = FALSE;

	HGLOBAL		hGlobal = NULL;
	HRSRC		hSource = NULL;
	LPVOID		lpVoid  = NULL;
	int			nSize   = 0;
	hSource = FindResource(hModule, MAKEINTRESOURCE(ResourceName), ResourceType);
	if(hSource == NULL)
	{
		return(FALSE);
	}
	hGlobal = LoadResource(hModule, hSource);
	if(hGlobal == NULL)
	{
		return(FALSE);
	}
	lpVoid = LockResource(hGlobal);
	if(lpVoid == NULL)
	{
		return(FALSE);
	}
	nSize = (UINT)SizeofResource(hModule, hSource);
	IStream* pStream = NULL;
	if(CreateStreamOnHGlobal(NULL, TRUE,(LPSTREAM*)&pStream) == S_OK)
	{
		CImage Texture;
		ULONG ulWrite = 0;
		pStream->Write(lpVoid,nSize,&ulWrite);
		Texture.Load(pStream);
		hbit=(HBITMAP)Texture.Detach();
	}
	if(pStream)
	{
		pStream->Release();
	}
	UnlockResource(hGlobal); // 16Bit Windows Needs This
	FreeResource(hGlobal); // 16Bit Windows Needs This (32Bit - Automatic Release)
	return TRUE;
}
BOOL CImageLoad::ImagefileLoad(LPCTSTR filename)
//=============================================================================
{
	//MapDialogRect()
	IPicture *p;
	IStream * s;
	HGLOBAL hG;
	void *pp;
	FILE *fp;
	fp = _tfopen(filename,_T("rb"));
	if(!fp) return FALSE;
	fseek(fp, 0, SEEK_END);
	int fs = ftell(fp);
	fseek(fp,0, SEEK_SET);
	hG = GlobalAlloc(GPTR, fs);
	if(!hG)
	{
		fclose(fp); return FALSE;
	}
	pp=(void*)hG;
	fread(pp,1,fs,fp);
	fclose(fp);
	CreateStreamOnHGlobal(hG, false, &s);
	if(!s)
	{
		GlobalFree(hG); return FALSE;
	}

	OleLoadPicture(s,0,false, IID_IPicture, (void**)&p);
	if(!p)
	{
		s->Release(); GlobalFree(hG); return FALSE;
	}
	s->Release();	GlobalFree(hG);

	OLE_HANDLE hB=NULL;
	p->get_Handle(&hB);
	hbit = (HBITMAP)CopyImage((HANDLE)hB, IMAGE_BITMAP, 0,0, LR_COPYRETURNORG);
	p->Release();
	return TRUE;
}
void CImageLoad::Draw(HDC hdc,RECT rc)
{
	CImage Texture;
	HBITMAP	hbittemp;
	//BITMAP bm;
	//GetObject(hbit, sizeof(BITMAP),(LPSTR)&bm);
	hbittemp =(HBITMAP) CopyImage(hbit,IMAGE_BITMAP,rc.right-rc.left, rc.bottom-rc.top,LR_COPYRETURNORG);
	Texture.Attach(hbittemp);
	if(!Texture.IsNull())
	{
		//Texture.TransparentBlt(hdc,0,0,rc.right-rc.left, rc.bottom-rc.top,0,0,Texture.GetWidth(), Texture.GetHeight(),RGB(100,100,100));
		Texture.BitBlt(hdc,0,0,rc.right-rc.left, rc.bottom-rc.top,0,0,SRCCOPY);
	}
	Texture.Detach();
}