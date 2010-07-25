// AnyQBaseDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "BaseDlg.h"


// CBaseDlg 대화 상자입니다.
IMPLEMENT_DYNAMIC(CBaseDlg, CDialog)
CBaseDlg::CBaseDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CBaseDlg::IDD, pParent)
{
}
CBaseDlg::CBaseDlg(UINT nID, CWnd* pParent /*=NULL*/)
: CDialog(CBaseDlg::IDD, pParent)
{

}
CBaseDlg::~CBaseDlg()
{
}

void CBaseDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CBaseDlg, CDialog)
END_MESSAGE_MAP()


// CBaseDlg 메시지 처리기입니다
/**************************메니저 저장*******************************************************/
void CBaseDlg::SetManager(CManager* Manager)
{
}
void CBaseDlg::SetParent(CBaseDlg* pP)
{
}
/**************************재정의*******************************************************/
BOOL CBaseDlg::initActive()
{
	return TRUE;
}
void CBaseDlg::step(BYTE et)
{
}
void CBaseDlg::Draw()
{
}
void CBaseDlg::ShowDlg()
{
}
void CBaseDlg::Link(UINT link)
{
}
