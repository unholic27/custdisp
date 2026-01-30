// WMPEventListener.h: interface for the CWMPEventListener class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_WMPEVENTLISTENER_H__E9F58E84_5A76_4B57_886F_31413D39FD42__INCLUDED_)
#define AFX_WMPEVENTLISTENER_H__E9F58E84_5A76_4B57_886F_31413D39FD42__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "wmpids.h"
#include "wmp.h"

class CWMPEventListener : 
    public CComObjectRootEx<CComSingleThreadModel>,
    public IWMPEvents,
    public _WMPOCXEvents
//    public IWMPEvents]
{
public:
	CWMPEventListener();
	virtual ~CWMPEventListener();


	CDialog *m_pMainDlg;

	// IUnknown methods:
	virtual HRESULT STDMETHODCALLTYPE QueryInterface( 
		/* [in] */ REFIID riid,
		/* [iid_is][out] */ void __RPC_FAR *__RPC_FAR *ppvObject)
	{
		*ppvObject = (void*)this;
		return 0;
	}
        
    virtual ULONG STDMETHODCALLTYPE AddRef( void) 
	{
		return 1;
	}
	
	virtual ULONG STDMETHODCALLTYPE Release( void)
	{
		return 1;
	}


	// IDispatch methods:

	STDMETHOD(GetIDsOfNames)(	REFIID				riid, 
								OLECHAR FAR *FAR	*rgszNames,
								unsigned int		cNames, 
								LCID				lcid, 
								DISPID FAR			*rgDispId )	
	{ 
		return( E_NOTIMPL ); 
	}

	STDMETHOD(GetTypeInfo)(		unsigned int		iTInfo, 
								LCID				lcid, 
								ITypeInfo FAR *FAR	*ppTInfo )														
	{ 
		return( E_NOTIMPL ); 
	}

	STDMETHOD(GetTypeInfoCount)(unsigned int FAR	*pctinfo )
	{ 
		return( E_NOTIMPL ); 
	}

	STDMETHOD(Invoke)(			DISPID				dispIdMember,	  
								REFIID				riid,			  
								LCID				lcid,				
								WORD				wFlags,			  
								DISPPARAMS FAR		*pDispParams,  
								VARIANT FAR			*pVarResult,  
								EXCEPINFO FAR		*pExcepInfo,  
								unsigned int FAR	*puArgErr );
	
    // IWMPEvents methods
    void STDMETHODCALLTYPE OpenStateChange( long NewState );
    void STDMETHODCALLTYPE PlayStateChange( long NewState );
    void STDMETHODCALLTYPE AudioLanguageChange( long LangID );
    void STDMETHODCALLTYPE StatusChange();
    void STDMETHODCALLTYPE ScriptCommand( BSTR scType, BSTR Param );
    void STDMETHODCALLTYPE NewStream();
    void STDMETHODCALLTYPE Disconnect( long Result );
    void STDMETHODCALLTYPE Buffering( VARIANT_BOOL Start );
    void STDMETHODCALLTYPE Error();
    void STDMETHODCALLTYPE Warning( long WarningType, long Param, BSTR Description );
    void STDMETHODCALLTYPE EndOfStream( long Result );
    void STDMETHODCALLTYPE PositionChange( double oldPosition, double newPosition);
    void STDMETHODCALLTYPE MarkerHit( long MarkerNum );
    void STDMETHODCALLTYPE DurationUnitChange( long NewDurationUnit );
    void STDMETHODCALLTYPE CdromMediaChange( long CdromNum );
    void STDMETHODCALLTYPE PlaylistChange( IDispatch * Playlist, WMPPlaylistChangeEventType change );
    void STDMETHODCALLTYPE CurrentPlaylistChange( WMPPlaylistChangeEventType change );
    void STDMETHODCALLTYPE CurrentPlaylistItemAvailable( BSTR bstrItemName );
    void STDMETHODCALLTYPE MediaChange( IDispatch * Item );
    void STDMETHODCALLTYPE CurrentMediaItemAvailable( BSTR bstrItemName );
    void STDMETHODCALLTYPE CurrentItemChange( IDispatch *pdispMedia);
    void STDMETHODCALLTYPE MediaCollectionChange();
    void STDMETHODCALLTYPE MediaCollectionAttributeStringAdded( BSTR bstrAttribName,  BSTR bstrAttribVal );
    void STDMETHODCALLTYPE MediaCollectionAttributeStringRemoved( BSTR bstrAttribName,  BSTR bstrAttribVal );
    void STDMETHODCALLTYPE MediaCollectionAttributeStringChanged( BSTR bstrAttribName, BSTR bstrOldAttribVal, BSTR bstrNewAttribVal);
    void STDMETHODCALLTYPE PlaylistCollectionChange();
    void STDMETHODCALLTYPE PlaylistCollectionPlaylistAdded( BSTR bstrPlaylistName);
    void STDMETHODCALLTYPE PlaylistCollectionPlaylistRemoved( BSTR bstrPlaylistName);
    void STDMETHODCALLTYPE PlaylistCollectionPlaylistSetAsDeleted( BSTR bstrPlaylistName, VARIANT_BOOL varfIsDeleted);
    void STDMETHODCALLTYPE ModeChange( BSTR ModeName, VARIANT_BOOL NewValue);
    void STDMETHODCALLTYPE MediaError( IDispatch * pMediaObject);
    void STDMETHODCALLTYPE OpenPlaylistSwitch( IDispatch *pItem );
    void STDMETHODCALLTYPE DomainChange( BSTR strDomain);
    void STDMETHODCALLTYPE SwitchedToPlayerApplication();
    void STDMETHODCALLTYPE SwitchedToControl();
    void STDMETHODCALLTYPE PlayerDockedStateChange();
    void STDMETHODCALLTYPE PlayerReconnect();
    void STDMETHODCALLTYPE Click( short nButton, short nShiftState, long fX, long fY );
    void STDMETHODCALLTYPE DoubleClick( short nButton, short nShiftState, long fX, long fY );
    void STDMETHODCALLTYPE KeyDown( short nKeyCode, short nShiftState );
    void STDMETHODCALLTYPE KeyPress( short nKeyAscii );
    void STDMETHODCALLTYPE KeyUp( short nKeyCode, short nShiftState );
    void STDMETHODCALLTYPE MouseDown( short nButton, short nShiftState, long fX, long fY );
    void STDMETHODCALLTYPE MouseMove( short nButton, short nShiftState, long fX, long fY );
    void STDMETHODCALLTYPE MouseUp( short nButton, short nShiftState, long fX, long fY );
};

#endif // !defined(AFX_WMPEVENTLISTENER_H__E9F58E84_5A76_4B57_886F_31413D39FD42__INCLUDED_)

typedef CComObject<CWMPEventListener> CComWMPEventDispatch;

