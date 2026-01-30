// SKIDQrCodeDlg.cpp : implementation file
//

#include "stdafx.h"
#include "custdisp.h"
#include "SKIDQrCodeDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// SKIDQrCodeDlg dialog


SKIDQrCodeDlg::SKIDQrCodeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(SKIDQrCodeDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(SKIDQrCodeDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void SKIDQrCodeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(SKIDQrCodeDlg)
	DDX_Control(pDX, IDC_SKIDQRBACK, m_Backbmp);
	DDX_Control(pDX, IDC_QRCODE, m_QrCode);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(SKIDQrCodeDlg, CDialog)
	//{{AFX_MSG_MAP(SKIDQrCodeDlg)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// SKIDQrCodeDlg message handlers

void SKIDQrCodeDlg::SKIDQrCodeOpen(int intX, int intY)
{	
	//m_QrCode.MoveWindow(60, 10, 63, 63, TRUE);
	m_Backbmp.MoveWindow(0, 0, intX, intY, TRUE);
	//m_QrCode.MoveWindow(510, 150, 126, 126, TRUE);
	//GetDlgItem(IDC_MSG)->MoveWindow(15, 150, 170, 40); 
	//SetDlgItemText(IDC_MSG, "1. UBPAY프로그램 실행 2. QR코드결제 실행");

	//hbit = (HBITMAP)LoadImage(NULL, "C:\\PnCWin21\\Bin\\Image\\QRCODE.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
	hbit = (HBITMAP)LoadImage(NULL, "Image\\QRCODE.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
	m_QrCode.SetBitmap(hbit);
	
	m_QrCode.MoveWindow(intX / 2 - 100, intY/2 - 63, 200, 200, TRUE);	//1.5배
	//m_QrCode.MoveWindow(intX / 2 - 125, intY/2 - 63, 250, 250, TRUE); //2배
}
