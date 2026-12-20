/*
 * NAppGUI Cross-platform C SDK
 * 2015-2026 Francisco Garcia Collado
 * MIT Licence
 * https://www.nappgui.com/en/legal/license.html
 *
 * File: oslistener.inl
 *
 */

/* View listeners */

#include "osgui_gtk.ixx"

__EXTERN_C

void _oslistener_init(ViewListeners *listeners);

void _oslistener_remove(ViewListeners *listeners);

void _oslistener_signal(GtkWidget *widget, bool_t add, gulong *signal_id, gint signal_mask, const gchar *signal_name, GCallback callback, gpointer callback_data);

void _oslistener_redraw(OSControl *sender, EvDraw *params, ViewListeners *listeners);

void _oslistener_mouse_enter(OSControl *sender, GdkEventCrossing *event, const real32_t scroll_x, const real32_t scroll_y, ViewListeners *listeners);

void _oslistener_mouse_exit(OSControl *sender, GdkEventCrossing *event, ViewListeners *listeners);

void _oslistener_mouse_moved(OSControl *sender, GdkEventMotion *event, const real32_t scroll_x, const real32_t scroll_y, ViewListeners *listeners);

void _oslistener_mouse_down(OSControl *sender, GdkEventButton *event, const real32_t scroll_x, const real32_t scroll_y, ViewListeners *listeners);

void _oslistener_mouse_up(OSControl *sender, GdkEventButton *event, const real32_t scroll_x, const real32_t scroll_y, ViewListeners *listeners);

bool_t _oslistener_classic_wheel(const GdkEventScroll *event);

void _oslistener_wheel_delta(const GdkEventScroll *event, const bool_t hbar, real32_t *dx, real32_t *dy);

void _oslistener_scroll_whell(OSControl *sender, const real32_t x, const real32_t y, const real32_t dx, const real32_t dy, const real32_t scroll_x, const real32_t scroll_y, ViewListeners *listeners);

bool_t _oslistener_key_down(OSControl *sender, GdkEventKey *event, ViewListeners *listeners);

bool_t _oslistener_key_up(OSControl *sender, GdkEventKey *event, ViewListeners *listeners);

gui_mouse_t _oslistener_button(const GdkEventButton *event);

uint32_t _oslistener_click_count(const GdkEventButton *event);

__END_C
