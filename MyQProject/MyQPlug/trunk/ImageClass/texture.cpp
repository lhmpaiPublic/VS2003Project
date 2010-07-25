//-------------------------------------------------------------------------------------------------
// TextureManagement
// Author...: Jay
// Date ....: August 2002
// Descr....: 
//
// History .: Aug,		20 2002 - Started
//			: March,	28 2003 - Extended..
//-------------------------------------------------------------------------------------------------
#include "stdafx.h"
#include "jpeg.h"
#pragma comment( lib, "jpg.lib")
//┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
//┃															  ┃
//┃DIRECTX TEXTURE CASHE										  ┃
//┃															  ┃
//┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
//┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
//┃//////////////////////////////////////////////////////////////////┃
//┃//////////////////////////////////////////////////////////////////┃
//┃//////////////////////////////////////////////////////////////////┃
//┃//////////////////////////////////////////////////////////////////┃
//┃//////////////////////////////////////////////////////////////////┃
//┃///////////////////      Picture	//////////////////////////////┃
//┃//////////////////////////////////////////////////////////////////┃
//┃//////////////////////////////////////////////////////////////////┃
//┃//////////////////////////////////////////////////////////////////┃
//┃//////////////////////////////////////////////////////////////////┃
//┃//////////////////////////////////////////////////////////////////┃
//┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
d2picture::d2picture(int m,int f) 
{ 
	buf=0; 
	ZeroMemory(name,256);
	sx=sy=bytespixel=size=0;
}

d2picture::~d2picture() 
{ 
	FreePicture(); 
};

int d2picture::CreatePicture32(int xd,int yd)
{
    int a;
    sx=xd; sy=yd; bytespixel=4;
	size=sx*sy*bytespixel;
    if ((buf=new unsigned char *[sy])!=0)
    {
		buf[0]=new unsigned char[sx*sy*bytespixel];
		if (!buf[0])	{	delete buf;		buf=0;		return 0;		}
        for( a=1;a<sy;a++ )		buf[a]=&buf[0][a*sx*bytespixel];
        return 1;
    }
    return 0;
}

int d2picture::CreatePicture24(int xd,int yd)
{
    int a;
    sx=xd; sy=yd; bytespixel=3;
	size=sx*sy*bytespixel;
    if ((buf=new unsigned char *[sy])!=0)
	{
		buf[0]=new unsigned char[sx*sy*bytespixel];
		if (!buf[0])	{	delete buf;		buf=0;		return 0;		}
		for( a=1;a<sy;a++ )		buf[a]=&buf[0][a*sx*bytespixel];
		return 1;
	}
	return 0;
}

void d2picture::FreePicture(void)
{
	if (buf)	{	delete buf[0];	delete buf;	}
	buf=0;
}

int d2picture::LoadPIC(char *file,bool bExp)
{
	char *c=strrchr(file,'.');
	if (c==0)		return 0;
	c++;
	int ret=0;
	if (!bExp)
	{
		if (!stricmp(c,"tga"))		ret=LoadTGA(file,bExp);
		if (!stricmp(c,"bmp"))		ret=LoadBMP(file,bExp);	
		if (!stricmp(c,"xtf"))		ret=LoadXTF(file);	
		if (!stricmp(c,"jpg"))		ret=LoadJPG(file,bExp);	
	}
	else
	{	
		if (!stricmp(c,"tga"))	{	ret=LoadXTF(file);		if (!ret)	ret=LoadTGA(file);		}
		if (!stricmp(c,"bmp"))	{	ret=LoadXTF(file);		if (!ret)	ret=LoadBMP(file);		}
		if (!stricmp(c,"xtf"))		ret=LoadXTF(file);
		if (!stricmp(c,"jpg"))		ret=LoadJPG(file);	
	}
	return ret;
}

int d2picture::LoadResource(WORD ID)
{
	HBITMAP hbm = (HBITMAP)LoadBitmap(GetModuleHandle(NULL), MAKEINTRESOURCE(ID));
	if (!hbm)		return 0;	
	//
	BITMAP bm;
	GetObject( hbm, sizeof(BITMAP), &bm );

	HWND hWnd  = NULL;
	HDC  hDC   = NULL;
	HDC  memDC = NULL;
	// Get the Desktop handle
	if((hWnd = GetDesktopWindow()) == NULL) return 0;
	// Get the DC of the screen
	if((hDC = GetDC(hWnd)) == NULL) return 0;
	// Create a compatible memory DC
	if((memDC = CreateCompatibleDC(hDC)) == NULL)	{	ReleaseDC(hWnd, hDC);	return 0;	}
	// Create and fill the structure containing the information about the DIBitmap
	BITMAPINFO bInfo;
	memset(&bInfo, 0, sizeof(BITMAPINFO));
	bInfo.bmiHeader.biSize        = sizeof(BITMAPINFOHEADER);
	bInfo.bmiHeader.biWidth       = bm.bmWidth;
	bInfo.bmiHeader.biHeight      = bm.bmHeight;
	bInfo.bmiHeader.biPlanes      = 1;
	bInfo.bmiHeader.biBitCount    = 24;
	bInfo.bmiHeader.biCompression = BI_RGB;
	// The DIBSurface bits values (to create the texture)
	BYTE *pBits;
	// The Handle to the DIB surface
	HBITMAP dibSurface;
	// Create a DIBSurface
	if((dibSurface=CreateDIBSection(memDC,&bInfo,DIB_RGB_COLORS,(VOID **)&pBits, NULL, 0))==NULL)	{	ReleaseDC(hWnd, hDC);	DeleteObject(memDC);	return 0;	}
	// Bind it to the newly created memDC
	HBITMAP oldBitmap = (HBITMAP)SelectObject(memDC, dibSurface);
	
	//카피할 원본의 DC를 얻는다.
	HDC hdcBitmap = CreateCompatibleDC( NULL );
    if(hdcBitmap==NULL)	{	SelectObject(memDC, oldBitmap);		DeleteObject(dibSurface);	DeleteDC(memDC);    DeleteDC(hdcBitmap );	ReleaseDC(hWnd, hDC);	return 0;	}
	SelectObject( hdcBitmap, hbm );

	//memDC에 카피를 한다.
	BitBlt(memDC,0,0,bm.bmWidth,bm.bmHeight,hdcBitmap ,0,0,SRCCOPY);

	FreePicture();
	sx = bm.bmWidth;
	sy = bm.bmHeight;
	CreatePicture24(sx,sy);
	memcpy(buf[0],pBits,size);
	//r과 b가 바뀌었다.
	int x_pos1,y,p;
	unsigned char flag;
	for( y=0;y<sy;y++ )
	{
		for(p=0; p<sx; p++)
		{
			x_pos1=p*bytespixel;
			flag=buf[y][x_pos1+2];
			buf[y][x_pos1+2]=buf[y][x_pos1];
			buf[y][x_pos1]=flag;
		}
	}
	//뒤집힌 비트맵을 바로 저장한다.
	unsigned char *line=new unsigned char[bytespixel*sx];
	for(int i=0;i<sy/2;i++ )
	{
		memcpy(line,buf[i],bytespixel*sx);
		memcpy(buf[i],buf[sy-i-1],bytespixel*sx);
		memcpy(buf[sy-i-1],line,bytespixel*sx);
	}
	delete line;
	//CleanUP the ressources used!
	SelectObject(memDC, oldBitmap);
	DeleteObject(dibSurface);
	DeleteDC(memDC);
    DeleteDC(hdcBitmap );
	ReleaseDC(hWnd, hDC);
	SaveXTF("a.xtf");
	return 1;
}
int d2picture::LoadBITMAP(HBITMAP hbm)
{
	if (!hbm)		return 0;	
	//
	BITMAP bm;
	GetObject(hbm, sizeof(BITMAP), &bm );

	HDC hDC   = NULL;
	HDC  memDC = NULL;
	HWND hWnd=NULL;
	// Get the Desktop handle
	if((hWnd = GetDesktopWindow()) == NULL) return 0;
	// Get the DC of the screen
	if((hDC = GetDC(hWnd)) == NULL) return 0;
	// Create a compatible memory DC
	if((memDC = CreateCompatibleDC(hDC)) == NULL)	{	ReleaseDC(hWnd, hDC);	return 0;	}
	// Create and fill the structure containing the information about the DIBitmap
	BITMAPINFO bInfo;
	memset(&bInfo, 0, sizeof(BITMAPINFO));
	bInfo.bmiHeader.biSize        = sizeof(BITMAPINFOHEADER);
	bInfo.bmiHeader.biWidth       = bm.bmWidth;
	bInfo.bmiHeader.biHeight      = bm.bmHeight;
	bInfo.bmiHeader.biPlanes      = 1;
	bInfo.bmiHeader.biBitCount    = 24;
	bInfo.bmiHeader.biCompression = BI_RGB;
	// The DIBSurface bits values (to create the texture)
	BYTE *pBits;
	// The Handle to the DIB surface
	HBITMAP dibSurface;
	// Create a DIBSurface
	if((dibSurface=CreateDIBSection(memDC,&bInfo,DIB_RGB_COLORS,(VOID **)&pBits, NULL, 0))==NULL)	{	ReleaseDC(hWnd, hDC);	DeleteObject(memDC);	return 0;	}
	// Bind it to the newly created memDC
	HBITMAP oldBitmap = (HBITMAP)SelectObject(memDC, dibSurface);
	
	//카피할 원본의 DC를 얻는다.
	HDC hdcBitmap = CreateCompatibleDC( NULL );
    if(hdcBitmap==NULL)	{	SelectObject(memDC, oldBitmap);		DeleteObject(dibSurface);	DeleteDC(memDC);    DeleteDC(hdcBitmap );	ReleaseDC(hWnd, hDC);	return 0;	}
	SelectObject( hdcBitmap, hbm );

	//memDC에 카피를 한다.
	BitBlt(memDC,0,0,bm.bmWidth,bm.bmHeight,hdcBitmap ,0,0,SRCCOPY);
	FreePicture();
	sx = bm.bmWidth;
	sy = bm.bmHeight;
	CreatePicture24(sx,sy);
	memcpy(buf[0],pBits,size);
	//r과 b가 바뀌었다.
	int x_pos1,y,p;
	unsigned char flag;
	for( y=0;y<sy;y++ )
	{
		for(p=0; p<sx; p++)
		{
			x_pos1=p*bytespixel;
			flag=buf[y][x_pos1+2];
			buf[y][x_pos1+2]=buf[y][x_pos1];
			buf[y][x_pos1]=flag;
		}
	}
	//뒤집힌 비트맵을 바로 저장한다.
	unsigned char *line=new unsigned char[bytespixel*sx];
	for(int i=0;i<sy/2;i++ )
	{
		memcpy(line,buf[i],bytespixel*sx);
		memcpy(buf[i],buf[sy-i-1],bytespixel*sx);
		memcpy(buf[sy-i-1],line,bytespixel*sx);
	}
	delete line;

	//CleanUP the ressources used!
	SelectObject(memDC, oldBitmap);
	DeleteObject(dibSurface);
	DeleteDC(memDC);
    DeleteDC(hdcBitmap );
	ReleaseDC(hWnd, hDC);

	return 1;
}

int d2picture::LoadXTF(char *file)
{
	FreePicture();
	FILE *fp;
	char fname[256];	ZeroMemory(fname,256);
	strcpy(fname,file);
	//sprintf(fname,"%s",file);
	strcpy(strrchr(fname,'.'),".xtf");
	if(!(fp=fopen(fname,"rb")))		return 0;
	fread(&sx,sizeof(short),1,fp);
	fread(&sy,sizeof(short),1,fp);
	fread(&bytespixel,sizeof(short),1,fp);
	fread(&size,sizeof(short),1,fp);
	if (bytespixel==3)		{	CreatePicture24(sx,sy);		}
	else					{	CreatePicture32(sx,sy);		}
	fread(buf[0],sizeof(char),size,fp);
	fclose(fp);

	//char fname[100];
	strcpy(fname,file);
	strcpy(strrchr(fname,'.'),".bmp");
	SaveBMP(fname);
	return 1;
}

int d2picture::SaveXTF(char *file)
{
	FILE *fp;
	char fname[100];
	strcpy(fname,file);
	strcpy(strrchr(fname,'.'),".xtf");
	if ((fp=fopen(fname,"wb"))!=0)
	{
		//헤더
		fwrite(&sx,sizeof(short),1,fp);
		fwrite(&sy,sizeof(short),1,fp);
		fwrite(&bytespixel,sizeof(short),1,fp);
		fwrite(&size,sizeof(short),1,fp);
		//for (int i=0; i<sy; i++)	fwrite(buf[i],sizeof(char),sx*bytespixel,fp);
		fwrite(buf[0],sizeof(char),size,fp);
		fclose(fp);
	}
	return 1;	
}

int d2picture::LoadTGA(char *file,bool bExp)
{
	FILE *fp;
	int x_pos1, x_pos2, y, i, p, cursize;
	unsigned char flag, TGA_INI[18], pixel_order;
	FreePicture();

	sx=sy=0;
	if(!(fp=fopen(file,"rb")))		return 0;
	fread((char *)&TGA_INI[0], 18,1,fp);
	if(!((TGA_INI[16]==24 || TGA_INI[16]==32) && (TGA_INI[2]==2 || TGA_INI[2]==10)))		return 0;
	sx=*((unsigned short *)&TGA_INI[12]);
	sy=*((unsigned short *)&TGA_INI[14]);
	if(TGA_INI[16]==24)	{	CreatePicture24(sx,sy);		}
	else				{	CreatePicture32(sx,sy);		}

	pixel_order=TGA_INI[17]&0x30;
	if(TGA_INI[2]==2)	fread(buf[0], size,1,fp);
	else
	{
		unsigned char *p=buf[0], *q, c;

		cursize=0;
		while(cursize<sx*sy)
		{
			fread(&c, 1,1,fp);
			if(!(c&0x80))
			{
				c++;
				fread(p, c*bytespixel,1,fp);
				p+=c*bytespixel;
			}
			else
			{
				c=(c&0x7f)+1;
				fread(p, bytespixel,1,fp);
				q=p;
				for(i=1; i<c; i++)
				{
					q+=bytespixel;
					q[0]=p[0];
					q[1]=p[1];
					q[2]=p[2];
				}
				p=q;
				p+=bytespixel;
			}
			cursize+=c;
		}
	}
	if (pixel_order==0x00 || pixel_order==0x10)
	{
		unsigned char *line=new unsigned char[bytespixel*sx];
		for( i=0;i<sy/2;i++ )
		{
			memcpy(line,buf[i],bytespixel*sx);
			memcpy(buf[i],buf[sy-i-1],bytespixel*sx);
			memcpy(buf[sy-i-1],line,bytespixel*sx);
		}
		delete line;
	}
	for( y=0;y<sy;y++ )
	{
		for(p=0; p<sx; p++)
		{
			x_pos1=p*bytespixel;
			flag=buf[y][x_pos1+2];
			buf[y][x_pos1+2]=buf[y][x_pos1];
			buf[y][x_pos1]=flag;
		}
		if(pixel_order==0x10 || pixel_order==0x30)
			for(p=0; p<sx/2; p++)
			{
				x_pos1=p*bytespixel;
				x_pos2=(sx-1-p)*bytespixel;
				for(i=0; i<bytespixel; i++)
				{
					flag=buf[y][x_pos2+i];
					buf[y][x_pos2+i]=buf[y][x_pos1+i];
					buf[y][x_pos1+i]=flag;
				}
			}
	}
	fclose(fp);

	if (bExp)	SaveXTF(file);
	
	return 1;
}

int d2picture::LoadJPG(char *file,bool bExp)
{
	FreePicture();
	JPEGDATA data;	memset(&data,0,sizeof(JPEGDATA));
	FILE *fp;		if(!(fp=fopen(file,"rb")))		return 0;
	data.input_file=fp;
	JpegInfo(&data);
	fclose(fp);
	if (data.components==3)
	{
		CreatePicture24(data.width,data.height);
		fp=fopen(file,"rb");
		data.ptr             = buf[0];
		data.input_file      = fp;
		data.hWnd            = 0;
		data.ProgressMsg     = 0;
		JpegRead(&data);
		fclose(fp);

		if (bExp)				SaveXTF(file);
		if (data.status==0)		return 1;
	}
	return 0;
}

int d2picture::SaveJPG(char *file)
{
	JPEGDATA data;	memset(&data,0,sizeof(JPEGDATA));
	FILE *fp;	fp=fopen(file,"wb");
	if (fp)
	{
		data.components		= 3;
		data.width			= sx;
		data.height			= sy;
		data.ptr			= buf[0];
		data.output_file    = fp;
		data.hWnd           = 0;
		data.ProgressMsg    = 0;
		data.quality		= 75;
		data.smoothingfactor= 0;
		JpegWrite(&data);
		fclose(fp);
	}
	return 0;
}

int d2picture::LoadBMP(char *file,bool bExp)
{
	FILE *fp;
	FreePicture();
	sx=sy=0;
	if(!(fp=fopen(file,"rb")))		return 0;

	BITMAPFILEHEADER BMFileHeader;
	BITMAPINFOHEADER BMInfoHeader;
	fread(&BMFileHeader, sizeof(BITMAPFILEHEADER), 1, fp);
	if (BMFileHeader.bfType != 0x4D42 )		
	{	fclose(fp);		return NULL;	}

	fread(&BMInfoHeader, sizeof(BITMAPINFOHEADER), 1, fp);
	if (BMInfoHeader.biBitCount != 24 || BMInfoHeader.biCompression != BI_RGB)
	{	fclose(fp);		return NULL;	}

	sx = BMInfoHeader.biWidth;
	sy = BMInfoHeader.biHeight;

	CreatePicture24(sx,sy);	
	fread(buf[0], size, 1, fp);
	fclose(fp);
	//r과 b가 바뀌었다.
	int x_pos1,y,p;
	unsigned char flag;
	for( y=0;y<sy;y++ )
	{
		for(p=0; p<sx; p++)
		{
			x_pos1=p*bytespixel;
			flag=buf[y][x_pos1+2];
			buf[y][x_pos1+2]=buf[y][x_pos1];
			buf[y][x_pos1]=flag;
		}
	}
	//비트맵은 뒤집혀있기때문에 바꿔줘야한다.
	unsigned char *line=new unsigned char[bytespixel*sx];
	for(int i=0;i<sy/2;i++ )
	{
		memcpy(line,buf[i],bytespixel*sx);
		memcpy(buf[i],buf[sy-i-1],bytespixel*sx);
		memcpy(buf[sy-i-1],line,bytespixel*sx);
	}
	delete line;
	//xtf포맷으로 바꿔저장한다.
	if (bExp)	SaveXTF(file);
	return 1;
}

int d2picture::SaveTGA(char *file)
{
    FILE *fp;
    int a,b;
    unsigned char TGA_INI[18];
    unsigned char *picline;

    picline=new unsigned char[sx*bytespixel];
    if (!picline)       return 0;

	if ((fp=fopen(file,"wb"))!=0)
	{
		memset(&TGA_INI[0],0,18);
		TGA_INI[12]=(unsigned char)(sx%256);
		TGA_INI[13]=(unsigned char)(sx/256);
		TGA_INI[14]=(unsigned char)(sy%256);
		TGA_INI[15]=(unsigned char)(sy/256);
		TGA_INI[2]=2;
		TGA_INI[16]=(unsigned char)(8*bytespixel);
		fwrite((char *)&TGA_INI[0],18,1,fp);
		for( a=sy-1;a>=0;a-- )
		{
			 for( b=0;b<sx;b++ )
			 {
					picline[b*bytespixel]=buf[a][b*bytespixel+2];
					picline[b*bytespixel+1]=buf[a][b*bytespixel+1];
					picline[b*bytespixel+2]=buf[a][b*bytespixel];
					if (bytespixel==4)
						picline[b*bytespixel+3]=buf[a][b*bytespixel+3];
			 }
			 if (fwrite((char *)picline,sx,bytespixel,fp)!=(unsigned)bytespixel)
			 {
				  fclose(fp);
				  delete picline;
				  return 0;
			 }
		}
		fclose(fp);
	}
	delete picline;
    return 1;
}

int d2picture::SaveBMP(char *file)
{
	BITMAPINFO bInfo;
	memset(&bInfo, 0, sizeof(BITMAPINFO));
	bInfo.bmiHeader.biSize        = sizeof(BITMAPINFOHEADER);
	bInfo.bmiHeader.biWidth       = sx;
	bInfo.bmiHeader.biHeight      = sy;
	bInfo.bmiHeader.biPlanes      = 1;
	bInfo.bmiHeader.biBitCount    = 24;
	bInfo.bmiHeader.biCompression = BI_RGB;
	//임시로 할당하고..r과 b를 바꿔 저장한다.
	unsigned char **bits=new unsigned char *[sy];
	bits[0]=new unsigned char[sx*sy*3+7];
    for (int a=1;a<sy;a++)	bits[a]=&bits[0][a*sx*3];

	int x_pos1,x_pos2,y,p;
	for( y=0;y<sy;y++ )
	{
		for(p=0; p<sx; p++)
		{
			x_pos1=p*bytespixel;
			x_pos2=p*3;
			bits[y][x_pos2+2]=buf[y][x_pos1+0];
			bits[y][x_pos2+1]=buf[y][x_pos1+1];
			bits[y][x_pos2+0]=buf[y][x_pos1+2];
		}
	}
	//뒤집힌 비트맵을 바로 저장한다.
	unsigned char *line=new unsigned char[3*sx];
	for(int i=0;i<sy/2;i++ )
	{
		memcpy(line,bits[i],3*sx);
		memcpy(bits[i],bits[sy-i-1],3*sx);
		memcpy(bits[sy-i-1],line,3*sx);
	}
	delete line;
	//
	FILE             *fp;          /* Open file pointer */
	unsigned int     wsize,infosize, bitsize;      
	BITMAPFILEHEADER header;       /* File header */
	/* Try opening the file; use "wb" mode to write this *binary* file. */
	if ((fp = fopen(file, "wb")) == NULL)		return -1;
	/* Figure out the bitmap wsize */
	if (bInfo.bmiHeader.biSizeImage == 0)	bitsize = (bInfo.bmiHeader.biWidth *  bInfo.bmiHeader.biBitCount + 7) / 8 * abs(bInfo.bmiHeader.biHeight);
	else									bitsize = bInfo.bmiHeader.biSizeImage;
	/* Figure out the header wsize */
	infosize = sizeof(BITMAPINFOHEADER);
	wsize = sizeof(BITMAPFILEHEADER) + infosize + bitsize;
	/* Write the file header, bitmap information, and bitmap pixel data... */
	header.bfType      = 'MB'; /* Non-portable... sigh */
	header.bfSize      = wsize;
	header.bfReserved1 = 0;
	header.bfReserved2 = 0;
	header.bfOffBits   = sizeof(BITMAPFILEHEADER) + infosize;
	if (fwrite(&header, 1, sizeof(BITMAPFILEHEADER), fp) < sizeof(BITMAPFILEHEADER))	{	fclose(fp);		return 0;	}
	if (fwrite(&bInfo, 1, infosize, fp) < infosize)										{	fclose(fp);		return 0;	}
	if (fwrite(bits[0], 1, bitsize, fp) < bitsize)										{	fclose(fp);		return 0;	}
	/* OK, everything went fine - return... */
	fclose(fp);
	//
	delete bits[0];	delete bits;
	//
	return 1;
}
/*
void d2picture::ScreenShot(LPDIRECT3DDEVICE9 dvo)
{
	//-----------------------------------------
	LPDIRECT3DSURFACE9	pBackSurface;
	D3DLOCKED_RECT BackRect;
	D3DSURFACE_DESC	desc;
	if(FAILED(dvo->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,&pBackSurface)))	return ;
	if(FAILED(pBackSurface->GetDesc(&desc)))									return ;
	if(FAILED(pBackSurface->LockRect(&BackRect,NULL,D3DLOCK_READONLY)))			return ;
	//-----------------------------------------
	//Strat Lock (BackRect하고 desc를 쓴다.)
		CreatePicture24(desc.Width,desc.Height);
		int sbit=2;
		if(desc.Format==D3DFMT_A8R8G8B8||desc.Format==D3DFMT_X8R8G8B8)	sbit=4;
			//----------------------------------------------
			// 
			BYTE*	img = new BYTE[sx*sbit];
			BYTE*	pBuf =  (BYTE*)BackRect.pBits;
			int		pitch= BackRect.Pitch;
			//
			for(int i=0,k=0; i<sy ;i++,k++)
			{
				if (sbit==4)//화면이 32비트 화면 일때
				{
					int index = i*pitch;
					memcpy(img, (pBuf+index), sizeof(DWORD)*sx);
					BYTE *img2=img;
					for(int j=0; j<sx ;j++)
					{
						int pos=j*3;
						buf[i][pos+0] = img2[j*sbit+2];
						buf[i][pos+1] = img2[j*sbit+1];
						buf[i][pos+2] = img2[j*sbit+0];
					}
				}
				else if (sbit==2)//화면이 16비트 화면일때
				{
					int index = i*pitch;
					memcpy(img, (pBuf+index), sizeof(WORD)*sx);
					WORD *img2=(WORD*)img;
					for(int j=0; j<sx ;j++)
					{
						int pos=j*3;
						buf[i][pos+0] = char(((img2[j]>>11)&0x1f)<<3);
						buf[i][pos+1] = char(((img2[j]>>5)&0x3f)<<2);
						buf[i][pos+2] = char((img2[j]&0x1f)<<3);
					}
				}
			}
			delete[] img;
			//
			//-----------------------------------------
	//Finish Lock
	//----------------------------------------
	pBackSurface->UnlockRect();
	pBackSurface->Release();
}*/

void d2picture::texsum(d2picture* dd)
{
	 int a,b;
	if(dd->bytespixel==3)	{	CreatePicture24(dd->sx,dd->sy);		}
	else					{	CreatePicture32(dd->sx,dd->sy);		}

	for( a=sy-1;a>=0;a-- )
		{
			 for( b=0;b<sx;b++ )
			 {
					buf[a][b*bytespixel]=dd->buf[a][b*dd->bytespixel];
					buf[a][b*bytespixel+1]=dd->buf[a][b*dd->bytespixel+1];
					buf[a][b*bytespixel+2]=dd->buf[a][b*dd->bytespixel+2];
					if (dd->bytespixel==4)
						buf[a][b*bytespixel+3]=dd->buf[a][b*dd->bytespixel+3];
			 }
		}
}

void d2picture::texsum_ud(d2picture* dd)
{
	int a,b;
	for( a=sy-1;a>=0;a-- )
	{
		for( b=0;b<sx;b++ )
		{
			if(dd->bytespixel==4&&dd->buf[a][b*dd->bytespixel+3])
			{
				buf[a][b*bytespixel]=dd->buf[a][b*dd->bytespixel];
				buf[a][b*bytespixel+1]=dd->buf[a][b*dd->bytespixel+1];
				buf[a][b*bytespixel+2]=dd->buf[a][b*dd->bytespixel+2];
				if (dd->bytespixel==4)
					buf[a][b*bytespixel+3]=dd->buf[a][b*dd->bytespixel+3];
			}
			else if(dd->bytespixel==3&&!((dd->buf[a][b*dd->bytespixel]==255)&&(dd->buf[a][b*dd->bytespixel+1]==255)&&(dd->buf[a][b*dd->bytespixel+2]==255)))
			{
				buf[a][b*bytespixel]=dd->buf[a][b*dd->bytespixel];
				buf[a][b*bytespixel+1]=dd->buf[a][b*dd->bytespixel+1];
				buf[a][b*bytespixel+2]=dd->buf[a][b*dd->bytespixel+2];
			}
		}
	}

}
/*
LPDIRECT3DTEXTURE9 d2picture::createtexture(IDirect3DDevice9* dvo,COLORREF sAlpha)
{
	LPDIRECT3DTEXTURE9	ptex=NULL;
	D3DSURFACE_DESC		sd;
	D3DLOCKED_RECT		lr;
	if(!dvo) return (0);
	if(!buf) return (0);
	DWORD	dwNumMip=1;
	if (bytespixel==4)	{dvo->CreateTexture(sx,sy,dwNumMip,0,D3DFMT_A8R8G8B8,D3DPOOL_MANAGED,&ptex,0);	}
	else				{ 
	/*	D3DXCreateTextureFromFileEx(dvo, NULL,
			sx, sy, dwNumMip, 0,
			D3DFMT_X8R8G8B8, D3DPOOL_MANAGED,
			D3DX_FILTER_TRIANGLE|D3DX_FILTER_MIRROR,
			D3DX_FILTER_TRIANGLE|D3DX_FILTER_MIRROR,
			D3DCOLOR_XRGB(255, 255, 255), NULL,
			NULL, &ptex);
	}*//*
		dvo->CreateTexture(sx,sy,dwNumMip,0,D3DFMT_A8R8G8B8,D3DPOOL_MANAGED,&ptex,0);	}

	int				    bpp=bytespixel;
	unsigned char	   *buff=buf[0];
	LPDIRECT3DSURFACE9  psurf;
	for (DWORD i=0,j=1; i<dwNumMip; i++,j*=2)
	{
		if(!ptex) return(0);
		ptex->GetSurfaceLevel(i,&psurf);
		psurf->GetDesc(&sd);
		ptex->LockRect(i,&lr,NULL,0);
		//log("sd.Width:%d",sd.Width);
		DWORD lPitch = 4*sd.Width;
		BYTE* pBytes = (BYTE*)lr.pBits;
		for(DWORD y=0; y<sd.Height; y++)
		{
			BYTE*  pDstData8 = (BYTE*)pBytes;
			for( DWORD x=0; x<sd.Width; x++ )
			{
					pDstData8[x*4+0]=(BYTE)buff[(y*j*sd.Width+x)*j*bpp +2];	//B	
					pDstData8[x*4+1]=(BYTE)buff[(y*j*sd.Width+x)*j*bpp +1];	//G
					pDstData8[x*4+2]=(BYTE)buff[(y*j*sd.Width+x)*j*bpp +0];	//R
					if (bpp==4)	pDstData8[x*4+3]=(BYTE)buff[(y*j*sd.Width+x)*j*bpp +3];	//A
					else
					{
						if(((pDstData8[x*4+0]==GetRValue(sAlpha))&&(pDstData8[x*4+1]==GetGValue(sAlpha))&&(pDstData8[x*4+2]==GetBValue(sAlpha))))
						{
							pDstData8[x*4+3]=0;	//X
						}
						else
						{
							pDstData8[x*4+3]=255;	//X
						}
					}
			}
			pBytes += lPitch;
		}
		//
		ptex->UnlockRect(i);
		psurf->Release();
	}
	return ptex;
}
*/