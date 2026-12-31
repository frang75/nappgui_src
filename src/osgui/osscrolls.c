/*
 * NAppGUI Cross-platform C SDK
 * 2015-2026 Francisco Garcia Collado
 * MIT Licence
 * https://www.nappgui.com/en/legal/license.html
 *
 * File: osscrolls.c
 *
 */

/* Scrollbars management in control */

#include "osscrolls.inl"
#include "osscroll.inl"
#include "oscontrol.inl"
#include <core/event.h>
#include <core/heap.h>
#include <sewer/cassert.h>
#include <sewer/ptr.h>

struct _osscrolls_t
{
    OSControl *control;
    Listener *OnScroll;
    OSScroll *hscroll;
    OSScroll *vscroll;
    bool_t hvisible;
    bool_t vvisible;
    uint32_t view_width;
    uint32_t view_height;
    uint32_t avail_width;
    uint32_t avail_height;
    uint32_t content_width;
    uint32_t content_height;
    uint32_t line_width;
    uint32_t line_height;
    real32_t hacc;
    real32_t vacc;
};

/*---------------------------------------------------------------------------*/

OSScrolls *_osscrolls_create(OSControl *control, const bool_t horizontal, const bool_t vertical)
{
    OSScrolls *scroll = heap_new0(OSScrolls);
    cassert_no_null(control);
    cassert(horizontal == TRUE || vertical == TRUE);
    scroll->control = control;

    if (horizontal == TRUE)
        scroll->hscroll = _osscroll_horizontal(control);

    if (vertical == TRUE)
        scroll->vscroll = _osscroll_vertical(control);

    scroll->hvisible = TRUE;
    scroll->vvisible = TRUE;
    return scroll;
}

/*---------------------------------------------------------------------------*/

OSScroll *_osscrolls_horizontal(OSScrolls *scroll)
{
    cassert_no_null(scroll);
    return scroll->hscroll;
}

/*---------------------------------------------------------------------------*/

OSScroll *_osscrolls_vertical(OSScrolls *scroll)
{
    cassert_no_null(scroll);
    return scroll->vscroll;
}

/*---------------------------------------------------------------------------*/

void _osscrolls_destroy(OSScrolls **scroll)
{
    cassert_no_null(scroll);
    cassert_no_null(*scroll);

    if ((*scroll)->hscroll != NULL)
        _osscroll_destroy(&(*scroll)->hscroll, (*scroll)->control);

    if ((*scroll)->vscroll != NULL)
        _osscroll_destroy(&(*scroll)->vscroll, (*scroll)->control);

    listener_destroy(&(*scroll)->OnScroll);
    heap_delete(scroll, OSScrolls);
}

/*---------------------------------------------------------------------------*/

void _osscrolls_OnScroll(OSScrolls *scroll, Listener *listener)
{
    cassert_no_null(scroll);
    listener_update(&scroll->OnScroll, listener);
}

/*---------------------------------------------------------------------------*/

void _osscrolls_visible_area(OSScrolls *scroll, uint32_t *x, uint32_t *y, uint32_t *width, uint32_t *height)
{
    cassert_no_null(scroll);
    if (scroll->hscroll != NULL)
    {
        uint32_t pos = _osscroll_pos(scroll->hscroll);
        ptr_assign(x, pos);
    }
    else
    {
        ptr_assign(x, 0);
    }

    if (scroll->vscroll != NULL)
    {
        uint32_t pos = _osscroll_pos(scroll->vscroll);
        ptr_assign(y, pos);
    }
    else
    {
        ptr_assign(y, 0);
    }

    ptr_assign(width, scroll->view_width);
    ptr_assign(height, scroll->view_height);
}

/*---------------------------------------------------------------------------*/

void _osscrolls_max(const OSScrolls *scroll, uint32_t *x, uint32_t *y)
{
    cassert_no_null(scroll);
    cassert_no_null(x);
    cassert_no_null(y);
    if (scroll->content_width > scroll->avail_width)
        *x = scroll->content_width - scroll->avail_width;
    else
        *x = 0;

    if (scroll->content_height > scroll->avail_height)
        *y = scroll->content_height - scroll->avail_height;
    else
        *y = 0;
}

/*---------------------------------------------------------------------------*/

void _osscrolls_avail_size(const OSScrolls *scroll, uint32_t *width, uint32_t *height)
{
    cassert_no_null(scroll);

    if (scroll->hscroll != NULL)
    {
        ptr_assign(width, scroll->avail_width);
    }
    else
    {
        ptr_assign(width, scroll->view_width);
    }

    if (scroll->vscroll != NULL)
    {
        ptr_assign(height, scroll->avail_height);
    }
    else
    {
        ptr_assign(height, scroll->view_height);
    }
}

/*---------------------------------------------------------------------------*/

uint32_t _osscrolls_x_pos(const OSScrolls *scroll)
{
    cassert_no_null(scroll);
    if (scroll->hscroll != NULL)
        return _osscroll_pos(scroll->hscroll);
    return 0;
}

/*---------------------------------------------------------------------------*/

uint32_t _osscrolls_y_pos(const OSScrolls *scroll)
{
    cassert_no_null(scroll);
    if (scroll->vscroll != NULL)
        return _osscroll_pos(scroll->vscroll);
    return 0;
}

/*---------------------------------------------------------------------------*/

uint32_t _osscrolls_bar_width(const OSScrolls *scroll, const bool_t check_if_visible)
{
    if (check_if_visible == TRUE)
    {
        cassert_no_null(scroll);
        if (scroll->vscroll != NULL)
        {
            if (scroll->vvisible == TRUE && scroll->content_height > scroll->view_height)
                return _osscroll_bar_width(scroll->vscroll);
        }

        return 0;
    }
    else
    {
        return _osscroll_bar_width(scroll->vscroll);
    }
}

/*---------------------------------------------------------------------------*/

uint32_t _osscrolls_bar_height(const OSScrolls *scroll, const bool_t check_if_visible)
{
    if (check_if_visible == TRUE)
    {
        cassert_no_null(scroll);
        if (scroll->hscroll != NULL)
        {
            if (scroll->hvisible == TRUE && scroll->content_width > scroll->view_width)
                return _osscroll_bar_height(scroll->hscroll);
        }

        return 0;
    }
    else
    {
        return _osscroll_bar_height(scroll->hscroll);
    }
}

/*---------------------------------------------------------------------------*/

uint32_t _osscrolls_bar_reserve_width(OSScrolls *scroll)
{
    cassert_no_null(scroll);
    _osscrolls_resync(scroll);

    if (scroll->vscroll != NULL)
    {
        if (scroll->vvisible == TRUE && scroll->content_height > scroll->view_height)
        {
            if (_osscroll_overlay(scroll->vscroll) == TRUE)
                return 0;

            return _osscroll_bar_width(scroll->vscroll);
        }
    }

    return 0;
}

/*---------------------------------------------------------------------------*/

uint32_t _osscrolls_bar_reserve_height(OSScrolls *scroll)
{
    cassert_no_null(scroll);
    _osscrolls_resync(scroll);

    if (scroll->hscroll != NULL)
    {
        if (scroll->hvisible == TRUE && scroll->content_width > scroll->view_width)
        {
            if (_osscroll_overlay(scroll->hscroll) == TRUE)
                return 0;

            return _osscroll_bar_height(scroll->hscroll);
        }
    }

    return 0;
}

/*---------------------------------------------------------------------------*/

static bool_t i_scroll_to(OSScrolls *scroll, OSScroll *sbar, const gui_orient_t orient, const gui_scroll_t event, const uint32_t curpos, const uint32_t newpos, const bool_t update_children)
{
    uint32_t pos = newpos;
    cassert_no_null(scroll);

    if (scroll->OnScroll != NULL)
    {
        EvScroll p;
        real32_t r = (real32_t)pos;
        gui_type_t type = _oscontrol_type(scroll->control);
        p.orient = orient;
        p.scroll = event;
        p.cpos = (real32_t)curpos;

        if (type == ekGUI_TYPE_PANEL)
        {
            listener_event(scroll->OnScroll, ekGUI_EVENT_SCROLL, cast(scroll->control, OSPanel), &p, &r, OSPanel, EvScroll, real32_t);
        }
        else
        {
            cassert(type == ekGUI_TYPE_CUSTOMVIEW);
            listener_event(scroll->OnScroll, ekGUI_EVENT_SCROLL, cast(scroll->control, OSView), &p, &r, OSView, EvScroll, real32_t);
        }

        pos = (uint32_t)r;
    }

    if (curpos != pos)
    {
        _osscroll_set_pos(sbar, pos);
        if (update_children == TRUE)
        {
            int32_t incr_x = 0;
            int32_t incr_y = 0;

            switch (orient)
            {
            case ekGUI_HORIZONTAL:
                incr_x = (int32_t)curpos - (int32_t)pos;
                break;
            case ekGUI_VERTICAL:
                incr_y = (int32_t)curpos - (int32_t)pos;
                break;
            default:
                cassert_default(orient);
            }

            _osscroll_control_scroll(scroll->control, incr_x, incr_y);
        }

        return TRUE;
    }

    return FALSE;
}

/*---------------------------------------------------------------------------*/

bool_t _osscrolls_event(OSScrolls *scroll, const gui_orient_t orient, const gui_scroll_t event, const bool_t update_children)
{
    OSScroll *sbar = NULL;
    uint32_t step = 0;
    uint32_t page = 0;
    uint32_t max = 0;

    cassert_no_null(scroll);
    cassert_no_null(scroll->control);
    scroll->hacc = 0;
    scroll->vacc = 0;

    switch (orient)
    {
    case ekGUI_HORIZONTAL:
        sbar = scroll->hscroll;
        step = scroll->line_width;
        page = scroll->avail_width;
        max = (scroll->content_width > scroll->avail_width) ? (scroll->content_width - scroll->avail_width) : 0;
        break;
    case ekGUI_VERTICAL:
        sbar = scroll->vscroll;
        step = scroll->line_height;
        page = scroll->avail_height;
        max = (scroll->content_height > scroll->avail_height) ? (scroll->content_height - scroll->avail_height) : 0;
        break;
    default:
        cassert_default(orient);
    }

    if (max > 0 && sbar != NULL)
    {
        uint32_t curpos = _osscroll_pos(sbar);
        uint32_t pos = curpos;

        switch (event)
        {
        case ekGUI_SCROLL_BEGIN:
            pos = 0;
            break;

        case ekGUI_SCROLL_END:
            pos = max;
            break;

        case ekGUI_SCROLL_STEP_LEFT:
            if (pos > step)
                pos -= step;
            else
                pos = 0;
            break;

        case ekGUI_SCROLL_STEP_RIGHT:
            pos += step;
            if (pos > max)
                pos = max;
            break;

        case ekGUI_SCROLL_PAGE_LEFT:
            if (pos > page)
                pos -= page;
            else
                pos = 0;
            break;

        case ekGUI_SCROLL_PAGE_RIGHT:
            pos += page;
            if (pos > max)
                pos = max;
            break;

        case ekGUI_SCROLL_THUMB:
            pos = _osscroll_trackpos(sbar);
            break;

        default:
            cassert_default(event);
        }

        return i_scroll_to(scroll, sbar, orient, event, curpos, pos, update_children);
    }

    return FALSE;
}

/*---------------------------------------------------------------------------*/

static bool_t i_wheel(OSScrolls *scroll, const gui_orient_t orient, const real32_t delta, const bool_t update_children)
{
    OSScroll *sbar = NULL;
    real32_t *acc = NULL;
    uint32_t line = 0;
    uint32_t max = 0;

    cassert_no_null(scroll);

    switch (orient)
    {
    case ekGUI_HORIZONTAL:
        sbar = scroll->hscroll;
        acc = &scroll->hacc;
        line = scroll->line_width;
        if (scroll->content_width > scroll->avail_width)
            max = scroll->content_width - scroll->avail_width;
        break;
    case ekGUI_VERTICAL:
        sbar = scroll->vscroll;
        acc = &scroll->vacc;
        line = scroll->line_height;
        if (scroll->content_height > scroll->avail_height)
            max = scroll->content_height - scroll->avail_height;
        break;
    default:
        cassert_default(orient);
    }

    if (sbar != NULL && max > 0)
    {
        if (delta != 0)
        {
            uint32_t curpos = _osscroll_pos(sbar);
            real32_t px = *acc - delta * (real32_t)line;
            int32_t move = (int32_t)px;
            int32_t pos = (int32_t)curpos + move;
            *acc = px - (real32_t)move;

            if (pos <= 0)
            {
                pos = 0;
                *acc = 0;
            }
            else if (pos >= (int32_t)max)
            {
                pos = (int32_t)max;
                *acc = 0;
            }

            return i_scroll_to(scroll, sbar, orient, ekGUI_SCROLL_THUMB, curpos, (uint32_t)pos, update_children);
        }
    }
    else
    {
        *acc = 0;
    }

    return FALSE;
}

/*---------------------------------------------------------------------------*/

bool_t _osscrolls_wheel(OSScrolls *scroll, const real32_t dx, const real32_t dy, const bool_t update_children)
{
    bool_t hmoved = i_wheel(scroll, ekGUI_HORIZONTAL, dx, update_children);
    bool_t vmoved = i_wheel(scroll, ekGUI_VERTICAL, dy, update_children);
    return (bool_t)(hmoved == TRUE || vmoved == TRUE);
}

/*---------------------------------------------------------------------------*/

bool_t _osscrolls_over_hbar(const OSScrolls *scroll, const real32_t y)
{
    uint32_t height = 0;
    cassert_no_null(scroll);
    height = _osscrolls_bar_height(scroll, TRUE);
    if (height > 0)
        return (bool_t)(y >= (real32_t)(scroll->view_height - height));
    return FALSE;
}

/*---------------------------------------------------------------------------*/

void _osscrolls_set(OSScrolls *scroll, const uint32_t x, const uint32_t y, const bool_t update_children)
{
    uint32_t px = x;
    uint32_t py = y;
    int32_t incr_x = 0;
    int32_t incr_y = 0;

    cassert_no_null(scroll);
    scroll->hacc = 0;
    scroll->vacc = 0;

    if (px != UINT32_MAX)
    {
        uint32_t max = 0;
        if (scroll->content_width > scroll->avail_width)
            max = scroll->content_width - scroll->avail_width;
        if (px > max)
            px = max;
    }

    if (py != UINT32_MAX)
    {
        uint32_t max = 0;
        if (scroll->content_height > scroll->avail_height)
            max = scroll->content_height - scroll->avail_height;
        if (py > max)
            py = max;
    }

    if (px != UINT32_MAX && scroll->hscroll != NULL)
    {
        uint32_t pos = _osscroll_pos(scroll->hscroll);
        if (pos != px)
        {
            _osscroll_set_pos(scroll->hscroll, px);
            incr_x = (int32_t)pos - (int32_t)px;
        }
    }

    if (py != UINT32_MAX && scroll->vscroll != NULL)
    {
        uint32_t pos = _osscroll_pos(scroll->vscroll);
        if (pos != py)
        {
            _osscroll_set_pos(scroll->vscroll, py);
            incr_y = (int32_t)pos - (int32_t)py;
        }
    }

    if (update_children == TRUE)
    {
        if (incr_x != 0 || incr_y != 0)
            _osscroll_control_scroll(scroll->control, incr_x, incr_y);
    }
}

/*---------------------------------------------------------------------------*/

static bool_t i_overflow(const bool_t visible, const uint32_t visible_size, const uint32_t total_size)
{
    return (bool_t)(visible == TRUE && visible_size > 0 && visible_size < total_size);
}

/*---------------------------------------------------------------------------*/

static void i_config(OSScroll *scroll, const bool_t with_scroll, const uint32_t visible_size, const uint32_t total_size)
{
    if (with_scroll == TRUE)
    {
        uint32_t max = total_size;
        uint32_t pos = _osscroll_pos(scroll);
        uint32_t page = visible_size;
        uint32_t max_pos = total_size - visible_size;

        if (pos > max_pos)
            pos = max_pos;

        _osscroll_config(scroll, pos, max, page);
    }
    else
    {
        _osscroll_set_pos(scroll, 0);
    }
}

/*---------------------------------------------------------------------------*/

static void i_update_bars(OSScrolls *scroll)
{
    bool_t with_hscroll = FALSE;
    bool_t with_vscroll = FALSE;
    uint32_t bw = 0;
    uint32_t bh = 0;
    uint32_t bw_reserve = 0;
    uint32_t bh_reserve = 0;

    cassert_no_null(scroll);

    if (scroll->hscroll != NULL)
    {
        _osscroll_sync(scroll->hscroll);
        with_hscroll = i_overflow(scroll->hvisible, scroll->view_width, scroll->content_width);
        bh = _osscroll_bar_height(scroll->hscroll);
        bh_reserve = (_osscroll_overlay(scroll->hscroll) == TRUE) ? 0 : bh;
    }

    if (scroll->vscroll != NULL)
    {
        _osscroll_sync(scroll->vscroll);
        with_vscroll = i_overflow(scroll->vvisible, scroll->view_height, scroll->content_height);
        bw = _osscroll_bar_width(scroll->vscroll);
        bw_reserve = (_osscroll_overlay(scroll->vscroll) == TRUE) ? 0 : bw;
    }

    if (scroll->hscroll != NULL && with_hscroll == FALSE && with_vscroll == TRUE)
        with_hscroll = i_overflow(scroll->hvisible, scroll->view_width - bw_reserve, scroll->content_width);

    if (scroll->vscroll != NULL && with_vscroll == FALSE && with_hscroll == TRUE)
        with_vscroll = i_overflow(scroll->vvisible, scroll->view_height - bh_reserve, scroll->content_height);

    if (scroll->hscroll != NULL)
    {
        uint32_t width = scroll->view_width;
        if (with_vscroll == TRUE)
            width -= bw_reserve;
        scroll->avail_width = width;
        i_config(scroll->hscroll, with_hscroll, width, scroll->content_width);
    }

    if (scroll->vscroll != NULL)
    {
        uint32_t height = scroll->view_height;
        if (with_hscroll == TRUE)
            height -= bh_reserve;
        scroll->avail_height = height;
        i_config(scroll->vscroll, with_vscroll, height, scroll->content_height);
    }

    if (with_hscroll == TRUE)
    {
        uint32_t x = 0;
        uint32_t y = scroll->view_height - bh;
        uint32_t width = scroll->view_width;
        uint32_t height = bh;

        if (with_vscroll == TRUE)
            width -= bw;

        _osscroll_frame(scroll->hscroll, x, y, width, height);
        _osscroll_visible(scroll->hscroll, TRUE);
    }
    else
    {
        if (scroll->hscroll != NULL)
            _osscroll_visible(scroll->hscroll, FALSE);
    }

    if (with_vscroll == TRUE)
    {
        uint32_t x = scroll->view_width - bw;
        uint32_t y = 0;
        uint32_t width = bw;
        uint32_t height = scroll->view_height;

        if (with_hscroll == TRUE)
            height -= bh;

        _osscroll_frame(scroll->vscroll, x, y, width, height);
        _osscroll_visible(scroll->vscroll, TRUE);
    }
    else
    {
        if (scroll->vscroll != NULL)
            _osscroll_visible(scroll->vscroll, FALSE);
    }
}

/*---------------------------------------------------------------------------*/

void _osscrolls_content_size(OSScrolls *scroll, const uint32_t width, const uint32_t height, const uint32_t line_width, const uint32_t line_height)
{
    cassert_no_null(scroll);
    scroll->content_width = width;
    scroll->content_height = height;
    scroll->line_width = line_width;
    scroll->line_height = line_height;
    scroll->hacc = 0;
    scroll->vacc = 0;
    i_update_bars(scroll);
}

/*---------------------------------------------------------------------------*/

void _osscrolls_control_size(OSScrolls *scroll, const uint32_t width, const uint32_t height)
{
    cassert_no_null(scroll);
    scroll->view_width = width;
    scroll->view_height = height;
    i_update_bars(scroll);
}

/*---------------------------------------------------------------------------*/

void _osscrolls_visible(OSScrolls *scroll, const bool_t horizontal, const bool_t vertical)
{
    cassert_no_null(scroll);
    scroll->hvisible = horizontal;
    scroll->vvisible = vertical;
    i_update_bars(scroll);
}

/*---------------------------------------------------------------------------*/

void _osscrolls_resync(OSScrolls *scroll)
{
    cassert_no_null(scroll);
    i_update_bars(scroll);
}

/*---------------------------------------------------------------------------*/

void _osscrolls_activity(OSScrolls *scroll)
{
    cassert_no_null(scroll);
    if (scroll->hscroll != NULL)
        _osscroll_activity(scroll->hscroll);
    if (scroll->vscroll != NULL)
        _osscroll_activity(scroll->vscroll);
}

/*---------------------------------------------------------------------------*/

bool_t _osscrolls_transition(OSScrolls *scroll, const real64_t prtime, const real64_t crtime)
{
    bool_t still_needed = FALSE;
    cassert_no_null(scroll);
    if (scroll->hscroll != NULL && _osscroll_transition(scroll->hscroll, prtime, crtime) == TRUE)
        still_needed = TRUE;
    if (scroll->vscroll != NULL && _osscroll_transition(scroll->vscroll, prtime, crtime) == TRUE)
        still_needed = TRUE;
    return still_needed;
}
