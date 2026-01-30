// DlgQrCode.cpp : implementation file
//

#include "stdafx.h"
#include "custdisp.h"
#include "DlgQrCode.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgQrCode dialog


CDlgQrCode::CDlgQrCode(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgQrCode::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgQrCode)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CDlgQrCode::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgQrCode)
	DDX_Control(pDX, IDC_QRBACK, m_Backbmp);
	DDX_Control(pDX, IDC_QRCODE, m_QrCode);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgQrCode, CDialog)
	//{{AFX_MSG_MAP(CDlgQrCode)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgQrCode message handlers

void CDlgQrCode::QrCodeOpen()
{
	//m_QrCode.MoveWindow(60, 10, 63, 63, TRUE);
	m_Backbmp.MoveWindow(0, 0, 800, 600, TRUE);
	//m_QrCode.MoveWindow(510, 150, 126, 126, TRUE);
	m_QrCode.MoveWindow(473, 148, 126, 126, TRUE);
	//GetDlgItem(IDC_MSG)->MoveWindow(15, 150, 170, 40); 
	//SetDlgItemText(IDC_MSG, "1. UBPAY프로그램 실행 2. QR코드결제 실행");

	//hbit = (HBITMAP)LoadImage(NULL, "C:\\PnCWin21\\Bin\\Image\\QRCODE.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
	hbit = (HBITMAP)LoadImage(NULL, "Image\\QRCODE.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
	m_QrCode.SetBitmap(hbit);
}
