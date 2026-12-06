/////////////////////////////////////////////////////////////////////////////
// Name:        wx/wasm/popupwin.h
// Purpose:
// Author:      Adam Hilss
// Copyright:   (c) 2019 Adam Hilss
// Licence:     LGPL v2
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_WASM_POPUPWIN_H_
#define _WX_WASM_POPUPWIN_H_

//-----------------------------------------------------------------------------
// wxPopUpWindow
//-----------------------------------------------------------------------------

class WXDLLIMPEXP_CORE wxPopupWindow: public wxPopupWindowBase
{
public:
    wxPopupWindow() { }
    wxPopupWindow(wxWindow *parent, int flags = wxBORDER_NONE)
        { (void)Create(parent, flags); }
    virtual ~wxPopupWindow();

    bool Create(wxWindow *parent, int flags = wxBORDER_NONE);

    virtual wxString GetCSSClassList() const wxOVERRIDE {
      return wxNonOwnedWindow::GetCSSClassList() + " popup";
    }

protected:
    // Keep the popup on the display, as a desktop window manager does: a
    // combo list as wide as a combo that already sticks out of the browser
    // window was placed half off-screen (wxComboCtrl tries left and right
    // alignment, both overflow).
    virtual void DoMoveWindow(int x, int y, int width, int height) wxOVERRIDE;

    wxDECLARE_DYNAMIC_CLASS(wxPopupWindow);
};

#endif // _WX_WASM_POPUPWIN_H_
