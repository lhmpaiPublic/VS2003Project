
#include "stdafx.h"
#include "AccessDatabase.h"
/*************************Access사용 예*************************************
//UserData
//ID,Passworld
//'vawing21','57635763'

CString dbstr = MYQ_ROOT;	dbstr+="MyQDB.mdb";
CAccessDatabase db;
db.Init();
db.ConnectDB("anyq5763",dbstr);
BOOL bb;
bb= db.Insert("UserData","ID,Passworld","'aawing21','14785236'");
bb = db.Insert("UserData","ID,Passworld","'jawing21','14852369'");
bb = db.Insert("UserData","ID,Passworld","'bawing21','96322369'");
//UserData
//ID ='vawing21' order by PROG_VERSION DESC"
BOOL u = db.Update("UserData","Passworld = '12345678'","ID='aawing21'");
BOOL d = db.Delete("UserData","ID='aawing21'");
char f[] = "ID,Passworld";
vector<CString> fields;
_STRING::Tokenize((LPSTR)(LPCTSTR)f, fields);
CString val;
db.Select("UserData","",fields,val);
db.Exit();
vector<CString> value;
_STRING::Tokenize((LPSTR)(LPCTSTR)val,value);
for(int i=0; i<value.size(); i++)
_SFILE::logfile("%s",value[i]);
****************************************************************************/

CAccessDatabase::CAccessDatabase()
{
}
CAccessDatabase::~CAccessDatabase()
{
}
void CAccessDatabase::Init()
{
	m_pCON = NULL; // 연결 포인터
	m_pRS = NULL;   // 레코드셋 포인터
	m_pCOM = NULL;    // 명령 포인터
	IsDBOpen = FALSE;

	m_pCON.CreateInstance(__uuidof(Connection));
	m_pRS.CreateInstance(__uuidof(Recordset));
	m_pCOM.CreateInstance(__uuidof(Command));
}
BOOL CAccessDatabase::ConnectDB(CString pass, CString strFilePath)
{
	TCHAR strDBPath[MAX_PATH];
	CString connectstring ="Provider=Microsoft.Jet.OLEDB.4.0;Jet OLEDB:Database Password=%s;Data Source=%s";
	sprintf(strDBPath,connectstring,pass,strFilePath);

	_bstr_t strConnect(strDBPath);
	try
	{	
		m_pCON->Open(strConnect,"","", adConnectUnspecified);
	}
	catch(...)
	{
		return FALSE;
	}
	IsDBOpen=TRUE;
	return TRUE;
}

BOOL CAccessDatabase::Select(CString table, CString where, vector<CString> fields, CString& val)
{
	if (!IsDBOpen) 
	{
		return FALSE;
	}
	CString sQuery;
	CString sWhere;
	m_pCOM->ActiveConnection = m_pCON;
	//UserData
	//ID ='vawing21' order by PROG_VERSION DESC"
	sQuery.Format("Select * From %s",table);
	if(where.GetLength())
	{
		sWhere.Format("where %s", where);
		sQuery+=sWhere;
	}
	m_pCOM->CommandText = _bstr_t(sQuery);
	m_pRS = m_pCOM->Execute(NULL,NULL,adCmdText);

	if(m_pRS->adoEOF)		
	{
		return FALSE;
	}		
	_variant_t fldItem;
	while(!m_pRS->adoEOF)
	{
		for(int i = 0; i < (int)fields.size(); i++)
		{
			if(val.GetLength())
				val+=",";
			fldItem = m_pRS->Fields->GetItem(_variant_t(fields[i]))->GetValue();
			val+=Convert_Variant_To_String(fldItem);
		}
		m_pRS->MoveNext();
	}
	m_pRS->Close();	
	return TRUE;
}
CString CAccessDatabase::Convert_Variant_To_String(_variant_t &varString)
{
	if (varString.vt == VT_BSTR)
	{
		_bstr_t bstrString = (_bstr_t)varString;
		return  (LPTSTR)bstrString;
	}
	return "";
}
BOOL CAccessDatabase::Insert(CString table, CString fields, CString values)
{
	if (!IsDBOpen) 
	{
		return FALSE;
	}
	CString sQuery;
	// Insert 부분======================================================================================================================================
	sQuery.Format("Insert into %s (%s) values (%s)",table,fields,values);		

	m_pCOM->ActiveConnection = m_pCON;
	m_pCOM->CommandText = (LPTSTR)(_bstr_t) sQuery;

	try
	{
		m_pCOM->Execute(NULL,NULL,adCmdText);	
	}
	catch(...)
	{	
		return FALSE;
	}
	return TRUE;
}
BOOL CAccessDatabase::Update(CString table, CString set, CString where)
{
	if (!IsDBOpen) 
	{
		return FALSE;
	}
	CString sQuery;
	sQuery.Format("Update %s set  %s where %s",table,set,where);		

	m_pCOM->ActiveConnection = m_pCON;
	m_pCOM->CommandText = (LPTSTR)(_bstr_t) sQuery;

	try
	{
		m_pCOM->Execute(NULL,NULL,adCmdText);	
	}
	catch(...)
	{	
		return FALSE;
	}
	return TRUE;
}
BOOL CAccessDatabase::Delete(CString table, CString where)
{
	if (!IsDBOpen) 
	{
		return FALSE;
	}
	CString sQuery;
	sQuery.Format("Delete* from %s  where %s",table,where);		

	m_pCOM->ActiveConnection = m_pCON;
	m_pCOM->CommandText = (LPTSTR)(_bstr_t) sQuery;

	try
	{
		m_pCOM->Execute(NULL,NULL,adCmdText);	
	}
	catch(...)
	{	
		return FALSE;
	}
	return TRUE;
}
void CAccessDatabase::Exit() 
{
	if (IsDBOpen)
	{
		m_pCON->Close();
		IsDBOpen=FALSE;
	}
}