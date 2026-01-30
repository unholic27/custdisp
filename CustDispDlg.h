// CustDispDlg.h : header file
//
//{{AFX_INCLUDES()
#include "mediaplayer2.h"
#include "shockwaveflash.h"
#include "webbrowser2.h"

#include "wmp.h"
#include "WMPEventListener.h"

//}}AFX_INCLUDES

#include "DlgQrCode.h"
#include "SKIDQrCodeDlg.h"

#if !defined(AFX_CUSTDISPDLG_H__17A09054_19D0_4765_BE6D_35C9D4D940A8__INCLUDED_)
#define AFX_CUSTDISPDLG_H__17A09054_19D0_4765_BE6D_35C9D4D940A8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define WM_USER       0x0400
#define FOS_CUST_OPER_TYPE_IDLE = 0x00
#define FOS_CUST_OPER_TYPE_AMOUNT = 0x04
#define FOS_CUST_OPER_TYPE_FINISH_AMOUNT = 0x05


typedef struct fosCustControl
{
   int	iOperType;
   int	iSeq;
   int	iDispType;
   int	iDispTime;
   CString	sName;
   int	iType;
   BOOL	bTimeControl;
}	typCustControl;

/////////////////////////////////////////////////////////////////////////////
// CCustDispDlg dialog

class CCustDispDlg : public CDialog
{
// Construction
public:
	CCustDispDlg(CWnd* pParent = NULL);	// standard constructor
	
	CDlgQrCode *DlgQrCode;
	SKIDQrCodeDlg *SKQrDlg;

// Dialog Data
	//{{AFX_DATA(CCustDispDlg)
	enum { IDD = IDD_CUSTDISP_DIALOG };
	CStatic	m_MediaView;
	CMediaPlayer2	m_MediaPlayer;
	CShockwaveFlash	m_Shockwave;
	CWebBrowser2	m_WebBrower;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCustDispDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

	int		FindControl(int iOper, int iSeq);
	int		NextControl(int iIdx);
	void	DisplayControl(int iIdx, BOOL bNext);
	void	StopControl(short nCtrl);

// Implementation
private:
	int	m_nTimer;
	typCustControl	*(ptCCtl[20]);

	int m_nMax;
	int	m_nNowIdx;
	TCHAR m_sDir[50];

	int nDisplayX;
	int nDisplayY;
	int nModeX;
	int nModeY;
	int nStartP;
	int nStartPY;
	
	int nReSizeMinX;
	int nReSizeMinY;
	int nReSizeStartPX;
	int nReSizeStartPY;
	int nDWORDScreen;

	int nOrgDisplayX;
	int nOrgDisplayY;
	int nOrgStartPX;
	
	int nNowStatus;
	int nNowPlayStatus;
	BOOL bRefresh;

	BOOL m_bWin98;
	BOOL m_bMediaPlay;
protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CCustDispDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnDestroy();
	afx_msg void OnEndOfStreamMediaplayer1(long Result);
	afx_msg void OnErrorMediaplayer1();
	afx_msg void OnReadyStateChangeMediaplayer1(long ReadyState);
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	CWnd						m_PlayerWnd        ;
	CComPtr<IWMPPlayer2>		m_spWMPPlayer2     ;
	CComPtr<IWMPControls2>		m_spWMPControls	   ;
	CComPtr<IConnectionPoint>   m_spConnectionPoint;
	DWORD						m_dwAdviseCookie   ;		// A cookie used by the connection point to cease event notifications
	CWMPEventListener			m_WMPEvents        ;		// Pseudo COM object to catch WMPEvents

public: 
	void	OnEndOfStream();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CUSTDISPDLG_H__17A09054_19D0_4765_BE6D_35C9D4D940A8__INCLUDED_)
