// CustDispDlg.cpp : implementation file
//

#include "stdafx.h"
#include "CustDisp.h"
#include "CustDispDlg.h"
#include "CustControl.h"

#include <comdef.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define WM_RESIZING_MIN 11
#define WM_RESIZING_MAX 12

#define WM_RESOURCE_FLASH 21
#define WM_RESOURCE_MPEG  22
#define WM_RESOURCE_WEB   23

/////////////////////////////////////////////////////////////////////////////
// CCustDispDlg dialog

CCustDispDlg::CCustDispDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCustDispDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCustDispDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	m_nMax = 0;
	m_nNowIdx = 0;

	m_bWin98 = FALSE;
	m_bMediaPlay = FALSE;

	//Modified By 전영균 2008.11.26 메모리 초기화 추가 
	for(int i = 0; i<20; i++)
		memset(&ptCCtl[i], 0, sizeof(ptCCtl[i]));
	DlgQrCode = NULL;
	SKQrDlg = NULL;

}

void CCustDispDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCustDispDlg)
	DDX_Control(pDX, IDC_STATIC_Media, m_MediaView);
	DDX_Control(pDX, IDC_MEDIAPLAYER1, m_MediaPlayer);
	DDX_Control(pDX, IDC_SHOCKWAVEFLASH1, m_Shockwave);
	DDX_Control(pDX, IDC_EXPLORER1, m_WebBrower);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CCustDispDlg, CDialog)
	//{{AFX_MSG_MAP(CCustDispDlg)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_TIMER()
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCustDispDlg message handlers

BOOL CCustDispDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	CCustControl	rs;
	HKEY	hkResult;
	DWORD	dwScreen = 0;

	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, "Software\\PnCWin21\\FOS", 
		0, KEY_QUERY_VALUE, &hkResult) == ERROR_SUCCESS)
	{
		DWORD	dwType = 0;
		DWORD	dwSize = sizeof(DWORD);

		RegQueryValueEx(hkResult, "lSecondScreen", NULL,
                        &dwType,
                        (BYTE*)&dwScreen,
                        &dwSize);
        RegCloseKey(hkResult);
	}

	nDWORDScreen = (int)dwScreen;

//	nModeX = GetSystemMetrics(SM_CXMAXTRACK); 
//	nModeY = GetSystemMetrics(SM_CYMAXTRACK); 
//
//	if(nModeX > 2000) 
//	{
//		nDisplayX = 1024;
//		nDisplayY = 768;
//		nStartP = 1024;
//	}
//	else if(nModeX > 1800)
//	{
//		nDisplayX = 1024;
//		nDisplayY = 768;
//		nStartP = 800;
//	}
//	else
//	{
//		nDisplayX = 800;
//		nDisplayY = 600;
//		nStartP = 800;
//	}

	/// 전체 해상도(확장데스크탑 사용시 모니터 두개의 해상도를 합한값에 가까움)
	nModeX = GetSystemMetrics(SM_CXMAXTRACK); 
	nModeY = GetSystemMetrics(SM_CYMAXTRACK); 

	/// 모니터 갯수 구하기
	int nMonitorCount = (GetSystemMetrics(SM_CMONITORS));

	if (nMonitorCount >= 2) // Modified By S.K.Hong 2013.11.12 [모니터 3개 오류]
	{
		if(nModeX > 2000) 
		{
			nDisplayX = 1024;
			nDisplayY = 768;
			nStartP = 1024;
		}
		else if(nModeX > 1800)
		{
			/// 주모니터 해상도
			int nMon1CX = GetSystemMetrics(SM_CXSCREEN);
			int nMon1CY = GetSystemMetrics(SM_CYSCREEN);

			// 1024x768 , 800x600
			if (1024 == nMon1CX)
			{
				// Modified By G.H.Ahn 2014.11.18 [교촌 M℃ Drive-Thru] 768 * 1024
				if(nDWORDScreen == 11){
					nDisplayX = 768;
					nDisplayY = 1024;
					nStartP = 1024;
				}else{
					nDisplayX = 800;
					nDisplayY = 600;
					nStartP = 1024;
				}
			}
			// 800x600, 1024x768
			else
			{
				nDisplayX = 1024;
				nDisplayY = 768;
				nStartP = 800;
			}
		}
		else
		{
			nDisplayX = 800;
			nDisplayY = 600;
			nStartP = 800;
		}
	}
	else if(nMonitorCount == 1)
	{
		if(nModeX > 1500)
		{
			nDisplayX = 800;
			nDisplayY = 600;
			nStartP = 800;
		}
		else	// 추가...
		{
			nDisplayX = 800;
			nDisplayY = 600;
			nStartP = 800;
		}
	}
	else
	{
		EndDialog(IDCANCEL);
		return TRUE;
	}

	// 전체화면 정보 
	nOrgDisplayX = nDisplayX;
	nOrgDisplayY = nDisplayY;
	nOrgStartPX = nStartP;
	nStartPY = 0;

	// 계산화면시 화면 정보
	// Modified By K.J.LEE 2019.02.01 [CustImage 비율 조정]
	if(nDisplayX == 1024)
	{
		nReSizeMinX = 632;
		nReSizeMinY = 474;
		nReSizeStartPX = 13;
		nReSizeStartPY = 283;
	}
	else
	{
		nReSizeMinX = 496;
		nReSizeMinY = 372;
		nReSizeStartPX = 10;
		nReSizeStartPY = 221;
	}

	// Modfiied By S.K.Hong 2012.07.13 [고객화면]-표출화면 크기변경없이 전체윈도우 크기만 변경 처리 
	if(nDWORDScreen == 10)
	{
		if(nDisplayX == 1024)
		{
			nReSizeMinX = 573;
			nReSizeMinY = 768;
		}
		else
		{
			nReSizeMinX = 449;
			nReSizeMinY = 600;
		}
		nReSizeStartPX = 0;
		nReSizeStartPY = 0;
	}

//CString imsi;
//imsi.Format("%d,%d,%d,%d",nMonitorCount,nDisplayX,nStartP,nModeX);
//AfxMessageBox(imsi);


	//TaskBar를 없애고 화면 위치를 조정
	ModifyStyleEx(WS_EX_APPWINDOW, WS_EX_TOOLWINDOW, SWP_NOMOVE|SWP_NOSIZE );
    SetWindowPos(&wndTopMost, ((dwScreen==2 || dwScreen >= 7) ? nStartP : 0), 0, nDisplayX, nDisplayY, WS_EX_TOPMOST);
	SetWindowText("CustDisp");

	rs.Open();
	while(!rs.IsEOF())
	{
		*(ptCCtl+m_nMax) = new (typCustControl);
		(ptCCtl[m_nMax])->iOperType	= rs.m_lngOperType;
		(ptCCtl[m_nMax])->iSeq		= rs.m_lngSeq;
		(ptCCtl[m_nMax])->iDispType	= rs.m_lngDispType;
		(ptCCtl[m_nMax])->iDispTime	= rs.m_lngDispTime;
		(ptCCtl[m_nMax])->sName		= rs.m_strName;
		(ptCCtl[m_nMax])->iType		= rs.m_lngType;
		(ptCCtl[m_nMax])->bTimeControl		= rs.m_blnTimeControl;
		m_nMax = m_nMax + 1;
		rs.MoveNext();
	}
	rs.Close();

	RECT rect = {0,0,nDisplayX,nDisplayY};
	m_MediaView.ModifyStyle(0, WS_CLIPCHILDREN|WS_EX_TOPMOST);
	m_MediaView.SetWindowPos(NULL, 0, 0, nDisplayX, nDisplayY, WS_EX_TOPMOST);
	m_MediaView.GetClientRect(&rect);

	if (m_PlayerWnd.CreateControl(__uuidof(WindowsMediaPlayer), _T(""), WS_VISIBLE|WS_CHILD|WS_EX_TOPMOST,rect,&m_MediaView,AFX_IDW_PANE_FIRST))
	{
		LPUNKNOWN lpUnk = m_PlayerWnd.GetControlUnknown();
		
		lpUnk->QueryInterface(__uuidof(IWMPControls),(void**)&m_spWMPControls);
		lpUnk->QueryInterface(__uuidof(IWMPPlayer2),(void**)&m_spWMPPlayer2);

		if ( m_spWMPPlayer2 )
		{
			m_WMPEvents.m_pMainDlg = (CCustDispDlg*)this;
			CComPtr<IConnectionPointContainer> spConnectionContainer;
			m_spWMPPlayer2->QueryInterface( IID_IConnectionPointContainer, (void**)&spConnectionContainer );
			spConnectionContainer->FindConnectionPoint(__uuidof(IWMPEvents), &m_spConnectionPoint);
			m_spConnectionPoint->Advise( (IDispatch*)&m_WMPEvents, &m_dwAdviseCookie );
		}
	}
	else
	{
		m_bWin98 = TRUE;
		m_MediaView.SetWindowPos(&wndTopMost, 0, 0, 0, 0, WS_EX_TOPMOST);
	}
	m_PlayerWnd.SetWindowPos  (&wndTopMost, 0, 0, 0, 0, WS_EX_TOPMOST);	
	m_MediaPlayer.SetWindowPos(&wndTopMost, 0, 0, 0, 0, WS_EX_TOPMOST);
	m_WebBrower.SetWindowPos  (&wndTopMost, 0, 0, 0, 0, WS_EX_TOPMOST);
	m_Shockwave.SetWindowPos  (NULL, 0, 0, 0, 0, WS_EX_TOPMOST);

    GetCurrentDirectory(50, (LPTSTR)m_sDir);
	StopControl(0x07);
	DisplayControl(1, true);
	
	// m_nTimer = SetTimer(1, 2000, 0);	 Modified By S.K.Hong 2012.07.11 [사용하지 않으므로 막는다]

	return TRUE;  // return TRUE  unless you set the focus to a control
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CCustDispDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CCustDispDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CCustDispDlg::OnTimer(UINT nIDEvent) 
{
	// Modified By S.K.Hong 2012.07.11 : MediaPlayer
	KillTimer(WM_USER + 1000);
	int	iRtn;
	iRtn = NextControl(m_nNowIdx);
	if (iRtn)
	{
		// Modified By S.K.Hong 2013.11.12 [
		if(ptCCtl[m_nNowIdx-1]->iDispType && iRtn == m_nNowIdx)
			m_nNowIdx = iRtn - 1;
		DisplayControl(iRtn, true);
	}

	CDialog::OnTimer(nIDEvent);
}

void CCustDispDlg::OnDestroy() 
{
	int	i;
	
	KillTimer(m_nTimer);	
	StopControl(0x07);
	for(i=0; i<m_nMax-1; i++)
		delete *(ptCCtl+i);

	CDialog::OnDestroy();	
}

LRESULT CCustDispDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	//FosSales에서 메세지를 보내온 경우 화면 바꿈...
	int	iRtn;
	
	switch(message)
	{
		case WM_USER:
			if (lParam)
			{
				// Modified By S.K.Hong 2008.05.30 : RESIZING처리 
				if(wParam == WM_RESIZING_MIN || wParam == WM_RESIZING_MAX)
				{
					if(SKQrDlg)
						SKQrDlg->DestroyWindow();

					bRefresh = FALSE;
					if(wParam == WM_RESIZING_MIN)
					{
						if(nNowStatus != WM_RESIZING_MIN)
						{
							bRefresh = TRUE;
							nNowStatus = WM_RESIZING_MIN;
						}
						nDisplayX = nReSizeMinX;
						nDisplayY = nReSizeMinY;
						nStartP = nOrgStartPX + nReSizeStartPX;
						nStartPY = nReSizeStartPY;
					}
					else
					{
						if(nNowStatus != WM_RESIZING_MAX)
						{
							bRefresh = TRUE;
							nNowStatus = WM_RESIZING_MAX;
						}
						nDisplayX = nOrgDisplayX;
						nDisplayY = nOrgDisplayY;
						nStartP = nOrgStartPX;
						nStartPY = 0;
					}
					if(bRefresh)
					{
						SetWindowPos(&wndTopMost, ((nDWORDScreen==2 || nDWORDScreen >= 7) ? nStartP : 0), nStartPY, nDisplayX, nDisplayY, WS_EX_TOPMOST);
						
						// Modfiied By S.K.Hong 2012.07.13 [고객화면]-표출화면 크기변경없이 전체윈도우 크기만 변경 처리 
						if(nDWORDScreen != 10)
						{
							switch(nNowPlayStatus)
							{
								case WM_RESOURCE_FLASH : m_Shockwave.SetWindowPos(&wndTopMost, 0, 0, nDisplayX, nDisplayY, WS_EX_TOPMOST);
														 break;							 
								case WM_RESOURCE_MPEG  : if(m_bWin98)
															m_MediaPlayer.SetWindowPos(&wndTopMost, 0, 0, nDisplayX, nDisplayY, WS_EX_TOPMOST);
														 else
															m_PlayerWnd.SetWindowPos(&wndTopMost, 0, 0, nDisplayX, nDisplayY, WS_EX_TOPMOST);
														 break;
								case WM_RESOURCE_WEB   : m_WebBrower.SetWindowPos(&wndTopMost, 0, 0, nDisplayX, nDisplayY, WS_EX_TOPMOST); 
														 break;							 
							}
						}
					}
				}
				else
				{
					iRtn = FindControl(wParam, lParam);
					// 20060601 : DB에 없는 것을 Display하라면 작동하지 않는다...
					if(wParam == 6 && iRtn == 0) return NULL;
					DisplayControl((iRtn? iRtn : 1), false);
				}
			}
			break;
		// Modified By S.K.Hong 2012.10.09 [UBPAY]-QR코드 표시 
		case WM_USER + 1 :
			DlgQrCode = new CDlgQrCode();
			if(DlgQrCode)
			{
				DlgQrCode->Create(IDD_QRCODE);
				//DlgQrCode->MoveWindow((nOrgDisplayX/2)-100+nOrgStartPX, (nOrgDisplayY/2)-100, 200, 140, TRUE);
				DlgQrCode->MoveWindow((nOrgDisplayX/2)-400+nOrgStartPX, (nOrgDisplayY/2)-300, 800, 600, TRUE);
				DlgQrCode->QrCodeOpen();
				DlgQrCode->ShowWindow(SW_SHOW);
			}
			break;
        // Modified By S.K.Hong 2012.10.09 [UBPAY]-QR코드 종료 
		case WM_USER + 2 :
			if(DlgQrCode)
				DlgQrCode->DestroyWindow();
			break;
		// Modified By K.J.LEE 2018.10.08 [SK ID Wallet 코인결제] 고객화면 QR코드 표시
		case WM_USER + 3 :
			SKQrDlg = new SKIDQrCodeDlg();
			if(SKQrDlg)
			{
				SKQrDlg->Create(IDD_SKIDQRCODE);
				SKQrDlg->MoveWindow(nOrgStartPX + nReSizeStartPX , nReSizeStartPY , nReSizeMinX, nReSizeMinY, TRUE);
				SKQrDlg->SKIDQrCodeOpen(nReSizeMinX, nReSizeMinY);
				SKQrDlg->ShowWindow(SW_SHOW);
			}
			break;
        // Modified By K.J.LEE 2018.10.08 [SK ID Wallet 코인결제] 고객화면 QR코드 종료 
		case WM_USER + 4 :
			if(SKQrDlg)
				SKQrDlg->DestroyWindow();
			break;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

BEGIN_EVENTSINK_MAP(CCustDispDlg, CDialog)
    //{{AFX_EVENTSINK_MAP(CCustDispDlg)
	ON_EVENT(CCustDispDlg, IDC_MEDIAPLAYER1, 3002 /* EndOfStream */, OnEndOfStreamMediaplayer1, VTS_I4)
	ON_EVENT(CCustDispDlg, IDC_MEDIAPLAYER1, 3010 /* Error */, OnErrorMediaplayer1, VTS_NONE)
	ON_EVENT(CCustDispDlg, IDC_MEDIAPLAYER1, -609 /* ReadyStateChange */, OnReadyStateChangeMediaplayer1, VTS_I4)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()

void CCustDispDlg::OnEndOfStreamMediaplayer1(long Result) 
{	
    if (m_MediaPlayer.GetPlayState() == 0)	//영상이 정지되면...(0: 정지, 2: 실행중)
	{
		m_MediaPlayer.Play();
		/*
		int	iRtn;
		iRtn = NextControl(m_nNowIdx);
		if (iRtn)	DisplayControl(iRtn, true);
		*/
	}
}

void CCustDispDlg::OnReadyStateChangeMediaplayer1(long ReadyState) 
{
	if (ReadyState > 0)	m_MediaPlayer.Play();
}

void CCustDispDlg::OnErrorMediaplayer1() 
{
	//AfxMessageBox("Windows MediaPlay Error");
    //CDialog::OnOK();
}

// 지정된 Control 순번을 Return
int CCustDispDlg::FindControl(int iOper, int iSeq)
{
	int	i;

	for(i=0; i<m_nMax; i++)
	{
		if ((ptCCtl[i])->iOperType == iOper && (ptCCtl[i])->iSeq == iSeq)
			return(i+1);
	}
	return(0);
}

// m_nNowIdx에서 동일 Operation의 다음 Seq가 있는지 확인해 줌.
int CCustDispDlg::NextControl(int iIdx)
{
	if (m_nMax > iIdx)
	{
		if ((ptCCtl[iIdx])->iOperType == (ptCCtl[iIdx-1])->iOperType)
			return(iIdx+1);
		else
			return(FindControl((ptCCtl[iIdx-1])->iOperType, 1));
	}
	// Modified By S.K.Hong 2012.08.31 : 한개의 OperType만 등록된 경우 0 값을 리턴해서 마지막 자료만 보이는 오류 수정
	else if (m_nMax == iIdx)
		return(FindControl((ptCCtl[iIdx-1])->iOperType, 1));

	return(0);
}

void CCustDispDlg::DisplayControl(int iIdx, BOOL bNext)
{	
	TCHAR	strTemp[500];

	if (m_nNowIdx != iIdx)
	{
		if ((!bNext) && ((ptCCtl[m_nNowIdx-1])->iOperType == (ptCCtl[iIdx-1])->iOperType))
		{//Next가 아니고 같은 Operation이라면 반드시 가야할 필요없음
		}
		else
		{
			SetWindowPos(&wndTopMost, ((nDWORDScreen==2 || nDWORDScreen >= 7) ? nStartP : 0), nStartPY, nDisplayX, nDisplayY, WS_EX_TOPMOST);


			m_nNowIdx = iIdx;
			
			//Modified By 전영균 2008.11.26 메모리 할당 여부 비교 메모리 할당 되지 않을시 
			//(ptCCtl[m_nNowIdx-1])->sName에서 메모리 참조 오류 생김
			//오류발생 환경: mdb의 fosCustControl에 데이터가 없거나 동일한 조건의 데이터가 검색되지 않을 때   
			if(ptCCtl[m_nNowIdx-1]==0) return;

			wsprintf(strTemp, "%s\\Image\\Ad\\%s", m_sDir, (ptCCtl[m_nNowIdx-1])->sName);
			switch((ptCCtl[m_nNowIdx-1])->iDispType)
			{
			case 0:		//ShockWave
						StopControl(0x06);
						// Modfiied By S.K.Hong 2012.07.13 [고객화면]-표출화면 크기변경없이 전체윈도우 크기만 변경 처리 
						if(nDWORDScreen == 10)
							m_Shockwave.SetWindowPos(NULL, 0, 0, nOrgDisplayX, nDisplayY, WS_EX_TOPMOST);
						else
							m_Shockwave.SetWindowPos(NULL, 0, 0, nDisplayX, nDisplayY, WS_EX_TOPMOST);
//AfxMessageBox(strTemp);
						m_Shockwave.SetMovie(strTemp);						
						m_Shockwave.SetLoop(true);
						m_Shockwave.SetFocus(); 
						m_Shockwave.Play();
						nNowPlayStatus = WM_RESOURCE_FLASH;
						break;

			case 1:		//Webbrower
						StopControl(0x05);
						m_WebBrower.Navigate(strTemp, false, false, false, false); 
						// Modfiied By S.K.Hong 2012.07.13 [고객화면]-표출화면 크기변경없이 전체윈도우 크기만 변경 처리 
						if(nDWORDScreen == 10)
							m_WebBrower.SetWindowPos(&wndTopMost, 0, 0, nOrgDisplayX, nDisplayY, WS_EX_TOPMOST);
						else	
							m_WebBrower.SetWindowPos(&wndTopMost, 0, 0, nDisplayX, nDisplayY, WS_EX_TOPMOST); 
						nNowPlayStatus = WM_RESOURCE_WEB;
						break;

			case 2:		//MediaPlayer
						if (m_bWin98)
						{
							m_MediaPlayer.Stop();
							StopControl(0x03);
							m_MediaPlayer.SetPlayCount(1);
							m_MediaPlayer.SetClickToPlay(false);
							m_MediaPlayer.SetShowControls(false); 
							// Modfiied By S.K.Hong 2012.07.13 [고객화면]-표출화면 크기변경없이 전체윈도우 크기만 변경 처리 
							if(nDWORDScreen == 10)
								m_MediaPlayer.SetWindowPos(&wndTopMost, 0, 0, nOrgDisplayX, nDisplayY, WS_EX_TOPMOST);
							else
								m_MediaPlayer.SetWindowPos(&wndTopMost, 0, 0, nDisplayX, nDisplayY, WS_EX_TOPMOST);
							m_MediaPlayer.SetFileName(strTemp);
							m_MediaPlayer.SetFocus(); 
							m_MediaPlayer.Play();
						}
						else
						{
							StopControl(0x03);
							m_bMediaPlay = TRUE;
							_bstr_t bstrt(strTemp);
							m_spWMPPlayer2->put_stretchToFit(TRUE);
							m_spWMPPlayer2->put_uiMode(L"none");
							// Modfiied By S.K.Hong 2012.07.13 [고객화면]-표출화면 크기변경없이 전체윈도우 크기만 변경 처리 
							if(nDWORDScreen == 10)
								m_PlayerWnd.SetWindowPos(&wndTopMost, 0, 0, nOrgDisplayX, nDisplayY, SWP_SHOWWINDOW | SWP_NOACTIVATE);
							else
								m_PlayerWnd.SetWindowPos(&wndTopMost, 0, 0, nDisplayX, nDisplayY, SWP_SHOWWINDOW | SWP_NOACTIVATE);
							m_spWMPPlayer2->put_URL(bstrt);
						}
						nNowPlayStatus = WM_RESOURCE_MPEG;
						break;
			default:
						break;
			}
			// Modified By S.K.Hong 2012.07.11 : MediaPlayer를 사용하는 경우 시간이 설정되어있으면 타이머를 사용한다.
			if(((ptCCtl[m_nNowIdx-1])->iDispType == 0 || (ptCCtl[m_nNowIdx-1])->iDispType == 2) && (ptCCtl[m_nNowIdx-1])->iDispTime > 0)
			{
				SetTimer(WM_USER + 1000, ((ptCCtl[m_nNowIdx-1])->iDispTime) * 1000, NULL);
				m_bMediaPlay = FALSE;	// Modified By S.K.Hong 2013.11.12 [시간설정이 되어있는 경우에는 타이머에서만 처리하고 OnEndOfStream 에서는 처리하지 않도록 한다.]
			}
		}
	}
}

void	CCustDispDlg::StopControl(short nCtrl)
{
	int nState;
	
	//Stop - MediaPlayer
	if (nCtrl & 0x04)
	{
		if (m_bWin98)
		{
			nState = m_MediaPlayer.GetPlayState();
			if (nState)
				m_MediaPlayer.Stop();
			if (m_MediaPlayer.IsWindowVisible()) 
			{
				m_MediaPlayer.SetFileName("");
				m_MediaPlayer.SetWindowPos(&wndTopMost, 0, 0, 0, 0, WS_EX_TOPMOST);
			}
		}
		else
		{
			HRESULT      hr;
			WMPPlayState psValue;

			hr = m_spWMPPlayer2->get_playState(&psValue);

			TCHAR   szValue[2];
			::wsprintf(szValue, _T("%d"), psValue);
			if (memcmp(szValue, _T("3"), strlen(szValue)) == 0)
			{
				m_bMediaPlay = FALSE;
				m_spWMPControls->stop();
			}

			if (m_PlayerWnd.IsWindowVisible())
				m_PlayerWnd.SetWindowPos(&wndTopMost, 0, 0, 0, 0, WS_EX_TOPMOST);
		}
	}
	//Stop - WebBrower
	if (nCtrl & 0x02)
	{
		if (m_WebBrower.IsWindowVisible())
		{
			m_WebBrower.Stop();
			m_WebBrower.Navigate(NULL, false, false, false, false); 
			m_WebBrower.SetWindowPos(&wndTopMost, 0, 0, 0, 0, WS_EX_TOPMOST);
		}
	}

	//Stop - Shockwave
	if (nCtrl & 0x01)
	{
		if (m_Shockwave.IsWindowVisible())
		{
			m_Shockwave.StopPlay();
			m_Shockwave.SetMovie("");
			m_Shockwave.SetWindowPos(NULL, 0, 0, 0, 0, WS_EX_TOPMOST); 
		}
	}
}

void	CCustDispDlg::OnEndOfStream()
{
	if (m_bMediaPlay)
	{
		// Modified By S.K.Hong 2013.11.12 [동영상완료 후 다음 동영상 재생, 한개의 동영상인 경우 재생만 처리한다.]
		if(NextControl(m_nNowIdx) == m_nNowIdx)
			m_spWMPControls->play();
		else
			SetTimer(WM_USER + 1000, 100, NULL);	
	}
		//m_spWMPControls->play();
}