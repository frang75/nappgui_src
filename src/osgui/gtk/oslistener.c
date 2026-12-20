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
#include "osgui_gtk.inl"
#include <core/event.h>
#include <sewer/cassert.h>
#include <sewer/bmath.h>
#include <sewer/bmem.h>

#if !defined(__GTK3__)
#error This file is only for GTK Toolkit
#endif

/*---------------------------------------------------------------------------*/

static const real32_t i_WHEEL_LINES = 3;

/*---------------------------------------------------------------------------*/

void _oslistener_init(ViewListeners *listeners)
{
    cassert_no_null(listeners);
    bmem_zero(listeners, ViewListeners);
    listeners->is_enabled = TRUE;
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

void _oslistener_signal(GtkWidget *widget, bool_t add, gulong *signal_id, gint signal_mask, const gchar *signal_name, GCallback callback, gpointer callback_data)
{
    gboolean is_realized = gtk_widget_get_realized(widget);
#if defined(__DEBUG__)
    const gchar *type = G_OBJECT_TYPE_NAME(widget);
#endif
    cassert(gtk_widget_get_has_window(widget) == TRUE);

    /*
     * gtk_widget_set_events(): This function must be called while a widget is unrealized.
     * Consider gtk_widget_add_events() for widgets that are already realized, or if you
     * want to preserve the existing event mask. This function can’t be used with widgets
     * that have no window. (See gtk_widget_get_has_window()). To get events on those widgets,
     * place them inside a GtkEventBox and receive events on the event box.
     */
    if (is_realized == FALSE)
    {
        if (add == TRUE)
        {
            if (*signal_id == 0)
            {
                gtk_widget_add_events(widget, signal_mask);
                *signal_id = g_signal_connect(G_OBJECT(widget), signal_name, callback, callback_data);
            }
        }
        else
        {
            /* We want to delete the signal */
            if (*signal_id != 0)
            {
                /* We delete the event mask */
                gint emask = gtk_widget_get_events(widget);
                emask &= ~signal_mask;
                gtk_widget_set_events(widget, emask);
                g_signal_handler_disconnect(G_OBJECT(widget), *signal_id);
                *signal_id = 0;
            }
        }
    }
    /* Widget is realized */
    else
    {
        if (add == TRUE)
        {
            if (*signal_id == 0)
            {
                gtk_widget_add_events(widget, signal_mask);
                *signal_id = g_signal_connect(G_OBJECT(widget), signal_name, callback, callback_data);
            }
        }
        /* If widget */
        else
        {
            /* We want to delete the signal */
            if (*signal_id != 0)
            {
                /* We can't delete the event mask if widget is realized */
                g_signal_handler_disconnect(G_OBJECT(widget), *signal_id);
                *signal_id = 0;
            }
        }
    }

#if defined(__DEBUG__)
    unref(type);
#endif
}

/*---------------------------------------------------------------------------*/

void _oslistener_redraw(OSControl *sender, EvDraw *params, ViewListeners *listeners)
{
    cassert_no_null(sender);
    cassert(sender->type == ekGUI_TYPE_CUSTOMVIEW);
    cassert_no_null(listeners);
    if (listeners->OnDraw != NULL)
        listener_event(listeners->OnDraw, ekGUI_EVENT_DRAW, sender, params, NULL, OSControl, EvDraw, void);
}

/*---------------------------------------------------------------------------*/

void _oslistener_mouse_enter(OSControl *sender, GdkEventCrossing *event, const real32_t scroll_x, const real32_t scroll_y, ViewListeners *listeners)
{
    cassert_no_null(listeners);
    cassert_no_null(event);
    if (listeners->OnEnter != NULL)
    {
        EvMouse params;
        params.lx = bmath_roundf((real32_t)event->x);
        params.ly = bmath_roundf((real32_t)event->y);
        params.x = bmath_roundf(params.lx + scroll_x);
        params.y = bmath_roundf(params.ly + scroll_y);
        params.button = ENUM_MAX(gui_mouse_t);
        params.count = 0;
        params.modifiers = _osgui_modifiers(event->state);
        params.tag = 0;
        listener_event(listeners->OnEnter, ekGUI_EVENT_ENTER, sender, &params, NULL, OSControl, EvMouse, void);
    }
}

/*---------------------------------------------------------------------------*/

void _oslistener_mouse_exit(OSControl *sender, GdkEventCrossing *event, ViewListeners *listeners)
{
    cassert_no_null(listeners);
    unref(event);
    if (listeners->OnExit != NULL)
        listener_event(listeners->OnExit, ekGUI_EVENT_EXIT, sender, NULL, NULL, OSControl, void, void);
}

/*---------------------------------------------------------------------------*/

void _oslistener_mouse_moved(OSControl *sender, GdkEventMotion *event, const real32_t scroll_x, const real32_t scroll_y, ViewListeners *listeners)
{
    cassert_no_null(listeners);
    cassert_no_null(sender);
    cassert_no_null(event);
    if (listeners->is_enabled == TRUE)
    {
        EvMouse params;
        params.lx = bmath_roundf((real32_t)event->x);
        params.ly = bmath_roundf((real32_t)event->y);
        params.x = bmath_roundf(params.lx + scroll_x);
        params.y = bmath_roundf(params.ly + scroll_y);
        params.count = 0;
        params.modifiers = _osgui_modifiers(event->state);
        params.tag = 0;

        if (listeners->button != ENUM_MAX(gui_mouse_t))
        {
            if (listeners->OnDrag != NULL)
            {
                params.button = listeners->button;
                listener_event(listeners->OnDrag, ekGUI_EVENT_DRAG, sender, &params, NULL, OSControl, EvMouse, void);
            }
        }
        else
        {
            if (listeners->OnMoved != NULL)
            {
                params.button = ENUM_MAX(gui_mouse_t);
                listener_event(listeners->OnMoved, ekGUI_EVENT_MOVED, sender, &params, NULL, OSControl, EvMouse, void);
            }
        }
    }
}

/*---------------------------------------------------------------------------*/

void _oslistener_mouse_down(OSControl *sender, GdkEventButton *event, const real32_t scroll_x, const real32_t scroll_y, ViewListeners *listeners)
{
    cassert_no_null(listeners);
    cassert_no_null(event);
    if (listeners->is_enabled == TRUE)
    {
        listeners->button = _oslistener_button(event);

        if (listeners->OnDown != NULL)
        {
            EvMouse params;
            params.lx = bmath_roundf((real32_t)event->x);
            params.ly = bmath_roundf((real32_t)event->y);
            params.x = bmath_roundf(params.lx + scroll_x);
            params.y = bmath_roundf(params.ly + scroll_y);
            params.button = listeners->button;
            params.count = 0;
            params.modifiers = _osgui_modifiers(event->state);
            params.tag = 0;
            listener_event(listeners->OnDown, ekGUI_EVENT_DOWN, sender, &params, NULL, OSControl, EvMouse, void);
        }
    }
}

/*---------------------------------------------------------------------------*/

void _oslistener_mouse_up(OSControl *sender, GdkEventButton *event, const real32_t scroll_x, const real32_t scroll_y, ViewListeners *listeners)
{
    cassert_no_null(listeners);
    cassert_no_null(sender);
    cassert_no_null(event);
    if (listeners->is_enabled == TRUE && listeners->button != ENUM_MAX(gui_mouse_t))
    {
        EvMouse params;
        params.lx = bmath_roundf((real32_t)event->x);
        params.ly = bmath_roundf((real32_t)event->y);
        params.x = bmath_roundf(params.lx + scroll_x);
        params.y = bmath_roundf(params.ly + scroll_y);
        params.button = listeners->button;
        params.count = 0;
        params.modifiers = _osgui_modifiers(event->state);
        params.tag = 0;

        if (listeners->OnUp != NULL)
            listener_event(listeners->OnUp, ekGUI_EVENT_UP, sender, &params, NULL, OSControl, EvMouse, void);

        if (listeners->OnClick != NULL)
        {
            params.count = _oslistener_click_count(event);
            listener_event(listeners->OnClick, ekGUI_EVENT_CLICK, sender, &params, NULL, OSControl, EvMouse, void);
        }

        listeners->button = ENUM_MAX(gui_mouse_t);
    }
}

/*---------------------------------------------------------------------------*/

bool_t _oslistener_classic_wheel(const GdkEventScroll *event)
{
    cassert_no_null(event);
    if (event->direction != GDK_SCROLL_SMOOTH)
        return TRUE;
    if (event->delta_x != 0)
        return FALSE;
    return (bool_t)(event->delta_y == bmath_floord(event->delta_y));
}

/*---------------------------------------------------------------------------*/

void _oslistener_wheel_delta(const GdkEventScroll *event, const bool_t hbar, real32_t *dx, real32_t *dy)
{
    cassert_no_null(event);
    cassert_no_null(dx);
    cassert_no_null(dy);
    *dx = 0;
    *dy = 0;

    switch (event->direction)
    {
    case GDK_SCROLL_UP:
        *dy = 1;
        break;
    case GDK_SCROLL_DOWN:
        *dy = -1;
        break;
    case GDK_SCROLL_LEFT:
        *dx = 1;
        break;
    case GDK_SCROLL_RIGHT:
        *dx = -1;
        break;
    case GDK_SCROLL_SMOOTH:
        *dx = -(real32_t)event->delta_x;
        *dy = -(real32_t)event->delta_y;
        break;
    default:
        cassert_default(event->direction);
    }

    *dx *= i_WHEEL_LINES;
    *dy *= i_WHEEL_LINES;

    if ((event->state & GDK_SHIFT_MASK) != 0 || (hbar == TRUE && _oslistener_classic_wheel(event) == TRUE))
    {
        *dx += *dy;
        *dy = 0;
    }
}

/*---------------------------------------------------------------------------*/

void _oslistener_scroll_whell(OSControl *sender, const real32_t x, const real32_t y, const real32_t dx, const real32_t dy, const real32_t scroll_x, const real32_t scroll_y, ViewListeners *listeners)
{
    cassert_no_null(listeners);
    cassert_no_null(sender);
    if (listeners->is_enabled == TRUE)
    {
        if (listeners->OnWheel != NULL)
        {
            EvWheel params;
            params.lx = bmath_roundf(x);
            params.ly = bmath_roundf(y);
            params.x = bmath_roundf(params.lx + scroll_x);
            params.y = bmath_roundf(params.ly + scroll_y);
            params.dx = dx;
            params.dy = dy;
            params.dz = 0;
            listener_event(listeners->OnWheel, ekGUI_EVENT_WHEEL, sender, &params, NULL, OSControl, EvWheel, void);
        }
    }
}

/*---------------------------------------------------------------------------*/

static bool_t i_key_event(OSControl *sender, const uint32_t type, GdkEventKey *event, Listener *listener)
{
    cassert_no_null(sender);
    cassert_unref(sender->type == ekGUI_TYPE_CUSTOMVIEW, sender);
    if (listener != NULL)
    {
        vkey_t key = _osgui_vkey(event->keyval);
        uint32_t modifiers = _osgui_modifiers(event->state);
        if (key != ENUM_MAX(vkey_t))
        {
            EvKey params;
            params.key = key;
            params.modifiers = modifiers;
            listener_event(listener, type, sender, &params, NULL, OSControl, EvKey, void);
            return TRUE;
        }
    }

    return FALSE;
}

/*---------------------------------------------------------------------------*/

bool_t _oslistener_key_down(OSControl *sender, GdkEventKey *event, ViewListeners *listeners)
{
    cassert_no_null(listeners);
    return i_key_event(sender, ekGUI_EVENT_KEYDOWN, event, listeners->OnKeyDown);
}

/*---------------------------------------------------------------------------*/

bool_t _oslistener_key_up(OSControl *sender, GdkEventKey *event, ViewListeners *listeners)
{
    cassert_no_null(listeners);
    return i_key_event(sender, ekGUI_EVENT_KEYUP, event, listeners->OnKeyUp);
}

/*---------------------------------------------------------------------------*/

gui_mouse_t _oslistener_button(const GdkEventButton *event)
{
    cassert_no_null(event);
    switch (event->button)
    {
    case 1:
        return ekGUI_MOUSE_LEFT;
    case 2:
        return ekGUI_MOUSE_MIDDLE;
    case 3:
        return ekGUI_MOUSE_RIGHT;
    default:
        break;
    }

    return ekGUI_MOUSE_LEFT;
}

/*---------------------------------------------------------------------------*/

uint32_t _oslistener_click_count(const GdkEventButton *event)
{
    cassert_no_null(event);

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-enum"
#endif
    switch (event->type)
    {
    case GDK_BUTTON_PRESS:
        return 1;
    case GDK_2BUTTON_PRESS:
        return 2;
    case GDK_3BUTTON_PRESS:
        return 3;
    default:
        return 1;
    }

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
}
