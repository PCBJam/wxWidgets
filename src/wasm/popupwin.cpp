
/////////////////////////////////////////////////////////////////////////////
// Name:        wx/wasm/popupwin.cpp
// Purpose:     wxPopupWindow implementation
// Author:      Adam Hilss
// Copyright:   (c) 2022 Adam Hilss
// Licence:     LGPL v2
/////////////////////////////////////////////////////////////////////////////

#include "wx/wxprec.h"

#include "wx/app.h"
#include "wx/wasm/private/display.h"
#include "wx/popupwin.h"
#include "wx/display.h"

#ifndef WX_PRECOMP
#endif //WX_PRECOMP

// ----------------------------------------------------------------------------
// wxPopupWindow
// ----------------------------------------------------------------------------

wxPopupWindow::~wxPopupWindow()
{
}

bool wxPopupWindow::Create(wxWindow *parent, int flags)
{
    if (!wxNonOwnedWindow::Create(parent, -1, wxDefaultPosition, wxDefaultSize, flags, wxT("popup")))
    {
        return false;
    }

    Hide();

    return true;
}

void wxPopupWindow::DoMoveWindow(int x, int y, int width, int height)
{
    const wxRect disp = wxDisplay(this).GetGeometry();

    if ( width <= disp.width && x + width > disp.GetRight() + 1 )
        x = disp.GetRight() + 1 - width;
    if ( x < disp.x )
        x = disp.x;
    if ( height <= disp.height && y + height > disp.GetBottom() + 1 )
        y = disp.GetBottom() + 1 - height;
    if ( y < disp.y )
        y = disp.y;

    wxPopupWindowBase::DoMoveWindow(x, y, width, height);
}
