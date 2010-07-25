
#include "stdAfx.h"
#include <atlstr.h>

//--------------------------------------------------------------
//|
//|전역변수
//|
//---------------------------------------------------------------

//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CTextFileLoader::CTextFileLoader(void)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CTextFileLoader::~CTextFileLoader(void)
{
}
//--------------------------------------------------------------
//|
//|CSV 오픈
//|
//---------------------------------------------------------------
LPSTR** CTextFileLoader::openCsv(LPSTR name,int& row,int& col)
{
	int i,j=1,k=0;
	LPSTR **List;
	row=0,col=0;
	FILE *fp=fopen(name,"rb");
	if (fp==NULL)	{	return NULL;	}
	row=1,col=1;
	fseek(fp,0,SEEK_END);
	int FileMaxSize=ftell(fp);
	//row(세로 라인)가 몇개..  
	fseek(fp,0,SEEK_SET);
	while(1)
	{
		char string[800];
		fgets(string,800,fp);
		if (ftell(fp)>=FileMaxSize)	break;
		row++;
	}
	//MBox(Str("row:%d",row));
	//col(가로)의 갯수를 알아내는 것.(라인에 몇개?)
	fseek(fp,0,SEEK_SET);
	for (i=0; i<row; i++)
	{	
		j=1;
		while(1)
		{
			char ch=fgetc(fp);	
			if (ch==',' )	j++;	
			if (ch==0x0d || ch==EOF)	break;
		}
		if (j>col)		col=j;
	}
	//
	fseek(fp,0,SEEK_SET);
	List=(LPSTR**)new LPSTR[row];

	for (i=0; i<row; i++)
	{
		List[i]=(LPSTR*)new LPSTR[col];
		for (j=0; j<col; j++)
		{
			char ch,string[100];
			k=0;
			while(1)
			{
				ch=fgetc(fp);
				if (ch==',' || ch==0x0d || ch==EOF )	{	string[k]=NULL;		break;		}
				string[k]=ch;
				k++;
			}
			List[i][j]=new char[k+1];
			List[i][j][0]='\0';
			strcpy(List[i][j],string);
			if (ch==0x0d)
			{
				ch=fgetc(fp);//0x0a를 버린다.
				/*행의 열이 col과 같지 않으면   */ 
				if (j!=col-1)	
				{
					for (k=j+1; k<col; k++)
					{
						List[i][k]=(LPSTR)new char[1];
						List[i][k][0]=NULL;
					}
					break;
				}
			}
		}
	}
	fclose(fp);
	return List;
}
//--------------------------------------------------------------
//|
//|CSV 닫기
//|
//---------------------------------------------------------------
void CTextFileLoader::closeCsv(LPSTR** csv,int& row,int& col)
{
	for (int i=0; i<row; i++)
		for (int j=0; j<col; j++)	delete[] csv[i][j];
	for (i=0; i<row; i++)		delete csv[i];
	delete[] csv;
}

void CTextFileLoader::LoadResourceText(HINSTANCE hInst,DWORD rid, CString* str) 
{
	// TODO: Add your control notification handler code here
	HRSRC hResource = FindResource(hInst, MAKEINTRESOURCE(rid), TEXT("TEXT"));
	if (hResource) 
	{
		DWORD   resSize = SizeofResource(hInst, hResource);
		HGLOBAL hGlobal = LoadResource(hInst, hResource);
		LPVOID  pData   = LockResource(hGlobal);
		HGLOBAL hBuffer = GlobalAlloc(GMEM_MOVEABLE, resSize);
		LPVOID  pBuffer = GlobalLock(hBuffer);
		CopyMemory(pBuffer,pData,resSize);
		GlobalUnlock(hBuffer);
		GlobalUnlock(hGlobal);
		FreeResource(hGlobal);
		char* p = (*str).GetBuffer(resSize);
		memcpy(p,pBuffer,resSize);
		(*str).ReleaseBuffer(resSize);
		GlobalFree(hBuffer);
	}	
}
/*
void LoadResourceText(HINSTANCE hInst,DWORD rid, CString* str)
{
	TCHAR buff[512] = {0,};
	HGLOBAL hGlobal;
	HGLOBAL hRes;
	LPSTREAM lpStream;
	COleStreamFile StreamFile;
	//*리소스ID와 타입으로 리소스정보를 읽어 옵니다.
	HRSRC resInfo = FindResource(AfxGetInstanceHandle(), MAKEINTRESOURCE(rid), 
		_T("TXT"));

	//*리소스정보를 이용하여 리소스를 읽어옵니다.
	hRes = LoadResource(AfxGetInstanceHandle(), resInfo);

	//*메모리에 로드된 리소스를 잠그고 접근할수 있는 포인터를 얻어 옵니다.
	LPSTR lpRes = (LPSTR)LockResource(hRes);

	//*리소스의 전체 크기를 얻습니다.
	int Size = SizeofResource(AfxGetInstanceHandle(), resInfo);

	//*HGLOBAL 타입의 메모리를 할당하여 리소스 데이터를 복사합니다.
	hGlobal = ::GlobalAlloc(GMEM_MOVEABLE, Size);
	LPVOID pvData = ::GlobalLock(hGlobal);
	CopyMemory (pvData, lpRes, Size);
	::GlobalUnlock(hGlobal);

	//*파일과 같이 읽고 쓸수 있도록 스트림 오브젝트를 생성하여 읽어 옵니다.
	HRESULT hr = ::CreateStreamOnHGlobal(hGlobal, FALSE, &lpStream);
	StreamFile.Attach(lpStream);
	StreamFile.Read(buff, Size);
	::GlobalFree(hGlobal);
}
*/