
#ifndef __JPEG_H__
#define __JPEG_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ---------------------
// File ....: jpg.h
// ---------------------

typedef struct _jpegdata 
{
	unsigned char *ptr;
	int    width;
	int    height;
	FILE  *output_file;
	FILE  *input_file;
	int    aritcoding;
	int    CCIR601sampling;
	int    smoothingfactor;
	int    quality;
	HWND   hWnd;
	int    ProgressMsg;
	int    status;
	int    components;
} JPEGDATA;

void JpegWrite( JPEGDATA *data );
void JpegInfo(  JPEGDATA *data );
void JpegRead(  JPEGDATA *data );


#endif// __JPEG_H__
