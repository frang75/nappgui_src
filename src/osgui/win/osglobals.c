/*
 * NAppGUI Cross-platform C SDK
 * 2015-2026 Francisco Garcia Collado
 * MIT Licence
 * https://www.nappgui.com/en/legal/license.html
 *
 * File: osglobals.c
 *
 */

/* Operating System native screen */

#include "osgui_win.inl"
#include "oswindow_win.inl"
#include "osimg.inl"
#include "../osglobals.h"
#include <core/heap.h>
#include <sewer/bmath.h>
#include <sewer/cassert.h>
#include <sewer/unicode.h>

#if !defined(__WINDOWS__)
#error This file is only for Windows
#endif

static bool_t i_DPI_AWARE = TRUE;

/*---------------------------------------------------------------------------*/

device_t osglobals_device(const void *non_used)
{
    cassert(FALSE);
    cassert_unref(non_used == NULL, non_used);
    return ekDESKTOP;
}

/*---------------------------------------------------------------------------*/

void osglobals_dpi_aware(void *non_used, const bool_t aware)
{
    unref(non_used);
    i_DPI_AWARE = aware;
}

/*---------------------------------------------------------------------------*/

bool_t _osgui_dpi_aware(void)
{
    return i_DPI_AWARE;
}

/*---------------------------------------------------------------------------*/

color_t osglobals_color(const syscolor_t *color)
{
    cassert_no_null(color);

    switch (*color)
    {
    case ekSYSCOLOR_DARKMODE:
    {
        uint32_t c = GetSysColor(COLOR_3DFACE);
        real32_t r = (real32_t)((uint8_t)(c) / 255.f);
        real32_t g = (real32_t)((uint8_t)(c >> 8) / 255.f);
        real32_t b = (real32_t)((uint8_t)(c >> 16) / 255.f);
        return (.21f * r + .72f * g + .07f * b) < .5f ? TRUE : FALSE;
    }

    case ekSYSCOLOR_LABEL:
        return GetSysColor(COLOR_BTNTEXT) | (uint32_t)(255 << 24);

    case ekSYSCOLOR_VIEW:
        return GetSysColor(COLOR_3DFACE) | (uint32_t)(255 << 24);

    case ekSYSCOLOR_LINE:
        return GetSysColor(COLOR_SCROLLBAR) | (uint32_t)(255 << 24);

    case ekSYSCOLOR_LINK:
        return GetSysColor(COLOR_HOTLIGHT) | (uint32_t)(255 << 24);

    case ekSYSCOLOR_BORDER:
        return GetSysColor(COLOR_ACTIVEBORDER) | (uint32_t)(255 << 24);

    case ekSYSCOLOR_ACCENT:
        return GetSysColor(COLOR_HIGHLIGHT) | (uint32_t)(255 << 24);

    default:
        cassert_default(*color);
    }

    return 0;
}

/*---------------------------------------------------------------------------*/

void osglobals_resolution(const void *non_used, real32_t *width, real32_t *height)
{
    real32_t scale;
    unref(non_used);
    cassert_no_null(width);
    cassert_no_null(height);
    scale = (real32_t)_osgui_dpi_for_primary_monitor() / (real32_t)USER_DEFAULT_SCREEN_DPI;
    *width = bmath_roundf((real32_t)GetSystemMetrics(SM_CXSCREEN) / scale);
    *height = bmath_roundf((real32_t)GetSystemMetrics(SM_CYSCREEN) / scale);
}

/*---------------------------------------------------------------------------*/

void osglobals_workarea(const void *non_used, real32_t *x, real32_t *y, real32_t *width, real32_t *height)
{
    RECT rcWork;
    unref(non_used);
    cassert_no_null(x);
    cassert_no_null(y);
    cassert_no_null(width);
    cassert_no_null(height);
    if (SystemParametersInfo(SPI_GETWORKAREA, 0, &rcWork, 0))
    {
        real32_t scale = (real32_t)_osgui_dpi_for_primary_monitor() / (real32_t)USER_DEFAULT_SCREEN_DPI;
        *x = bmath_roundf((real32_t)rcWork.left / scale);
        *y = bmath_roundf((real32_t)rcWork.top / scale);
        *width = bmath_roundf((real32_t)(rcWork.right - rcWork.left) / scale);
        *height = bmath_roundf((real32_t)(rcWork.bottom - rcWork.top) / scale);
    }
}

/*---------------------------------------------------------------------------*/

void osglobals_mouse_position(const void *non_used, real32_t *x, real32_t *y)
{
    POINT pt = {0};
    BOOL ok = FALSE;
    real32_t scale;
    unref(non_used);
    cassert_no_null(x);
    cassert_no_null(y);
    ok = GetCursorPos(&pt);
    cassert_unref(ok != 0, ok);
    scale = (real32_t)_osgui_dpi_for_primary_monitor() / (real32_t)USER_DEFAULT_SCREEN_DPI;
    *x = (real32_t)pt.x / scale;
    *y = (real32_t)pt.y / scale;
}

/*---------------------------------------------------------------------------*/

Cursor *osglobals_cursor(const gui_cursor_t cursor, const Image *image, const real32_t hot_x, const real32_t hot_y)
{
    HCURSOR hcursor = NULL;
    switch (cursor)
    {
    case ekGUI_CURSOR_ARROW:
        hcursor = LoadCursor(NULL, IDC_ARROW);
        break;
    case ekGUI_CURSOR_HAND:
        hcursor = LoadCursor(NULL, IDC_HAND);
        break;
    case ekGUI_CURSOR_IBEAM:
        hcursor = LoadCursor(NULL, IDC_IBEAM);
        break;
    case ekGUI_CURSOR_CROSS:
        hcursor = LoadCursor(NULL, IDC_CROSS);
        break;
    case ekGUI_CURSOR_SIZEWE:
        hcursor = LoadCursor(NULL, IDC_SIZEWE);
        break;
    case ekGUI_CURSOR_SIZENS:
        hcursor = LoadCursor(NULL, IDC_SIZENS);
        break;
    case ekGUI_CURSOR_USER:
        hcursor = _osimg_hcursor(image, (uint32_t)hot_x, (uint32_t)hot_y);
        break;
    default:
        cassert_default(cursor);
    }

    heap_auditor_add("HCURSOR");
    return (Cursor *)hcursor;
}

/*---------------------------------------------------------------------------*/

void osglobals_cursor_destroy(Cursor **cursor)
{
    BOOL ret;
    cassert_no_null(cursor);
    cassert_no_null(*cursor);
    ret = DestroyCursor((HCURSOR)*cursor);
    cassert_unref(ret != 0, ret);
    heap_auditor_delete("HCURSOR");
    *cursor = NULL;
}

/*---------------------------------------------------------------------------*/

void osglobals_value(const uint32_t index, void *value)
{
    cassert_no_null(value);
    switch (index)
    {
    case 0:
        *cast(value, uint32_t) = (uint32_t)GetSystemMetrics(SM_CXVSCROLL);
        break;
    case 1:
        *cast(value, uint32_t) = (uint32_t)GetSystemMetrics(SM_CXHSCROLL);
        break;
    default:
        cassert_default(index);
    }
}

/*---------------------------------------------------------------------------*/

void osglobals_transitions(void *nonused, const real64_t prtime, const real64_t crtime)
{
    unref(nonused);
    unref(prtime);
    unref(crtime);
}

/*---------------------------------------------------------------------------*/

void osglobals_OnIdle(void *nonused, Listener *listener)
{
    unref(nonused);
    _oswindow_OnIdle(listener);
}
