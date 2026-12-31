/*
 * NAppGUI Cross-platform C SDK
 * 2015-2026 Francisco Garcia Collado
 * MIT Licence
 * https://www.nappgui.com/en/legal/license.html
 *
 * File: ospanel.c
 *
 */

/* Operating System native panel */

#include "osgui_win.inl"
#include "oslistener.inl"
#include "ospanel_win.inl"
#include "oscontrol_win.inl"
#include "osbutton_win.inl"
#include "oscombo_win.inl"
#include "osdrawctrl_win.inl"
#include "osedit_win.inl"
#include "ospopup_win.inl"
#include "osslider_win.inl"
#include "osscroll_win.inl"
#include "ostabs_win.inl"
#include "ostext_win.inl"
#include "osupdown_win.inl"
#include "osstyleXP.inl"
#include "oswindow_win.inl"
#include "../osgui.inl"
#include "../ospanel.h"
#include "../ospanel.inl"
#include "../oscontrol.inl"
#include "../osscrolls.inl"
#include <draw2d/color.h>
#include <draw2d/font.h>
#include <core/arrpt.h>
#include <core/arrst.h>
#include <core/heap.h>
#include <core/strings.h>
#include <sewer/bmath.h>
#include <sewer/cassert.h>
#include <sewer/ptr.h>

#if !defined(__WINDOWS__)
#error This file is only for Windows
#endif

typedef struct _area_t Area;

struct _area_t
{
    void *obj;
    RECT rect;
    HBRUSH bgbrush;
    COLORREF bgcolor;
    HBRUSH skbrush;
    real32_t twidth;
    String *text;
};

struct _ospanel_t
{
    OSControl control;
    OSScrolls *scroll;
    HDC memhdc;
    HBITMAP dbuffer;
    uint32_t flags;
    RECT border;
    ArrSt(Area) *areas;
    ArrPt(OSControl) *children;
};

DeclSt(Area);

/*---------------------------------------------------------------------------*/

static int32_t i_GROUP_TITLE_OFFSET = 8;
static int32_t i_GROUP_TITLE_CLEAN = 3;

/*---------------------------------------------------------------------------*/

static void i_remove_area(Area *area)
{
    cassert_no_null(area);
    _oscontrol_destroy_brush(&area->bgbrush);
    _oscontrol_destroy_brush(&area->skbrush);
    str_destopt(&area->text);
}

/*---------------------------------------------------------------------------*/

static HBRUSH i_brush_from_rect(const RECT *rect, const ArrSt(Area) *areas, COLORREF *c)
{
    arrst_forback_const(area, areas, Area)
        RECT inter;
        if (IntersectRect(&inter, &area->rect, rect) == TRUE)
        {
            if (area->bgbrush != NULL)
            {
                ptr_assign(c, area->bgcolor);
                return area->bgbrush;
            }
        }
    arrst_end()
    return NULL;
}

/*---------------------------------------------------------------------------*/

static HBRUSH i_brush(OSControl *control, const ArrSt(Area) *areas, COLORREF *c)
{
    OSFrame rect;
    RECT rc;
    _oscontrol_frame(control, &rect);
    rc.left = rect.left;
    rc.right = rect.right;
    rc.top = rect.top;
    rc.bottom = rect.bottom;
    return i_brush_from_rect(&rc, areas, c);
}

/*---------------------------------------------------------------------------*/

static void i_area(HWND hwnd, HDC hdc, Area *area, const OSWindow *window)
{
    real32_t scale;
    uint32_t dpi;
    RECT prect;
    cassert_no_null(area);
    scale = _oswindow_scale(window);
    dpi = _oswindow_dpi(window);

    /* 'area->rect' is in logical screen points - converted to real pixels here, right before drawing */
    prect.left = (LONG)bmath_roundf((real32_t)area->rect.left * scale);
    prect.top = (LONG)bmath_roundf((real32_t)area->rect.top * scale);
    prect.right = (LONG)bmath_roundf((real32_t)area->rect.right * scale);
    prect.bottom = (LONG)bmath_roundf((real32_t)area->rect.bottom * scale);

    if (area->bgbrush != NULL)
    {
        FillRect(hdc, &prect, area->bgbrush);
    }
    else
    {
        HBRUSH defbrush = GetSysColorBrush(COLOR_3DFACE);
        FillRect(hdc, &prect, defbrush);
    }

    if (area->skbrush != NULL)
    {
        FrameRect(hdc, &prect, area->skbrush);
    }

    /* GroupBox drawing */
    if (area->text != NULL)
    {
        HTHEME theme = _osstyleXP_OpenTheme(hwnd, L"BUTTON");

        if (theme)
        {
            _osstyleXP_DrawThemeBackground2(theme, BP_GROUPBOX, GBS_NORMAL, hdc, &prect);

            if (str_empty(area->text) == FALSE)
            {
                real32_t mwidth = (real32_t)(area->rect.right - area->rect.left) - 2.f * (real32_t)i_GROUP_TITLE_OFFSET;
                Font *font = _osgui_create_default_font();

                /* Set the font */
                SelectObject(hdc, (HFONT)font_native_dpi(font, dpi));

                if (area->twidth < 0.f)
                {
                    real32_t theight;
                    font_extents(font, tc(area->text), -1.f, &area->twidth, &theight);
                }

                /* Erase the border line */
                {
                    HBRUSH bgbrush = area->bgbrush != NULL ? area->bgbrush : GetSysColorBrush(COLOR_3DFACE);
                    real32_t ewidth = mwidth;
                    real32_t eleft = (real32_t)area->rect.left + (real32_t)i_GROUP_TITLE_OFFSET - (real32_t)i_GROUP_TITLE_CLEAN;
                    RECT erect;

                    if (area->twidth < ewidth)
                        ewidth = area->twidth;

                    erect.left = (LONG)bmath_floorf(eleft * scale);
                    erect.top = (LONG)bmath_floorf((real32_t)area->rect.top * scale);
                    erect.right = (LONG)bmath_ceilf((eleft + ewidth + 2.f * (real32_t)i_GROUP_TITLE_CLEAN) * scale);
                    erect.bottom = erect.top + (LONG)bmath_ceilf(scale);
                    FillRect(hdc, &erect, bgbrush);
                }

                /* Draw the text */
                {
                    real32_t height = font_height(font);
                    real32_t tx = (real32_t)area->rect.left + (real32_t)i_GROUP_TITLE_OFFSET;
                    real32_t ty = (real32_t)area->rect.top - height / 2.f;
                    LONG ptx = (LONG)bmath_roundf(tx * scale);
                    LONG pty = (LONG)bmath_roundf(ty * scale);
                    LONG pmwidth = (LONG)bmath_roundf(mwidth * scale);
                    _osdrawctrl_gdi_text(hdc, theme, tc(area->text), ptx, pty, ekLEFT, ekELLIPEND, pmwidth, kCOLOR_DEFAULT, ekCTRL_STATE_NORMAL);
                }

                font_destroy(&font);
            }

            _osstyleXP_CloseTheme(theme);
        }
    }
}

/*---------------------------------------------------------------------------*/

static LRESULT CALLBACK i_WndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    OSPanel *panel = cast(GetWindowLongPtr(hwnd, GWLP_USERDATA), OSPanel);
    cassert_no_null(panel);

    switch (uMsg)
    {
    case WM_COMMAND:
    {
        OSControl *control = cast(GetWindowLongPtr((HWND)lParam, GWLP_USERDATA), OSControl);
        cassert_no_null(control);
        switch (control->type)
        {
        case ekGUI_TYPE_BUTTON:
            _osbutton_command(cast(control, OSButton), wParam, TRUE);
            break;

        case ekGUI_TYPE_EDITBOX:
            _osedit_command(cast(control, OSEdit), wParam);
            break;

        case ekGUI_TYPE_TEXTVIEW:
            _ostext_command(cast(control, OSText), wParam);
            break;

        case ekGUI_TYPE_POPUP:
            _ospopup_command(cast(control, OSPopUp), wParam);
            break;

        case ekGUI_TYPE_COMBOBOX:
            _oscombo_command(cast(control, OSCombo), wParam);
            break;

        case ekGUI_TYPE_SLIDER:
        case ekGUI_TYPE_UPDOWN:
        case ekGUI_TYPE_PROGRESS:
        case ekGUI_TYPE_WEBVIEW:
        case ekGUI_TYPE_SPLITVIEW:
        case ekGUI_TYPE_CUSTOMVIEW:
        case ekGUI_TYPE_PANEL:
        case ekGUI_TYPE_LINE:
        case ekGUI_TYPE_TABLIST:
        case ekGUI_TYPE_WINDOW:
        default:
            cassert_default(control->type);
        }

        return 0;
    }

    case WM_VSCROLL:
    case WM_HSCROLL:
        if ((HWND)lParam != NULL)
        {
            OSControl *control = cast(GetWindowLongPtr((HWND)lParam, GWLP_USERDATA), OSControl);
            if (control->type == ekGUI_TYPE_SLIDER)
                _osslider_message(cast(control, OSSlider), wParam);
        }
        else
        {
            gui_scroll_t event = _osscroll_event(wParam);
            if (event != ENUM_MAX(gui_scroll_t))
            {
                gui_orient_t orient = uMsg == WM_HSCROLL ? ekGUI_HORIZONTAL : ekGUI_VERTICAL;
                _osscrolls_event(panel->scroll, orient, event, TRUE);
            }
        }
        break;

    case WM_NCCALCSIZE:
        if (panel->flags & ekPANEL_BORDER)
            _osgui_nccalcsize(hwnd, wParam, lParam, FALSE, 0, &panel->border);
        break;

    case WM_NCPAINT:
        if (panel->flags & ekPANEL_BORDER)
        {
            bool_t focused = (bool_t)(GetFocus() == hwnd);
            _osgui_ncpaint(hwnd, focused, &panel->border, NULL);
        }
        break;

    case WM_NOTIFY:
    {
        const NMHDR *nmhdr = cast_const(lParam, NMHDR);
        OSControl *control = cast(GetWindowLongPtr(nmhdr->hwndFrom, GWLP_USERDATA), OSControl);
        if (nmhdr->code == UDN_DELTAPOS)
        {
            if (control != NULL && control->type == ekGUI_TYPE_UPDOWN)
                _osupdown_OnNotification(cast(control, OSUpDown), nmhdr, lParam);
        }
        else if (nmhdr->code == TCN_SELCHANGE)
        {
            cassert_no_null(control);
            cassert(control->type == ekGUI_TYPE_TABLIST);
            _ostabs_OnNotification(cast(control, OSTabs), nmhdr);
        }
        return 0;
    }

    /*
     * The TBS_TRANSPARENTBKGND style probably doesn't work right because you don't
     * implement WM_PRINTCLIENT in the parent.
     */
    case WM_PRINTCLIENT:
        return 0;

    case WM_CTLCOLORSTATIC:
    {
        HBRUSH defbrush = (HBRUSH)CallWindowProc(panel->control.def_wnd_proc, hwnd, uMsg, wParam, lParam);
        OSControl *control = cast(GetWindowLongPtr((HWND)lParam, GWLP_USERDATA), OSControl);
        if (control != NULL && control->type != ekGUI_TYPE_CUSTOMVIEW)
        {
            if (panel->areas != NULL)
            {
                COLORREF bgcolor;
                HBRUSH brush = i_brush(control, panel->areas, &bgcolor);
                if (brush != NULL)
                {
                    SetBkColor((HDC)wParam, bgcolor);
                    return (LRESULT)brush;
                }
            }
        }

        return (LRESULT)defbrush;
    }

    case WM_CTLCOLOREDIT:
    {
        OSControl *control = cast(GetWindowLongPtr((HWND)lParam, GWLP_USERDATA), OSControl);
        cassert_no_null(control);
        if (control->type == ekGUI_TYPE_EDITBOX)
        {
            HBRUSH defbrush = (HBRUSH)CallWindowProc(panel->control.def_wnd_proc, hwnd, uMsg, wParam, lParam);
            COLORREF color = UINT32_MAX, bgcolor = UINT32_MAX;
            HBRUSH brush = NULL;
            color = _osedit_color(cast_const(control, OSEdit));
            brush = _osedit_background_color(cast_const(control, OSEdit), &bgcolor);
            return (LRESULT)_oscontrol_ctl_color_edit((HDC)wParam, color, bgcolor, brush, defbrush);
        }

        cassert_msg(FALSE, "Unexpected control type");
        return (LRESULT)NULL;
    }

    case WM_CTLCOLORBTN:
    {
        OSControl *control = cast(GetWindowLongPtr((HWND)lParam, GWLP_USERDATA), OSControl);
        cassert_unref(control->type != ekGUI_TYPE_COMBOBOX, control);
        break;
    }

    case WM_MOUSEWHEEL:
    case WM_MOUSEHWHEEL:
        if (panel->scroll != NULL)
        {
            real32_t dx = 0, dy = 0;
            _oslistener_wheel_delta(cast(panel, OSControl), uMsg, wParam, lParam, panel->scroll, &dx, &dy);
            _osscrolls_wheel(panel->scroll, dx, dy, TRUE);
        }
        break;

    default:
        break;
    }

    {
        LRESULT res = CallWindowProc(panel->control.def_wnd_proc, hwnd, uMsg, wParam, lParam);
        if (uMsg == WM_ERASEBKGND && panel->areas != NULL)
        {
            /* 'rc' comes from GetClientRect - real pixels, used as-is for the raw GDI FillRect calls below */
            RECT rc;
            RECT rcpt;
            real32_t scale = _oswindow_scale(panel->control.window);
            uint32_t n = arrst_size(panel->areas, Area);
            GetClientRect(hwnd, &rc);

            /* points version of 'rc', only for comparing against 'area->rect' (logical screen points) */
            rcpt.left = 0;
            rcpt.top = 0;
            rcpt.right = (LONG)bmath_ceilf((real32_t)rc.right / scale);
            rcpt.bottom = (LONG)bmath_ceilf((real32_t)rc.bottom / scale);

            if (panel->scroll != NULL)
            {
                uint32_t x = _osscrolls_x_pos(panel->scroll);
                uint32_t y = _osscrolls_y_pos(panel->scroll);
                int32_t px = (int32_t)bmath_roundf((real32_t)x * scale);
                int32_t py = (int32_t)bmath_roundf((real32_t)y * scale);
                SetWindowOrgEx((HDC)wParam, (int)px, (int)py, NULL);
            }

            if (n == 1)
            {
                Area *area = arrst_get(panel->areas, 0, Area);
                if (EqualRect(&rcpt, &area->rect) == TRUE)
                {
                    i_area(hwnd, (HDC)wParam, area, panel->control.window);
                }
                else
                {
                    HBRUSH defbrush = (HBRUSH)GetClassLongPtr(hwnd, GCLP_HBRBACKGROUND);
                    FillRect((HDC)wParam, &rc, defbrush);
                    i_area(hwnd, (HDC)wParam, area, panel->control.window);
                }
            }
            else
            {
                HBRUSH defbrush = (HBRUSH)GetClassLongPtr(hwnd, GCLP_HBRBACKGROUND);
                FillRect((HDC)wParam, &rc, defbrush);
                arrst_foreach(area, panel->areas, Area)
                    i_area(hwnd, (HDC)wParam, area, panel->control.window);
                arrst_end()
            }

            if (panel->scroll != NULL)
                SetWindowOrgEx((HDC)wParam, 0, 0, NULL);
        }

        return res;
    }
}

/*---------------------------------------------------------------------------*/

OSPanel *ospanel_create(const uint32_t flags)
{
    OSPanel *panel = heap_new0(OSPanel);
    DWORD dwStyle = WS_CHILD | WS_CLIPCHILDREN | WS_CLIPSIBLINGS;

    if (flags & ekPANEL_HSCROLL)
        dwStyle |= WS_HSCROLL;

    if (flags & ekPANEL_VSCROLL)
        dwStyle |= WS_VSCROLL;

    panel->control.type = ekGUI_TYPE_PANEL;
    _oscontrol_init(cast(panel, OSControl), PARAM(dwExStyle, WS_EX_NOPARENTNOTIFY), dwStyle, kVIEW_CLASS, 0, 0, i_WndProc, kDEFAULT_PARENT_WINDOW);

    if ((flags & ekPANEL_HSCROLL) || (flags & ekPANEL_VSCROLL))
        panel->scroll = _osscrolls_create(cast(panel, OSControl), (bool_t)(flags & ekPANEL_HSCROLL) != 0, (bool_t)(flags & ekPANEL_VSCROLL) != 0);

    panel->flags = flags;
    panel->children = arrpt_create(OSControl);
    return panel;
}

/*---------------------------------------------------------------------------*/

void ospanel_destroy(OSPanel **panel)
{
    cassert_no_null(panel);
    cassert_no_null(*panel);

    if ((*panel)->memhdc != NULL)
    {
        BOOL ok = FALSE;
        cassert_no_null((*panel)->dbuffer);
        ok = DeleteDC((*panel)->memhdc);
        cassert(ok != 0);
        ok = DeleteObject((*panel)->dbuffer);
        cassert_unref(ok != 0, ok);
    }
    else
    {
        cassert((*panel)->dbuffer == NULL);
    }

    if ((*panel)->areas != NULL)
        arrst_destroy(&(*panel)->areas, i_remove_area, Area);

    if ((*panel)->scroll != NULL)
        _osscrolls_destroy(&(*panel)->scroll);

    cassert(_oscontrol_num_children(cast(*panel, OSControl)) == 0);

    if ((*panel)->children != NULL)
    {
        cassert(arrpt_size((*panel)->children, OSControl) == 0);
        arrpt_destroy(&(*panel)->children, NULL, OSControl);
    }

    _oscontrol_destroy(cast(*panel, OSControl));
    heap_delete(panel, OSPanel);
}

/*---------------------------------------------------------------------------*/

void ospanel_area(OSPanel *panel, void *obj, const char_t *group, const color_t bgcolor, const color_t skcolor, const real32_t x, const real32_t y, const real32_t width, const real32_t height)
{
    cassert_no_null(panel);
    if (obj != NULL)
    {
        Area *area = NULL;

        if (panel->areas == NULL)
            panel->areas = arrst_create(Area);

        arrst_foreach(larea, panel->areas, Area)
            if (larea->obj == obj)
            {
                area = larea;
                break;
            }
        arrst_end()

        if (area == NULL)
        {
            area = arrst_new0(panel->areas, Area);
            area->obj = obj;
        }

        area->rect.left = (LONG)x;
        area->rect.top = (LONG)y;
        area->rect.right = (LONG)(x + width);
        area->rect.bottom = (LONG)(y + height);
        _oscontrol_update_brush(bgcolor, &area->bgbrush, &area->bgcolor);
        _oscontrol_update_brush(skcolor, &area->skbrush, NULL);
        str_upd(&area->text, group);
        area->twidth = -1.f;
    }
    else
    {
        if (panel->areas != NULL)
            arrst_clear(panel->areas, i_remove_area, Area);
    }
}

/*---------------------------------------------------------------------------*/

void ospanel_scroll_get(const OSPanel *panel, real32_t *x, real32_t *y)
{
    cassert_no_null(panel);
    if (x != NULL)
    {
        if (panel->scroll != NULL)
            *x = (real32_t)_osscrolls_x_pos(panel->scroll);
        else
            *x = 0;
    }

    if (y != NULL)
    {
        if (panel->scroll != NULL)
            *y = (real32_t)_osscrolls_y_pos(panel->scroll);
        else
            *y = 0;
    }
}

/*---------------------------------------------------------------------------*/

void ospanel_scroller_size(const OSPanel *panel, real32_t *width, real32_t *height)
{
    cassert_no_null(panel);
    if (width != NULL)
        *width = (real32_t)_osscrolls_bar_width(panel->scroll, FALSE);

    if (height != NULL)
        *height = (real32_t)_osscrolls_bar_height(panel->scroll, FALSE);
}

/*---------------------------------------------------------------------------*/

void ospanel_content_size(OSPanel *panel, const real32_t width, const real32_t height, const real32_t line_width, const real32_t line_height)
{
    cassert_no_null(panel);
    _osscrolls_content_size(panel->scroll, (uint32_t)width, (uint32_t)height, (uint32_t)line_width, (uint32_t)line_height);
}

/*---------------------------------------------------------------------------*/

void ospanel_display(OSPanel *panel)
{
    cassert_no_null(panel);
    if (panel->areas != NULL)
        InvalidateRect(panel->control.hwnd, NULL, TRUE);
}

/*---------------------------------------------------------------------------*/

void ospanel_scroll_update(OSPanel *panel)
{
    unref(panel);
}

/*---------------------------------------------------------------------------*/

void ospanel_attach(OSPanel *panel, OSPanel *parent_panel)
{
    cassert_no_null(parent_panel);
    cassert(arrpt_find(parent_panel->children, cast(panel, OSControl), OSControl) == UINT32_MAX);
    arrpt_append(parent_panel->children, cast(panel, OSControl), OSControl);
    _oscontrol_attach_to_parent(cast(panel, OSControl), cast(parent_panel, OSControl));
}

/*---------------------------------------------------------------------------*/

void ospanel_detach(OSPanel *panel, OSPanel *parent_panel)
{
    uint32_t pos = UINT32_MAX;
    cassert_no_null(parent_panel);
    pos = arrpt_find(parent_panel->children, cast(panel, OSControl), OSControl);
    arrpt_delete(parent_panel->children, pos, NULL, OSControl);
    _oscontrol_detach_from_parent(cast(panel, OSControl), cast(parent_panel, OSControl));
}

/*---------------------------------------------------------------------------*/

void ospanel_visible(OSPanel *panel, const bool_t visible)
{
    _oscontrol_set_visible(cast(panel, OSControl), visible);
}

/*---------------------------------------------------------------------------*/

void ospanel_enabled(OSPanel *panel, const bool_t enabled)
{
    _oscontrol_set_enabled(cast(panel, OSControl), enabled);
}

/*---------------------------------------------------------------------------*/

void ospanel_size(const OSPanel *panel, real32_t *width, real32_t *height)
{
    _oscontrol_get_size(cast_const(panel, OSControl), width, height);
}

/*---------------------------------------------------------------------------*/

void ospanel_origin(const OSPanel *panel, real32_t *x, real32_t *y)
{
    _oscontrol_get_origin(cast_const(panel, OSControl), x, y);
}

/*---------------------------------------------------------------------------*/

void ospanel_frame(OSPanel *panel, const real32_t x, const real32_t y, const real32_t width, const real32_t height)
{
    cassert_no_null(panel);
    _oscontrol_set_frame(cast(panel, OSControl), x, y, width, height);
    if (panel->scroll != NULL)
        _osscrolls_control_size(panel->scroll, (uint32_t)width, (uint32_t)height);
}

/*---------------------------------------------------------------------------*/

OSPanel *_ospanel_create_default(void)
{
    OSPanel *panel = heap_new0(OSPanel);
    panel->control.type = ekGUI_TYPE_PANEL;
    _oscontrol_init_hidden(cast(panel, OSControl), PARAM(dwExStyle, WS_EX_NOPARENTNOTIFY), PARAM(dwStyle, WS_CHILD | WS_CLIPCHILDREN | WS_CLIPSIBLINGS), kVIEW_CLASS, 0, 0, i_WndProc, GetDesktopWindow());
    return panel;
}

/*---------------------------------------------------------------------------*/

void _ospanel_destroy_default(OSPanel **panel)
{
    ospanel_destroy(panel);
}

/*---------------------------------------------------------------------------*/

static BOOL CALLBACK i_destroy_child(HWND hwnd, LPARAM lParam)
{
    OSControl *control = cast(GetWindowLongPtr(hwnd, GWLP_USERDATA), OSControl);
    if (control != NULL)
        _oscontrol_detach_and_destroy(&control, cast(lParam, OSPanel));
    return TRUE;
}

/*---------------------------------------------------------------------------*/

void _ospanel_update_dpi(OSPanel *panel)
{
    cassert_no_null(panel);
    if (panel->areas != NULL)
    {
        arrst_foreach(area, panel->areas, Area)
            area->twidth = -1.f;
        arrst_end()
    }
}

/*---------------------------------------------------------------------------*/

void _ospanel_destroy(OSPanel **panel)
{
    cassert_no_null(panel);
    cassert_no_null(*panel);
    EnumChildWindows((*panel)->control.hwnd, i_destroy_child, (LPARAM)*panel);
    ospanel_destroy(panel);
}

/*---------------------------------------------------------------------------*/

void _ospanel_resize_double_buffer(OSPanel *panel, LONG width, LONG height)
{
    HDC hdc = NULL;
    cassert_no_null(panel);
    hdc = GetDC(panel->control.hwnd);
    if __FALSE_EXPECTED ((panel->memhdc == NULL))
    {
        cassert(panel->dbuffer == NULL);
        panel->memhdc = CreateCompatibleDC(hdc);
        cassert_no_null(panel->memhdc);
    }
    else
    {
        BOOL ok = FALSE;
        cassert(panel->dbuffer != NULL);
        ok = DeleteObject(panel->dbuffer);
        cassert_unref(ok != 0, ok);
    }

    panel->dbuffer = CreateCompatibleBitmap(hdc, (int)width, (int)height);
    cassert_no_null(panel->dbuffer);
    SelectObject(panel->memhdc, panel->dbuffer);
}

/*---------------------------------------------------------------------------*/

static BOOL CALLBACK i_draw_rect(HWND hwnd, LPARAM lParam)
{
    OSControl *control = cast(GetWindowLongPtr(hwnd, GWLP_USERDATA), OSControl);
    cassert_no_null(control);

    if (control->type != ekGUI_TYPE_PANEL)
    {
        HDC hdc = (HDC)lParam;
        RECT rect;
        GetClientRect(hwnd, &rect);
        MapWindowPoints(hwnd, GetAncestor(hwnd, GA_ROOT), (LPPOINT)&rect, 2);
        Rectangle(hdc, rect.left, rect.top, rect.right, rect.bottom);
    }

    return TRUE;
}

/*---------------------------------------------------------------------------*/

HDC _ospanel_paint_double_buffer(OSPanel *panel, const uint32_t resize_strategy, LONG *width, LONG *height)
{
    RECT rect;
    cassert_no_null(panel);
    cassert_no_null(width);
    cassert_no_null(height);

    GetClientRect(panel->control.hwnd, &rect);
    *width = rect.right - rect.left;
    *height = rect.bottom - rect.top;

    if (resize_strategy == 1 || resize_strategy == 2)
    {
        HDC hdc;
        HBRUSH hbrBkGnd;

        hdc = GetDC(panel->control.hwnd);
        hbrBkGnd = CreateSolidBrush(GetSysColor(COLOR_BTNFACE));
        FillRect(panel->memhdc, &rect, hbrBkGnd);

        if (resize_strategy == 2)
        {
            SelectObject(panel->memhdc, GetStockObject(BLACK_PEN));
            EnumChildWindows(panel->control.hwnd, i_draw_rect, (LPARAM)panel->memhdc);
        }

        ReleaseDC(panel->control.hwnd, hdc);
        DeleteObject(hbrBkGnd);
    }
    else if (resize_strategy == 3)
    {
        SendMessage(panel->control.hwnd, WM_PRINT, (WPARAM)panel->memhdc, (LPARAM)(PRF_CLIENT | PRF_NONCLIENT | PRF_CHILDREN | PRF_OWNED));
    }
    else
    {
        cassert(FALSE);
    }

    return panel->memhdc;
}

/*---------------------------------------------------------------------------*/

void _ospanel_attach_control(OSPanel *panel, OSControl *control)
{
    cassert_no_null(panel);
    cassert(arrpt_find(panel->children, control, OSControl) == UINT32_MAX);
    arrpt_append(panel->children, control, OSControl);
    _oscontrol_attach_to_parent(control, cast(panel, OSControl));
}

/*---------------------------------------------------------------------------*/

void _ospanel_detach_control(OSPanel *panel, OSControl *control)
{
    uint32_t pos = UINT32_MAX;
    cassert_no_null(panel);
    pos = arrpt_find(panel->children, control, OSControl);
    arrpt_delete(panel->children, pos, NULL, OSControl);
    _oscontrol_detach_from_parent(control, cast(panel, OSControl));
}

/*---------------------------------------------------------------------------*/

COLORREF _ospanel_background_color(OSPanel *panel, OSControl *control)
{
    if (panel->areas != NULL)
    {
        COLORREF c;
        if (i_brush(control, panel->areas, &c) != NULL)
            return c;
    }

    return GetSysColor(COLOR_3DFACE);
}

/*---------------------------------------------------------------------------*/

void _ospanel_scroll_pos(OSPanel *panel, int *scroll_x, int *scroll_y)
{
    cassert_no_null(panel);
    cassert_no_null(scroll_x);
    cassert_no_null(scroll_y);
    if (panel->scroll != NULL)
    {
        *scroll_x = (int)_osscrolls_x_pos(panel->scroll);
        *scroll_y = (int)_osscrolls_y_pos(panel->scroll);
    }
    else
    {
        *scroll_x = 0;
        *scroll_y = 0;
    }
}

/*---------------------------------------------------------------------------*/

ArrPt(OSControl) *_ospanel_children(OSPanel *panel)
{
    cassert_no_null(panel);
    return panel->children;
}

/*---------------------------------------------------------------------------*/

bool_t _ospanel_with_scroll(const OSPanel *panel)
{
    cassert_no_null(panel);
    return (bool_t)(panel->scroll != NULL);
}

/*---------------------------------------------------------------------------*/

void _ospanel_scroll(OSPanel *panel, const int32_t x, const int32_t y)
{
    cassert_no_null(panel);
    if (panel->scroll != NULL)
    {
        uint32_t px = UINT32_MAX;
        uint32_t py = UINT32_MAX;
        if (x != INT32_MAX)
            px = (uint32_t)x;
        if (y != INT32_MAX)
            py = (uint32_t)y;
        _osscrolls_set(panel->scroll, px, py, TRUE);
    }
}

/*---------------------------------------------------------------------------*/

void _ospanel_scroll_frame(const OSPanel *panel, OSFrame *rect)
{
    uint32_t x, y, w, h;
    cassert_no_null(panel);
    cassert_no_null(rect);
    _osscrolls_visible_area(panel->scroll, &x, &y, &w, &h);
    rect->left = (int32_t)x;
    rect->top = (int32_t)y;
    rect->right = (int32_t)(x + w);
    rect->bottom = (int32_t)(y + h);
}

/*---------------------------------------------------------------------------*/

void _ospanel_scroll_max(const OSPanel *panel, int32_t *x, int32_t *y)
{
    uint32_t max_x, max_y;
    cassert_no_null(panel);
    cassert_no_null(x);
    cassert_no_null(y);
    _osscrolls_max(panel->scroll, &max_x, &max_y);
    *x = (int32_t)max_x;
    *y = (int32_t)max_y;
}
