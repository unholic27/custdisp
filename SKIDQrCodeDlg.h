#if !defined(AFX_SKIDQRCODEDLG_H__AEFF002E_39B7_4B18_9790_95765527428A__INCLUDED_)
#define AFX_SKIDQRCODEDLG_H__AEFF002E_39B7_4B18_9790_95765527428A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SKIDQrCodeDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// SKIDQrCodeDlg dialog

class SKIDQrCodeDlg : public CDialog
{
// Construction
public:
	SKIDQrCodeDlg(CWnd* pParent = NULL);   // standard constructor
	
	void SKIDQrCodeOpen(int nReSizeMinX, int nReSizeMinY);

	HBITMAP hbit;

// Dialog Data
	//{{AFX_DATA(SKIDQrCodeDlg)
	enum { IDD = IDD_SKIDQRCODE };
	CStatic	m_Backbmp;
	CStatic	m_QrCode;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SKIDQrCodeDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(SKIDQrCodeDlg)
	afx_msg void OnQrcode();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SKIDQRCODEDLG_H__AEFF002E_39B7_4B18_9790_95765527428A__INCLUDED_)
