/* Form demo */

#include "form.h"
#include "res_guihello.h"
#include <gui/guiall.h>

/*---------------------------------------------------------------------------*/

typedef struct _form_data_t FormData;

struct _form_data_t
{
    Window *window;
    Window *modal_window;
    Button *validate_check;
    Mask *date_mask;
    Mask *phone_mask;
    Mask *amount_mask;
    RegEx *email_regex;
    Edit *birth_edit;
    Edit *reg_edit;
    Cell *birth_cell;
    Cell *reg_cell;
    Cell *email_cell;
    Cell *phone_cell;
    Cell *amount_cell;
};

#define BUTTON_YES 1000
#define BUTTON_NO 1001

/*---------------------------------------------------------------------------*/

static void i_destroy_data(FormData **data)
{
    cassert_no_null(data);
    cassert_no_null(*data);
    ptr_destopt(window_destroy, &(*data)->modal_window, Window);
    mask_destroy(&(*data)->date_mask);
    mask_destroy(&(*data)->phone_mask);
    mask_destroy(&(*data)->amount_mask);
    regex_destroy(&(*data)->email_regex);
    heap_delete(data, FormData);
}

/*---------------------------------------------------------------------------*/

static void i_OnFilter(void *noused, Event *e)
{
    const EvText *params = event_params(e, EvText);
    EvTextFilter *result = event_result(e, EvTextFilter);
    uint32_t i = 0, j = 0;
    while (params->text[i] != '\0')
    {
        if (params->text[i] >= '0' && params->text[i] <= '9')
        {
            result->text[j] = params->text[i];
            j += 1;
        }

        i += 1;
    }

    result->text[j] = '\0';
    result->apply = TRUE;
    unref(noused);
}

/*---------------------------------------------------------------------------*/

static void i_OnModalButton(FormData *data, Event *e)
{
    Button *button = event_sender(e, Button);
    uint32_t tag = button_get_tag(button);
    window_stop_modal(data->modal_window, tag);
}

/*---------------------------------------------------------------------------*/

static Window *i_modal_window(FormData *data, Edit *edit, const GuiControl *next, const char_t *field_text, const char_t *action_text)
{
    Layout *layout1 = layout_create(1, 2);
    Layout *layout2 = layout_create(3, 1);
    Label *label = label_create();
    Button *button1 = button_push();
    Button *button2 = button_push();
    Panel *panel = panel_create();
    Window *window = window_create(ekWINDOW_STD | ekWINDOW_ESC);
    String *str = str_printf("Do you want to validate the text '%s' of the EditBox '%p'? The focus will be moved to the '%p' control using the '%s' action.", field_text, (void *)edit, (void *)next, action_text);
    label_multiline(label, TRUE);
    label_text(label, tc(str));
    button_text(button1, "Yes");
    button_text(button2, "No");
    button_tag(button1, BUTTON_YES);
    button_tag(button2, BUTTON_NO);
    button_OnClick(button1, listener(data, i_OnModalButton, FormData));
    button_OnClick(button2, listener(data, i_OnModalButton, FormData));
    layout_label(layout1, label, 0, 0);
    layout_button(layout2, button1, 1, 0);
    layout_button(layout2, button2, 2, 0);
    layout_layout(layout1, layout2, 0, 1);
    layout_hsize(layout1, 0, 250);
    layout_vmargin(layout1, 0, 10);
    layout_hmargin(layout2, 1, 5);
    layout_margin4(layout2, 0, 10, 0, 0);
    layout_margin(layout1, 10);
    layout_hexpand(layout2, 0);
    window_title(window, "Data validation");
    panel_layout(panel, layout1);
    window_panel(window, panel);
    window_defbutton(window, button1);
    str_destroy(&str);
    return window;
}

/*---------------------------------------------------------------------------*/

static const char_t *i_action_text(const gui_tab_t action)
{
    switch (action)
    {
    case ekGUI_TAB_KEY:
        return "TAB_KEY";
    case ekGUI_TAB_BACKKEY:
        return "TAB_BACKKEY";
    case ekGUI_TAB_NEXT:
        return "TAB_NEXT";
    case ekGUI_TAB_PREV:
        return "TAB_PREV";
    case ekGUI_TAB_MOVE:
        return "TAB_MOVE";
    case ekGUI_TAB_CLICK:
        return "TAB_CLICK";
    default:
        cassert_default(action);
    }

    return "TAB_UNKNOWN";
}

/*---------------------------------------------------------------------------*/

static V2Df i_modal_pos(Window *window, Window *parent)
{
    V2Df pos = window_get_origin(parent);
    S2Df s1 = window_get_size(parent);
    S2Df s2 = window_get_size(window);
    real32_t x = pos.x + ((s1.width - s2.width) / 2);
    real32_t y = pos.y + ((s1.height - s2.height) / 2);
    return v2df(x, y);
}

/*---------------------------------------------------------------------------*/

static bool_t i_validate_field(FormData *data, Edit *edit, const char_t *text)
{
    FocusInfo info;
    const char_t *action_text = NULL;
    uint32_t modal_value = UINT32_MAX;
    V2Df pos;
    cassert_no_null(data);
    cassert(data->modal_window == NULL);
    window_focus_info(data->window, &info);
    action_text = i_action_text(info.action);
    data->modal_window = i_modal_window(data, edit, info.next, text, action_text);
    pos = i_modal_pos(data->modal_window, data->window);
    window_origin(data->modal_window, pos);
    modal_value = window_modal(data->modal_window, data->window);
    window_destroy(&data->modal_window);
    switch (modal_value)
    {
    case ekGUI_CLOSE_BUTTON:
    case ekGUI_CLOSE_ESC:
    case BUTTON_NO:
        return FALSE;
    case BUTTON_YES:
        return TRUE;
    default:
        cassert_default(modal_value);
    }

    return TRUE;
}

/*---------------------------------------------------------------------------*/

static void i_OnEditChange(FormData *data, Event *e)
{
    const EvText *p = event_params(e, EvText);
    Edit *edit = event_sender(e, Edit);
    cassert_no_null(data);
    if (button_get_state(data->validate_check) == ekGUI_ON)
    {
        bool_t *r = event_result(e, bool_t);
        *r = i_validate_field(data, edit, p->text);
    }
}

/*---------------------------------------------------------------------------*/

static void i_error_icon(Cell *cell, const char_t *error)
{
    ImageView *imageview = cell_imageview(cell);
    imageview_tooltip(imageview, error);
    if (error != NULL)
        cell_visible(cell, TRUE);
    else
        cell_visible(cell, FALSE);
}

/*---------------------------------------------------------------------------*/

static bool_t i_read_number(const char_t *text, const uint32_t ndigits, uint32_t *value)
{
    uint32_t i;
    cassert_no_null(text);
    cassert_no_null(value);
    *value = 0;
    for (i = 0; i < ndigits; ++i)
    {
        if (text[i] < '0' || text[i] > '9')
            return FALSE;
        *value = (*value * 10) + (uint32_t)(text[i] - '0');
    }

    return TRUE;
}

/*---------------------------------------------------------------------------*/

static void i_date_field_error(const char_t *text, const uint32_t errpos, char_t *error, const uint32_t size)
{
    uint32_t mday = 0, month = 0, year = 0;
    switch (errpos)
    {
    case 0:
        if (i_read_number(text, 2, &mday) == TRUE)
        {
            uint8_t ndays = 0;
            i_read_number(text + 3, 2, &month);
            i_read_number(text + 6, 4, &year);
            ndays = date_month_days((int16_t)year, (month_t)month);
            bstd_sprintf(error, size, "Day %u out of range: %02u/%04u has %d days", mday, month, year, ndays);
        }
        else
        {
            bstd_sprintf(error, size, "Incomplete day");
        }
        break;
    case 3:
        if (i_read_number(text + 3, 2, &month) == TRUE)
            bstd_sprintf(error, size, "Month %u out of range (1-12)", month);
        else
            bstd_sprintf(error, size, "Incomplete month");
        break;
    case 6:
        bstd_sprintf(error, size, "Incomplete year");
        break;
    default:
        cassert_default(errpos);
    }
}

/*---------------------------------------------------------------------------*/

static const char_t *i_date_error(const char_t *text, Date *date, char_t *error, const uint32_t size)
{
    uint32_t errpos = UINT32_MAX;
    Date today = date_system();
    cassert_no_null(text);
    cassert_no_null(date);
    *date = kDATE_NULL;
    if (text[0] == '\0')
        return NULL;

    *date = date_from_format(text, "%d/%m/%Y", &errpos);
    if (errpos != UINT32_MAX)
    {
        i_date_field_error(text, errpos, error, size);
        return error;
    }

    if (date->year < 1900)
    {
        bstd_sprintf(error, size, "Year %d before 1900", date->year);
        return error;
    }

    if (date_cmp(date, &today) > 0)
    {
        bstd_sprintf(error, size, "Date in the future");
        return error;
    }

    return NULL;
}

/*---------------------------------------------------------------------------*/

static void i_validate_dates(FormData *data, const char_t *birth_text, const char_t *reg_text)
{
    char_t error1[128];
    char_t error2[128];
    Date date1, date2;
    const char_t *err1 = i_date_error(birth_text, &date1, error1, sizeof(error1));
    const char_t *err2 = i_date_error(reg_text, &date2, error2, sizeof(error2));
    cassert_no_null(data);
    if (err1 == NULL && err2 == NULL && date_is_null(&date1) == FALSE && date_is_null(&date2) == FALSE)
    {
        if (date_cmp(&date2, &date1) < 0)
        {
            bstd_sprintf(error2, sizeof(error2), "Registration date before birth date");
            err2 = error2;
        }
    }

    i_error_icon(data->birth_cell, err1);
    i_error_icon(data->reg_cell, err2);
}

/*---------------------------------------------------------------------------*/

static void i_OnBirthChange(FormData *data, Event *e)
{
    const EvText *p = event_params(e, EvText);
    const char_t *reg_text = NULL;
    cassert_no_null(data);
    reg_text = edit_get_text(data->reg_edit);
    i_validate_dates(data, p->text, reg_text);
    i_OnEditChange(data, e);
}

/*---------------------------------------------------------------------------*/

static void i_OnRegChange(FormData *data, Event *e)
{
    const EvText *p = event_params(e, EvText);
    const char_t *birth_text = NULL;
    cassert_no_null(data);
    birth_text = edit_get_text(data->birth_edit);
    i_validate_dates(data, birth_text, p->text);
    i_OnEditChange(data, e);
}

/*---------------------------------------------------------------------------*/

static void i_OnEmailChange(FormData *data, Event *e)
{
    const EvText *p = event_params(e, EvText);
    const char_t *error = NULL;
    cassert_no_null(data);
    if (p->text[0] != '\0')
    {
        if (regex_match(data->email_regex, p->text) == FALSE)
            error = "Invalid email";
    }

    i_error_icon(data->email_cell, error);
    i_OnEditChange(data, e);
}

/*---------------------------------------------------------------------------*/

static const char_t *i_phone_error(const Mask *mask, const char_t *text, char_t *error, const uint32_t size)
{
    cassert_no_null(text);
    if (text[0] == '\0')
        return NULL;

    if (mask_format(mask, text, NULL, 0) == FALSE)
    {
        uint32_t n = 0, i = 0;
        while (text[i] != '\0')
        {
            if (text[i] == '_')
                n += 1;
            i += 1;
        }

        if (n == 1)
            bstd_sprintf(error, size, "1 digit missing");
        else
            bstd_sprintf(error, size, "%u digits missing", n);
        return error;
    }

    if (text[6] < '6')
    {
        bstd_sprintf(error, size, "Spanish phone numbers start with 6, 7, 8 or 9");
        return error;
    }

    return NULL;
}

/*---------------------------------------------------------------------------*/

static void i_OnPhoneChange(FormData *data, Event *e)
{
    const EvText *p = event_params(e, EvText);
    char_t buffer[128];
    const char_t *error = NULL;
    cassert_no_null(data);
    error = i_phone_error(data->phone_mask, p->text, buffer, sizeof(buffer));
    i_error_icon(data->phone_cell, error);
    i_OnEditChange(data, e);
}

/*---------------------------------------------------------------------------*/

static const char_t *i_amount_error(const Mask *mask, const char_t *text, char_t *error, const uint32_t size)
{
    real64_t value = 0;
    cassert_no_null(text);
    if (text[0] == '\0')
        return NULL;

    if (mask_number_value(mask, text, &value) == FALSE)
    {
        bstd_sprintf(error, size, "Invalid amount");
        return error;
    }

    if (value < -1000000 || value > 1000000)
    {
        bstd_sprintf(error, size, "Amount %.2f out of range (-1000000, 1000000)", value);
        return error;
    }

    return NULL;
}

/*---------------------------------------------------------------------------*/

static void i_OnAmountChange(FormData *data, Event *e)
{
    const EvText *p = event_params(e, EvText);
    char_t buffer[128];
    const char_t *error = NULL;
    cassert_no_null(data);
    error = i_amount_error(data->amount_mask, p->text, buffer, sizeof(buffer));
    i_error_icon(data->amount_cell, error);
    i_OnEditChange(data, e);
}

/*---------------------------------------------------------------------------*/

static void i_OnUpDown(Edit *edit, Event *e)
{
    const EvButton *params = event_params(e, EvButton);
    int32_t n = str_to_i32(edit_get_text(edit), 10, NULL);
    char_t text[64];
    n += (params->index == 0) ? 1 : -1;
    bstd_sprintf(text, sizeof(text), "%d", n);
    edit_text(edit, text);
}

/*---------------------------------------------------------------------------*/

static Layout *i_numbers(FormData *data, color_t colorbg)
{
    Layout *layout = layout_create(5, 1);
    Label *label = label_create();
    Edit *edit1 = edit_create();
    Edit *edit2 = edit_create();
    UpDown *updown1 = updown_create();
    UpDown *updown2 = updown_create();
    label_text(label, "Height (cm):");
    edit_text(edit1, "25");
    edit_text(edit2, "175");
    edit_autoselect(edit1, TRUE);
    edit_autoselect(edit2, TRUE);
    edit_align(edit1, ekRIGHT);
    edit_align(edit2, ekRIGHT);
    edit_width(edit1, 40);
    edit_width(edit2, 40);
    edit_OnFilter(edit1, listener(NULL, i_OnFilter, void));
    edit_OnFilter(edit2, listener(NULL, i_OnFilter, void));
    edit_OnChange(edit1, listener(data, i_OnEditChange, FormData));
    edit_OnChange(edit2, listener(data, i_OnEditChange, FormData));
    edit_bgcolor_focus(edit1, colorbg);
    edit_bgcolor_focus(edit2, colorbg);
    updown_OnClick(updown1, listener(edit1, i_OnUpDown, Edit));
    updown_OnClick(updown2, listener(edit2, i_OnUpDown, Edit));
    updown_tooltip(updown1, "Increase/Decrease age");
    updown_tooltip(updown2, "Increase/Decrease height");
    layout_label(layout, label, 2, 0);
    layout_edit(layout, edit1, 0, 0);
    layout_edit(layout, edit2, 3, 0);
    layout_updown(layout, updown1, 1, 0);
    layout_updown(layout, updown2, 4, 0);
    layout_hmargin(layout, 1, 10.f);
    layout_hmargin(layout, 2, 10.f);
    layout_hexpand2(layout, 0, 3, .5f);
    return layout;
}

/*---------------------------------------------------------------------------*/

static Layout *i_dates(FormData *data, color_t colorbg)
{
    Layout *layout = layout_create(4, 1);
    Label *label = label_create();
    Edit *edit1 = edit_create();
    Edit *edit2 = edit_create();
    ImageView *imageview = imageview_create();
    cassert_no_null(data);
    data->birth_edit = edit1;
    data->reg_edit = edit2;
    label_text(label, "RegDate:");
    edit_mask(edit1, data->date_mask);
    edit_mask(edit2, data->date_mask);
    edit_text(edit1, "15/03/1985");
    edit_text(edit2, "02/11/2024");
    edit_width(edit1, 90);
    edit_width(edit2, 90);
    edit_tooltip(edit1, "Birth date (DD/MM/YYYY)");
    edit_tooltip(edit2, "Registration date (DD/MM/YYYY)");
    edit_bgcolor_focus(edit1, colorbg);
    edit_bgcolor_focus(edit2, colorbg);
    imageview_image(imageview, gui_image(ERROR16_PNG));
    imageview_size(imageview, s2df(16, 16));
    edit_OnChange(edit1, listener(data, i_OnBirthChange, FormData));
    edit_OnChange(edit2, listener(data, i_OnRegChange, FormData));
    layout_edit(layout, edit1, 0, 0);
    layout_imageview(layout, imageview, 1, 0);
    layout_label(layout, label, 2, 0);
    layout_edit(layout, edit2, 3, 0);
    data->birth_cell = layout_cell(layout, 1, 0);
    cell_visible(data->birth_cell, FALSE);
    layout_hmargin(layout, 0, 5);
    layout_hmargin(layout, 1, 5);
    layout_hmargin(layout, 2, 5);
    layout_valign(layout, 1, 0, ekCENTER);
    layout_hexpand2(layout, 0, 3, .5f);
    return layout;
}

/*---------------------------------------------------------------------------*/

static Layout *i_phone(FormData *data, color_t colorbg)
{
    Layout *layout = layout_create(4, 1);
    Label *label = label_create();
    Edit *edit1 = edit_create();
    Edit *edit2 = edit_create();
    ImageView *imageview = imageview_create();
    cassert_no_null(data);
    label_text(label, "Amount:");
    edit_mask(edit1, data->phone_mask);
    edit_mask(edit2, data->amount_mask);
    edit_text(edit1, "(+34) 654 333 000");
    edit_text(edit2, "1234,50");
    edit_width(edit1, 130);
    edit_width(edit2, 80);
    edit_align(edit2, ekRIGHT);
    edit_tooltip(edit1, "Phone number");
    edit_tooltip(edit2, "Amount in dollars");
    edit_bgcolor_focus(edit1, colorbg);
    edit_bgcolor_focus(edit2, colorbg);
    imageview_image(imageview, gui_image(ERROR16_PNG));
    imageview_size(imageview, s2df(16, 16));
    edit_OnChange(edit1, listener(data, i_OnPhoneChange, FormData));
    edit_OnChange(edit2, listener(data, i_OnAmountChange, FormData));
    layout_edit(layout, edit1, 0, 0);
    layout_imageview(layout, imageview, 1, 0);
    layout_label(layout, label, 2, 0);
    layout_edit(layout, edit2, 3, 0);
    data->phone_cell = layout_cell(layout, 1, 0);
    cell_visible(data->phone_cell, FALSE);
    layout_hmargin(layout, 0, 5);
    layout_hmargin(layout, 1, 5);
    layout_hmargin(layout, 2, 5);
    layout_valign(layout, 1, 0, ekCENTER);
    layout_hexpand2(layout, 0, 3, .5f);
    return layout;
}

/*---------------------------------------------------------------------------*/

static Layout *i_edits(FormData *data)
{
    color_t colorbg = gui_alt_color(color_rgb(255, 255, 192), color_rgb(112, 112, 48));
    Layout *layout1 = layout_create(3, 8);
    Layout *layout2 = i_dates(data, colorbg);
    Layout *layout3 = i_phone(data, colorbg);
    Layout *layout4 = i_numbers(data, colorbg);
    Label *label1 = label_create();
    Label *label2 = label_create();
    Label *label3 = label_create();
    Label *label4 = label_create();
    Label *label5 = label_create();
    Label *label6 = label_create();
    Label *label7 = label_create();
    Label *label8 = label_create();
    Edit *edit1 = edit_create();
    Edit *edit2 = edit_create();
    Edit *edit3 = edit_create();
    Edit *edit4 = edit_create();
    Edit *edit5 = edit_create();
    ImageView *imageview1 = imageview_create();
    ImageView *imageview2 = imageview_create();
    ImageView *imageview3 = imageview_create();
    label_text(label1, "User Name:");
    label_text(label2, "Password:");
    label_text(label3, "BirthDate:");
    label_text(label4, "Email:");
    label_text(label5, "Address:");
    label_text(label6, "City:");
    label_text(label7, "Phone:");
    label_text(label8, "Age:");
    label_color_over(label1, color_rgb(255, 128, 52));
    label_color_over(label2, color_rgb(70, 129, 207));
    label_color_over(label5, color_rgb(119, 188, 31));
    label_style_over(label6, ekFITALIC | ekFUNDERLINE);
    edit_text(edit1, "Amanda Callister");
    edit_text(edit2, "aQwe56nhjJk");
    edit_text(edit3, "amanda.callister@galway.ie");
    edit_text(edit4, "35, Tuam Road");
    edit_text(edit5, "Galway - Ireland");
    edit_tooltip(edit1, "User name");
    edit_tooltip(edit2, "Password");
    edit_tooltip(edit3, "Email address");
    edit_tooltip(edit4, "Address");
    edit_tooltip(edit5, "City - Country");
    edit_select(edit1, 2, 6);
    edit_passmode(edit2, TRUE);
    edit_bgcolor_focus(edit1, colorbg);
    edit_bgcolor_focus(edit2, colorbg);
    edit_bgcolor_focus(edit3, colorbg);
    edit_bgcolor_focus(edit4, colorbg);
    edit_bgcolor_focus(edit5, colorbg);
    imageview_image(imageview1, gui_image(ERROR16_PNG));
    imageview_image(imageview2, gui_image(ERROR16_PNG));
    imageview_image(imageview3, gui_image(ERROR16_PNG));
    imageview_size(imageview1, s2df(16, 16));
    imageview_size(imageview2, s2df(16, 16));
    imageview_size(imageview3, s2df(16, 16));
    edit_OnChange(edit1, listener(data, i_OnEditChange, FormData));
    edit_OnChange(edit2, listener(data, i_OnEditChange, FormData));
    edit_OnChange(edit3, listener(data, i_OnEmailChange, FormData));
    edit_OnChange(edit4, listener(data, i_OnEditChange, FormData));
    edit_OnChange(edit5, listener(data, i_OnEditChange, FormData));
    layout_label(layout1, label1, 0, 0);
    layout_label(layout1, label2, 0, 1);
    layout_label(layout1, label3, 0, 2);
    layout_label(layout1, label4, 0, 3);
    layout_label(layout1, label5, 0, 4);
    layout_label(layout1, label6, 0, 5);
    layout_label(layout1, label7, 0, 6);
    layout_label(layout1, label8, 0, 7);
    layout_edit(layout1, edit1, 1, 0);
    layout_edit(layout1, edit2, 1, 1);
    layout_layout(layout1, layout2, 1, 2);
    layout_edit(layout1, edit3, 1, 3);
    layout_edit(layout1, edit4, 1, 4);
    layout_edit(layout1, edit5, 1, 5);
    layout_layout(layout1, layout3, 1, 6);
    layout_layout(layout1, layout4, 1, 7);
    layout_imageview(layout1, imageview1, 2, 2);
    layout_imageview(layout1, imageview2, 2, 3);
    layout_imageview(layout1, imageview3, 2, 6);
    data->reg_cell = layout_cell(layout1, 2, 2);
    data->email_cell = layout_cell(layout1, 2, 3);
    data->amount_cell = layout_cell(layout1, 2, 6);
    cell_visible(data->reg_cell, FALSE);
    cell_visible(data->email_cell, FALSE);
    cell_visible(data->amount_cell, FALSE);
    layout_hmargin(layout1, 0, 5);
    layout_hmargin(layout1, 1, 5);
    layout_valign(layout1, 2, 2, ekCENTER);
    layout_valign(layout1, 2, 3, ekCENTER);
    layout_valign(layout1, 2, 6, ekCENTER);
    layout_hexpand(layout1, 1);
    layout_vmargin(layout1, 0, 5);
    layout_vmargin(layout1, 1, 5);
    layout_vmargin(layout1, 2, 5);
    layout_vmargin(layout1, 3, 5);
    layout_vmargin(layout1, 4, 5);
    layout_vmargin(layout1, 5, 5);
    layout_vmargin(layout1, 6, 5);
    return layout1;
}

/*---------------------------------------------------------------------------*/

static Layout *i_toolbar(FormData *data)
{
    Layout *layout = layout_create(1, 1);
    Button *check = button_check();
    button_text(check, "User validations");
    layout_button(layout, check, 0, 0);
    data->validate_check = check;
    return layout;
}

/*---------------------------------------------------------------------------*/

static Layout *i_form(FormData *data)
{
    Layout *layout1 = layout_create(1, 3);
    Layout *layout2 = i_edits(data);
    Layout *layout3 = i_toolbar(data);
    Label *label = label_create();
    cassert_no_null(data);
    label_multiline(label, TRUE);
    label_width(label, 250);
    label_text(label, "Please fill in all the information on the form. We will use this data to send commercial mail at all hours, not caring much if it bothers you or not.");
    label_color(label, gui_alt_color(color_rgb(255, 0, 0), color_rgb(180, 180, 180)));
    label_bgcolor(label, gui_alt_color(color_rgb(216, 191, 216), color_rgb(80, 40, 40)));
    label_bgcolor_over(label, gui_alt_color(color_rgb(255, 250, 205), color_rgb(105, 100, 55)));
    label_style_over(label, ekFUNDERLINE);
    layout_layout(layout1, layout2, 0, 0);
    layout_layout(layout1, layout3, 0, 1);
    layout_label(layout1, label, 0, 2);
    layout_halign(layout1, 0, 1, ekLEFT);
    layout_halign(layout1, 0, 2, ekJUSTIFY);
    layout_vmargin(layout1, 0, 10);
    layout_vmargin(layout1, 1, 10);
    layout_margin(layout1, 10);
    layout_tabstop(layout1, 0, 1, FALSE);
    return layout1;
}

/*---------------------------------------------------------------------------*/

static FormData *i_form_data(Window *window)
{
    FormData *data = heap_new0(FormData);
    data->window = window;
    data->date_mask = mask_picture("99/99/9999", '_');
    data->phone_mask = mask_picture("(+34) 999 999 999", '_');
    data->amount_mask = mask_number("@E \\$ 999,999,999.99");
    data->email_regex = regex_create("[A-Za-z0-9._%+\\-]+@[A-Za-z0-9.\\-]+\\.[A-Za-z]{2,}", NULL, NULL);
    return data;
}

/*---------------------------------------------------------------------------*/

Panel *form_basic(Window *window)
{
    FormData *data = i_form_data(window);
    Layout *layout = i_form(data);
    Panel *panel = panel_create();
    panel_data(panel, &data, i_destroy_data, FormData);
    panel_layout(panel, layout);
    return panel;
}
