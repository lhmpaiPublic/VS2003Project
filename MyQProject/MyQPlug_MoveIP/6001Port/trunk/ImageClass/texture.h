//-----------------------------------------------------------------------------
//
// XGTex.h
//
//-----------------------------------------------------------------------------

#define USE_DX

//-------------------------------------------------------------------------------------------------
// TextureManagement
// Author...: Jay
// Date ....: August 2002
// Descr....: 
//
// History .: Aug, 20 2002 - Started
//-------------------------------------------------------------------------------------------------
/* ARB_multitexture command function pointers */

//#define MAX_TEXTURE_UNITS 4
//#define MAX_PICTURES 1024

#ifndef __D2PICTURE_H__
#define __D2PICTURE_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class d2picture
{
public:
	d2picture(int =1,int =1);
	virtual ~d2picture();

	int  LoadXTF(char *file);
	int  SaveXTF(char *file);
	int	 SaveTGA(char *file);
	int	 SaveBMP(char *file);
	//
	int  LoadTGA(char *file,bool bExp=false);
	int	 LoadBMP(char *file,bool bExp=false);
	int	 LoadResource(WORD );
	//jpg
	int  LoadJPG(char *file,bool bExp=false);
	int  SaveJPG(char *file);

	int  LoadPIC(char *file,bool bExp=false);

	int  CreatePicture32(int xd,int yd);
	int  CreatePicture24(int xd,int yd);
	void FreePicture(void);

	void texsum(d2picture* dd);
	void texsum_ud(d2picture* dd);
	void texsum_bm(d2picture* dd);
	int LoadBITMAP(HBITMAP _bm);
//	void ScreenShot(LPDIRECT3DDEVICE9 );
//	LPDIRECT3DTEXTURE9 createtexture(IDirect3DDevice9* dvo,COLORREF sAlpha=RGB(255,0, 255));

public:
	char	name[256];
	int		sx,sy,bytespixel,size;
	unsigned char **buf;
};
#endif //__D2PICTURE_H__
