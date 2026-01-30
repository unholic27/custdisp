#if !defined(AFX_CUSTCONTROL_H__E737E2B8_2088_405E_8C64_B4683295204A__INCLUDED_)
#define AFX_CUSTCONTROL_H__E737E2B8_2088_405E_8C64_B4683295204A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CustControl.h : header file
//
#include <afxdb.h>

/////////////////////////////////////////////////////////////////////////////
// CCustControl recordset

class CCustControl : public CRecordset
{
public:
	CCustControl(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CCustControl)

// Field/Param Data
	//{{AFX_FIELD(CCustControl, CRecordset)
	long	m_lngStoreCode;
	long	m_lngAreaCode;
	int		m_intPosNo;
	long	m_lngOperType;
	long	m_lngSeq;
	long	m_lngDispType;
	long	m_lngDispTime;
	CString	m_strName;
	long	m_lngType;
	BOOL	m_blnTimeControl;
	CTime	m_dtmStart;
	CTime	m_dtmEnd;
	//}}AFX_FIELD


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCustControl)
	public:
	virtual CString GetDefaultConnect();    // Default connection string
	virtual CString GetDefaultSQL();    // Default SQL for Recordset
	virtual void DoFieldExchange(CFieldExchange* pFX);  // RFX support
	//}}AFX_VIRTUAL

// Implementation
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CUSTCONTROL_H__E737E2B8_2088_405E_8C64_B4683295204A__INCLUDED_)
