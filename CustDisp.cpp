// CustDisp.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "CustDisp.h"
#include "CustDispDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCustDispApp

BEGIN_MESSAGE_MAP(CCustDispApp, CWinApp)
	//{{AFX_MSG_MAP(CCustDispApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCustDispApp construction

CCustDispApp::CCustDispApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CCustDispApp object

CCustDispApp theApp;

/////////////////////////////////////////////////////////////////////////////
// CCustDispApp initialization

BOOL CCustDispApp::InitInstance()
{
	AfxEnableControlContainer();

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.
/*
	const	TCHAR szMutexName[ ] = _T( "MpegPlay" );
    m_hMutex = ::OpenMutex( MUTEX_ALL_ACCESS, TRUE, szMutexName );
	if( m_hMutex != NULL )
	{
		::CloseHandle( m_hMutex );
		m_hMutex = NULL;
		::MessageBox( NULL, _T( "동영상 프로그램이 이미 실행중입니다" ), _T( "경고" ), MB_OK );
		return FALSE;
	}
	int nCount = 0;
	while ( m_hMutex == NULL && nCount < 5 ) // 실패할 경우를 대비해서 5번시도한다. 성공하면 곧 while loop를 빠져나간다.
	{
		m_hMutex = ::CreateMutex( NULL, FALSE, szMutexName );
		nCount++;
	}
*/
	CCustDispDlg dlg;
	m_pMainWnd = &dlg;
	int nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
	}

	// Since the dialog has been closed, return FALSE so that we exit the
	//  application, rather than start the application's message pump.
	return FALSE;
}
