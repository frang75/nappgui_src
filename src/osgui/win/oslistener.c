/*
 * NAppGUI Cross-platform C SDK
 * 2015-2026 Francisco Garcia Collado
 * MIT Licence
 * https://www.nappgui.com/en/legal/license.html
 *
 * File: oslistener.c
 *
 */

/* View listeners */

#include "oslistener.inl"
#include "osgui_win.inl"
#include "oswindow_win.inl"
#include "../oscontrol.inl"
#include "../osgui.inl"
#include "../osscrolls.inl"
#include <core/event.h>
#include <osbs/btime.h>
#include <sewer/bmem.h>
#include <sewer/cassert.h>
#include <sewer/types.h>

#if !defined(__WINDOWS__)
#error This file is only for Windows
#endif

#if !defined(_MSC_VER) || _MSC_VER > 1400
#define MAPVK_VSC MAPVK_VSC_TO_VK_EX
#else
#define MAPVK_VSC 1
#endif

/*---------------------------------------------------------------------------*/

void _oslistener_init(ViewListeners *listeners)
{
    cassert_no_null(listeners);
    bmem_zero(listeners, ViewListeners);
    listeners->enabled = TRUE;
    listeners->button = ENUM_MAX(gui_mouse_t);
}

/*---------------------------------------------------------------------------*/

void _oslistener_remove(ViewListeners *listeners)
{
    cassert_no_null(listeners);
    listener_destroy(&listeners->OnDraw);
    listener_destroy(&listeners->OnEnter);
    listener_destroy(&listeners->OnExit);
    listener_destroy(&listeners->OnMoved);
    listener_destroy(&listeners->OnDown);
    listener_destroy(&listeners->OnUp);
    listener_destroy(&listeners->OnClick);
    listener_destroy(&listeners->OnDrag);
    listener_destroy(&listeners->OnWheel);
    listener_destroy(&listeners->OnKeyDown);
    listener_destroy(&listeners->OnKeyUp);
}

/*---------------------------------------------------------------------------*/

void _oslistener_set_enabled(ViewListeners *listeners, bool_t enabled)
{
    cassert_no_null(listeners);
    listeners->enabled = enabled;
}

/*---------------------------------------------------------------------------*/

void _oslistener_draw(OSControl *sender, DCtx *ctx, const real32_t visible_x, const real32_t visible_y, const real32_t visible_width, const real32_t visible_height, ViewListeners *listeners)
{
    cassert_no_null(sender);
    cassert_no_null(listeners);
    if (listeners->OnDraw != NULL)
    {
        EvDraw params;
        params.ctx = ctx;
        params.x = visible_x;
        params.y = visible_y;
        params.width = visible_width;
        params.height = visible_height;
        listener_event(listeners->OnDraw, ekGUI_EVENT_DRAW, sender, &params, NULL, OSControl, EvDraw, void);
    }
}

/*---------------------------------------------------------------------------*/

void _oslistener_mouse_exit(OSControl *sender, ViewListeners *listeners)
{
    cassert_no_null(listeners);
    cassert(listeners->is_mouse_inside == TRUE);
    listeners->is_mouse_inside = FALSE;
    if (listeners->OnExit != NULL)
        listener_event(listeners->OnExit, ekGUI_EVENT_EXIT, sender, NULL, NULL, OSControl, void, void);
}

/*---------------------------------------------------------------------------*/

void _oslistener_mouse_moved(OSControl *sender, WPARAM event_wParam, const real32_t x, const real32_t y, const OSScrolls *scroll, ViewListeners *listeners)
{
    cassert_no_null(listeners);
    cassert_no_null(sender);
    if (listeners->enabled == TRUE)
    {
        EvMouse params;
        real32_t scale = _oswindow_scale(sender->window);
        real32_t px = x / scale;
        real32_t py = y / scale;

        if ((event_wParam & MK_LBUTTON) && listeners->button != ekGUI_MOUSE_LEFT)
            return;

        if ((event_wParam & MK_RBUTTON) && listeners->button != ekGUI_MOUSE_RIGHT)
            return;

        if ((event_wParam & MK_MBUTTON) && listeners->button != ekGUI_MOUSE_MIDDLE)
            return;

        params.x = px + (scroll ? (real32_t)_osscrolls_x_pos(scroll) : 0);
        params.y = py + (scroll ? (real32_t)_osscrolls_y_pos(scroll) : 0);
        params.lx = px;
        params.ly = py;
        params.button = listeners->button;
        params.count = 0;
        params.modifiers = _osgui_modifiers();
        params.tag = 0;

        if (listeners->button != ENUM_MAX(gui_mouse_t))
        {
            /*if (x >= 0.f && x < frame.size.width && y >= 0.f && y < frame.size.height)*/
            {
                if (listeners->OnDrag != NULL)
                    listener_event(listeners->OnDrag, ekGUI_EVENT_DRAG, sender, &params, NULL, OSControl, EvMouse, void);
            }
        }
        else
        {
            if (listeners->is_mouse_inside == FALSE)
            {
                TRACKMOUSEEVENT track;
                BOOL ok;
                listeners->is_mouse_inside = TRUE;
                track.cbSize = sizeof(TRACKMOUSEEVENT);
                track.dwFlags = /*TME_HOVER | */ TME_LEAVE;
                track.hwndTrack = sender->hwnd;
                track.dwHoverTime = HOVER_DEFAULT;
                ok = TrackMouseEvent(&track);
                cassert_unref(ok == TRUE, ok);

                if (listeners->OnEnter != NULL)
                    listener_event(listeners->OnEnter, ekGUI_EVENT_ENTER, sender, &params, NULL, OSControl, EvMouse, void);
            }
            else if (listeners->OnMoved != NULL)
            {
                listener_event(listeners->OnMoved, ekGUI_EVENT_MOVED, sender, &params, NULL, OSControl, EvMouse, void);
            }
        }
    }
}

/*---------------------------------------------------------------------------*/

void _oslistener_mouse_down(OSControl *sender, const gui_mouse_t button, const real32_t x, const real32_t y, const OSScrolls *scroll, ViewListeners *listeners)
{
    cassert_no_null(listeners);
    cassert_no_null(sender);
    if (listeners->enabled == TRUE)
    {
        real32_t scale = _oswindow_scale(sender->window);
        real32_t px = x / scale;
        real32_t py = y / scale;

        listeners->button = button;
        SetCapture(sender->hwnd);

        listeners->mouse_down_x = px;
        listeners->mouse_down_y = py;
        listeners->mouse_down_time = btime_now();

        if (listeners->OnDown != NULL)
        {
            EvMouse params;
            params.x = px + (scroll ? (real32_t)_osscrolls_x_pos(scroll) : 0);
            params.y = py + (scroll ? (real32_t)_osscrolls_y_pos(scroll) : 0);
            params.lx = px;
            params.ly = py;
            params.button = button;
            params.count = 0;
            params.modifiers = _osgui_modifiers();
            params.tag = 0;
            listener_event(listeners->OnDown, ekGUI_EVENT_DOWN, sender, &params, NULL, OSControl, EvMouse, void);
        }
    }
}

/*---------------------------------------------------------------------------*/

void _oslistener_mouse_up(OSControl *sender, const gui_mouse_t button, const real32_t x, const real32_t y, const OSScrolls *scroll, ViewListeners *listeners)
{
    cassert_no_null(listeners);
    cassert_no_null(sender);
    if (listeners->enabled == TRUE)
    {
        EvMouse params;
        real32_t scale = _oswindow_scale(sender->window);
        real32_t px = x / scale;
        real32_t py = y / scale;
        params.x = px + (scroll ? (real32_t)_osscrolls_x_pos(scroll) : 0);
        params.y = py + (scroll ? (real32_t)_osscrolls_y_pos(scroll) : 0);
        params.lx = px;
        params.ly = py;
        params.button = button;
        params.count = 0;
        params.modifiers = _osgui_modifiers();
        params.tag = 0;

        {
            BOOL ok = ReleaseCapture();
            cassert_unref(ok != 0, ok);
        }

        if (listeners->OnUp != NULL)
            listener_event(listeners->OnUp, ekGUI_EVENT_UP, sender, &params, NULL, OSControl, EvMouse, void);

        if (listeners->OnClick != NULL)
        {
            /* Milliseconds */
            uint64_t ellapsed = (btime_now() - listeners->mouse_down_time) / 1000;
            UINT max = GetDoubleClickTime();
            real32_t dx = abs_r32(px - listeners->mouse_down_x);
            real32_t dy = abs_r32(py - listeners->mouse_down_y);
            if (ellapsed < max && dx < 5 && dy < 5)
                listener_event(listeners->OnClick, ekGUI_EVENT_CLICK, sender, &params, NULL, OSControl, EvMouse, void);
        }

        listeners->button = ENUM_MAX(gui_mouse_t);
    }
}

/*---------------------------------------------------------------------------*/

static void i_wheel_point(const OSControl *sender, LPARAM lParam, real32_t *x, real32_t *y)
{
    POINTS spoint;
    POINT point;
    BOOL ok;
    real32_t scale = 0;
    cassert_no_null(sender);
    cassert_no_null(x);
    cassert_no_null(y);
    scale = _oswindow_scale(sender->window);
    spoint = MAKEPOINTS(lParam);
    point.x = spoint.x;
    point.y = spoint.y;
    ok = ScreenToClient(sender->hwnd, &point);
    cassert_unref(ok == TRUE, ok);
    *x = (real32_t)point.x / scale;
    *y = (real32_t)point.y / scale;
}

/*---------------------------------------------------------------------------*/

static real32_t i_wheel_system(const UINT param)
{
    UINT value = 3;
    if (SystemParametersInfo(param, 0, &value, 0) == FALSE)
        value = 3;
    if (value == WHEEL_PAGESCROLL)
        value = 3;
    return (real32_t)value;
}

/*---------------------------------------------------------------------------*/

void _oslistener_wheel_delta(const OSControl *sender, const UINT msg, WPARAM wParam, LPARAM lParam, const OSScrolls *scroll, real32_t *dx, real32_t *dy)
{
    int delta = GET_WHEEL_DELTA_WPARAM(wParam);
    cassert_no_null(sender);
    cassert_no_null(dx);
    cassert_no_null(dy);
    *dx = 0;
    *dy = 0;

    if (msg == WM_MOUSEWHEEL)
    {
        real32_t lines = i_wheel_system(SPI_GETWHEELSCROLLLINES);
        bool_t horizontal = FALSE;
        *dy = (real32_t)delta / (real32_t)WHEEL_DELTA * lines;

        if ((GET_KEYSTATE_WPARAM(wParam) & MK_SHIFT) != 0)
        {
            horizontal = TRUE;
        }
        else if (delta % WHEEL_DELTA == 0 && scroll != NULL)
        {
            real32_t x, y;
            i_wheel_point(sender, lParam, &x, &y);
            horizontal = _osscrolls_over_hbar(scroll, y);
        }

        if (horizontal == TRUE)
        {
            *dx = *dy;
            *dy = 0;
        }
    }
    else
    {
        real32_t chars = i_wheel_system(SPI_GETWHEELSCROLLCHARS);
        cassert(msg == WM_MOUSEHWHEEL);
        *dx = -(real32_t)delta / (real32_t)WHEEL_DELTA * chars;
    }
}

/*---------------------------------------------------------------------------*/

void _oslistener_whell(OSControl *sender, LPARAM lParam, const real32_t dx, const real32_t dy, const OSScrolls *scroll, ViewListeners *listeners)
{
    cassert_no_null(listeners);
    cassert_no_null(sender);
    if (listeners->enabled == TRUE)
    {
        if (listeners->OnWheel != NULL)
        {
            EvWheel params;
            real32_t px, py;
            i_wheel_point(sender, lParam, &px, &py);
            params.x = px;
            params.y = py;
            if (scroll != NULL)
            {
                params.x += (real32_t)_osscrolls_x_pos(scroll);
                params.y += (real32_t)_osscrolls_y_pos(scroll);
            }
            params.lx = px;
            params.ly = py;
            params.dx = dx;
            params.dy = dy;
            params.dz = 0;
            listener_event(listeners->OnWheel, ekGUI_EVENT_WHEEL, sender, &params, NULL, OSControl, EvWheel, void);
        }
    }
}

/*---------------------------------------------------------------------------*/

static bool_t i_key_event(OSControl *sender, const uint32_t type, WPARAM wParam, LPARAM lParam, Listener *listener)
{
    cassert_no_null(sender);
    cassert_unref(sender->type == ekGUI_TYPE_CUSTOMVIEW, sender);
    if (listener != NULL)
    {
        vkey_t key = ENUM_MAX(vkey_t);

        if (wParam == VK_SHIFT)
        {
            UINT scancode = (lParam & 0x00ff0000) >> 16;
            wParam = MapVirtualKey(scancode, MAPVK_VSC);
            if (wParam == VK_LSHIFT)
                key = ekKEY_LSHIFT;
            else if (wParam == VK_RSHIFT)
                key = ekKEY_RSHIFT;
        }
        else if (wParam == VK_CONTROL)
        {
            if ((lParam & 0x01000000) != 0)
                key = ekKEY_RCTRL;
            else
                key = ekKEY_LCTRL;
        }
        else if (wParam == VK_MENU)
        {
            if ((lParam & 0x01000000) != 0)
                key = ekKEY_RALT;
            else
                key = ekKEY_LALT;
        }
        else
        {
            key = _osgui_vkey((WORD)wParam);
        }

        if (key != ENUM_MAX(vkey_t))
        {
            EvKey params;
            params.key = key;
            params.modifiers = _osgui_modifiers();
            listener_event(listener, type, sender, &params, NULL, OSControl, EvKey, void);
            return TRUE;
        }
    }

    return FALSE;
}

/*---------------------------------------------------------------------------*/

bool_t _oslistener_key_down(OSControl *sender, WPARAM wParam, LPARAM lParam, ViewListeners *listeners)
{
    cassert_no_null(listeners);
    return i_key_event(sender, ekGUI_EVENT_KEYDOWN, wParam, lParam, listeners->OnKeyDown);
}

/*---------------------------------------------------------------------------*/

bool_t _oslistener_key_up(OSControl *sender, WPARAM wParam, LPARAM lParam, ViewListeners *listeners)
{
    cassert_no_null(listeners);
    return i_key_event(sender, ekGUI_EVENT_KEYUP, wParam, lParam, listeners->OnKeyUp);
}
