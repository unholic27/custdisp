// CustControl.cpp : implementation file
//

#include "stdafx.h"
#include "CustDisp.h"
#include "CustControl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCustControl

IMPLEMENT_DYNAMIC(CCustControl, CRecordset)

CCustControl::CCustControl(CDatabase* pdb)
	: CRecordset(pdb)
{
	//{{AFX_FIELD_INIT(CCustControl)
	m_lngStoreCode = 0;
	m_lngAreaCode = 0;
	m_intPosNo = 0;
	m_lngOperType = 0;
	m_lngSeq = 0;
	m_lngDispType = 0;
	m_lngDispTime = 0;
	m_strName = _T("");
	m_lngType = 0;
	m_blnTimeControl = FALSE;
	m_nFields = 12;
	//}}AFX_FIELD_INIT
	m_nDefaultType = snapshot;
}

CString CCustControl::GetDefaultConnect()
{
	return _T("ODBC;DSN=PnCDB21");
}

//Modified By 전영균 2008.09.22 레지스트리에서 자기자신의 AreaCode 및, PosNum, StoreCode를 읽어들여
//mdb의 fosCustControl테이블에서 자기 자신의 것만 읽어 들이게 변경 
CString CCustControl::GetDefaultSQL()
{
	HKEY	hkResult;

	DWORD	dwAreaCodeType = 0;
	DWORD	dwAreaCodeSize = sizeof(DWORD);

	DWORD	dwStoreCodeType = 0;
	DWORD	dwStoreCodeSize = sizeof(DWORD);

	DWORD	dwPosNoType = 0;
	DWORD	dwPosNoSize = sizeof(DWORD);

    DWORD	dwAreaCode = 0;
    DWORD	dwPosNo = 0;
	DWORD	dwStoreCode = 0;

	if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, "Software\\PnCWin21\\FOS", 
		0, KEY_QUERY_VALUE, &hkResult) == ERROR_SUCCESS)
	{
		RegQueryValueEx(hkResult, "lAreaCode", NULL,
                        &dwAreaCodeType,
                        (BYTE*)&dwAreaCode,
                        &dwAreaCodeSize);

		RegQueryValueEx(hkResult, "lPosNo", NULL,
                        &dwPosNoType,
                        (BYTE*)&dwPosNo,
                        &dwPosNoSize);

        RegCloseKey(hkResult);
	}

	
	hkResult = NULL;
	if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, "Software\\PnCWin21\\BASIC", 
		0, KEY_QUERY_VALUE, &hkResult) == ERROR_SUCCESS)
	{
		DWORD	dwStoreCodeType = 0;
		DWORD	dwStoreCodeSize = sizeof(DWORD);

		RegQueryValueEx(hkResult, "lStoreCode", NULL,
                        &dwStoreCodeType,
                        (BYTE*)&dwStoreCode,
                        &dwStoreCodeSize);

        RegCloseKey(hkResult);	
	}

	CString strQuery;
    strQuery.Format("SELECT * FROM fosCustControl" 
	    " WHERE lngAreaCode = %d AND lngStoreCode = %d AND intPosNo = %d"
		" ORDER BY lngOperType, lngSeq", 
		dwAreaCode, dwStoreCode, dwPosNo);
	return strQuery;
}
//end By 전영균

/*
//Modified By 전영균 2008.09.22 원본 주석 처리  
CString CCustControl::GetDefaultSQL()
{
	return _T("SELECT * FROM fosCustControl ORDER BY  lngOperType, lngSeq");
}
*/

void CCustControl::DoFieldExchange(CFieldExchange* pFX)
{
	//{{AFX_FIELD_MAP(CCustControl)
	pFX->SetFieldType(CFieldExchange::outputColumn);
	RFX_Long(pFX, _T("[lngStoreCode]"), m_lngStoreCode);
	RFX_Long(pFX, _T("[lngAreaCode]"), m_lngAreaCode);
	RFX_Int(pFX, _T("[intPosNo]"), m_intPosNo);
	RFX_Long(pFX, _T("[lngOperType]"), m_lngOperType);
	RFX_Long(pFX, _T("[lngSeq]"), m_lngSeq);
	RFX_Long(pFX, _T("[lngDispType]"), m_lngDispType);
	RFX_Long(pFX, _T("[lngDispTime]"), m_lngDispTime);
	RFX_Text(pFX, _T("[strName]"), m_strName);
	RFX_Long(pFX, _T("[lngType]"), m_lngType);
	RFX_Bool(pFX, _T("[blnTimeControl]"), m_blnTimeControl);
	RFX_Date(pFX, _T("[dtmStart]"), m_dtmStart);
	RFX_Date(pFX, _T("[dtmEnd]"), m_dtmEnd);
	//}}AFX_FIELD_MAP
}

/////////////////////////////////////////////////////////////////////////////
// CCustControl diagnostics

#ifdef _DEBUG
void CCustControl::AssertValid() const
{
	CRecordset::AssertValid();
}

void CCustControl::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG
