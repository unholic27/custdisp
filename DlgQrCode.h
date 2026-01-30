#if !defined(AFX_DLGQRCODE_H__012DECCB_3DE4_4A7C_A282_CC46962A74EE__INCLUDED_)
#define AFX_DLGQRCODE_H__012DECCB_3DE4_4A7C_A282_CC46962A74EE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgQrCode.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgQrCode dialog

class CDlgQrCode : public CDialog
{
// Construction
public:
	CDlgQrCode(CWnd* pParent = NULL);   // standard constructor

	void QrCodeOpen();

	HBITMAP hbit;

// Dialog Data
	//{{AFX_DATA(CDlgQrCode)
	enum { IDD = IDD_QRCODE };
	CStatic	m_Backbmp;
	CStatic	m_QrCode;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgQrCode)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgQrCode)
	afx_msg void OnQrcode();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGQRCODE_H__012DECCB_3DE4_4A7C_A282_CC46962A74EE__INCLUDED_)
