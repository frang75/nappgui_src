/*
 * NAppGUI Cross-platform C SDK
 * 2015-2026 Francisco Garcia Collado
 * MIT Licence
 * https://www.nappgui.com/en/legal/license.html
 *
 * File: tableview.c
 *
 */

/* TableView */

#include "tableview.h"
#include "tableviewh.h"
#include "cell.inl"
#include "drawctrl.inl"
#include "scrollview.inl"
#include "component.inl"
#include "view.h"
#include "vctrl.inl"
#include "gui.h"
#include "gui.inl"
#include "window.h"
#include <draw2d/color.h>
#include <draw2d/dctx.h>
#include <draw2d/draw.h>
#include <draw2d/image.h>
#include <draw2d/font.h>
#include <geom2d/s2d.h>
#include <core/arrst.h>
#include <core/arrpt.h>
#include <core/event.h>
#include <core/heap.h>
#include <core/strings.h>
#include <sewer/bmath.h>
#include <sewer/cassert.h>
#include <sewer/ptr.h>
#include <sewer/types.h>

typedef struct _column_t Column;
typedef struct _tdata_t TData;
typedef struct _tnode_t TNode;

typedef enum _ctype_t
{
    ekCTYPE_TEXT
} ctype_t;

struct _column_t
{
    ctype_t type;
    ResId head_textid;
    ArrPt(String) *head_text;
    Font *font;
    uint32_t width;
    uint32_t ytext;
    uint32_t yicon;
    uint32_t indicator;
    uint32_t min_width;
    uint32_t max_width;
    uint32_t icon_height;
    uint32_t hmargin;
    align_t align;
    align_t dalign;
    bool_t editable;
    bool_t resizable;
};

struct _tnode_t
{
    void *node;
    uint32_t depth;
    bool_t children;
    bool_t expanded;
};

struct _tdata_t
{
    ScrollView *sview;
    Font *font;
    Font *head_font;
    ArrSt(Column) *columns;
    ArrSt(uint32_t) *selected;
    align_t focus_align;
    uint32_t num_rows;
    uint32_t focus_row;
    uint32_t head_height_forced;
    uint32_t head_height;
    uint32_t head_line_height;
    uint32_t head_yoffset;
    uint32_t row_height_forced;
    uint32_t row_height;
    uint32_t mouse_row;
    uint32_t mouse_head;
    uint32_t mouse_sep;
    uint32_t resize_mouse_x;
    uint32_t resize_col_width;
    uint32_t freeze_col_id;
    uint32_t tree_col_id;
    ArrSt(TNode) *tree_nodes;
    uint32_t fill_width;
    ctrl_msel_t multisel_mode;
    gui_cursor_t cursor;
    bool_t head_visible;
    bool_t head_clickable;
    bool_t head_resizable;
    bool_t mouse_down;
    bool_t focused;
    bool_t multisel;
    bool_t preserve;
    bool_t hlines;
    bool_t vlines;
    bool_t recompute_width;
    bool_t recompute_height;
    uint32_t hkey_scroll;
    Listener *OnData;
    Listener *OnSelect;
    Listener *OnRowClick;
    Listener *OnHeaderClick;
    Window *window;
};

/*---------------------------------------------------------------------------*/

static void i_OnDraw(TData *data, Event *e);
static void i_OnOverlay(TData *data, Event *e);
static void i_OnSize(TData *data, Event *e);
static void i_OnExit(TData *data, Event *e);
static void i_OnMove(TData *data, Event *e);
static void i_OnWheel(TData *data, Event *e);
static void i_OnDown(TData *data, Event *e);
static void i_OnUp(TData *data, Event *e);
static void i_OnDrag(TData *data, Event *e);
static void i_OnKeyDown(TData *data, Event *e);
static void i_OnKeyUp(TData *data, Event *e);
static void i_OnFocus(TData *data, Event *e);
static void i_OnScroll(TData *data, Event *e);
static void i_destroy_data(TData **data);
static void i_set_empty(TableView *view);
static void i_set_uint32(TableView *view, const uint32_t value);

/*---------------------------------------------------------------------------*/

static VCtrlTbl i_TABLEVIEW_TLB = {
    "TableView",
    (FPtr_event_handler)i_OnDraw,
    (FPtr_event_handler)i_OnOverlay,
    (FPtr_event_handler)i_OnSize,
    NULL, /* OnEnter */
    (FPtr_event_handler)i_OnExit,
    (FPtr_event_handler)i_OnMove,
    (FPtr_event_handler)i_OnDown,
    (FPtr_event_handler)i_OnUp,
    NULL, /* OnClick */
    (FPtr_event_handler)i_OnDrag,
    (FPtr_event_handler)i_OnWheel,
    (FPtr_event_handler)i_OnKeyDown,
    (FPtr_event_handler)i_OnKeyUp,
    (FPtr_event_handler)i_OnFocus,
    NULL, /* OnResignFocus */
    NULL, /* OnAcceptFocus */
    (FPtr_event_handler)i_OnScroll,
    (FPtr_destroy)i_destroy_data,
    NULL, /* func_locale */
    NULL, /* func_natural */
    (FPtr_gctx_call)i_set_empty,
    (FPtr_gctx_set_uint32)i_set_uint32,
    NULL, /* func_int32 */
    NULL /* func_image*/};

/*---------------------------------------------------------------------------*/

DeclSt(Column);
DeclSt(TNode);
static const uint32_t i_COLUMN_PADDING = 10;
static const uint32_t i_TREE_INDENT = 16;
static const uint32_t i_ROW_PADDING = 4;
static const uint32_t i_COLUMN_MIN_DISPLAY = 15;
static const uint32_t i_BOTTOM_PADDING = 10;
static const uint32_t i_DOCUMENT_RIGHT_MARGIN = 20;
static const uint32_t i_HORIZONTAL_KEY_SCROLL = 20;
static const uint32_t i_MOUSE_HEADER_RESIZE = 3;
static const char_t *i_EMPTY_TEXT = "";

/*---------------------------------------------------------------------------*/

static TData *i_create_data(void)
{
    TData *data = heap_new0(TData);
    data->font = font_system(font_regular_size(), 0);
    data->head_font = font_copy(data->font);
    data->columns = arrst_create(Column);
    data->selected = arrst_create(uint32_t);
    data->focus_align = ENUM_MAX(align_t);
    data->focus_row = UINT32_MAX;
    data->mouse_row = UINT32_MAX;
    data->mouse_head = UINT32_MAX;
    data->mouse_sep = UINT32_MAX;
    data->resize_mouse_x = UINT32_MAX;
    data->resize_col_width = UINT32_MAX;
    data->head_visible = TRUE;
    data->head_height_forced = UINT32_MAX;
    data->row_height_forced = UINT32_MAX;
    data->freeze_col_id = UINT32_MAX;
    data->tree_col_id = UINT32_MAX;
    data->hkey_scroll = i_HORIZONTAL_KEY_SCROLL;
    data->multisel_mode = ekCTRL_MSEL_NO;
    data->cursor = ekGUI_CURSOR_ARROW;
    return data;
}

/*---------------------------------------------------------------------------*/

static void i_remove_column(Column *column)
{
    arrpt_destroy(&column->head_text, str_destroy, String);
    font_destroy(&column->font);
}

/*---------------------------------------------------------------------------*/

static void i_destroy_data(TData **data)
{
    cassert_no_null(data);
    cassert_no_null(*data);
    scrollview_destroy(&(*data)->sview);
    font_destroy(&(*data)->font);
    font_destroy(&(*data)->head_font);
    listener_destroy(&(*data)->OnData);
    listener_destroy(&(*data)->OnSelect);
    listener_destroy(&(*data)->OnRowClick);
    listener_destroy(&(*data)->OnHeaderClick);
    arrst_destroy(&(*data)->columns, i_remove_column, Column);
    arrst_destroy(&(*data)->selected, NULL, uint32_t);
    arrst_destopt(&(*data)->tree_nodes, NULL, TNode);
    heap_delete(data, TData);
}

/*---------------------------------------------------------------------------*/

static void i_cell_data(TableView *view, const TData *data, const uint32_t col_id, const uint32_t row_id, const Column *col, EvTbCell *cell)
{
    cassert_no_null(data);
    cassert_no_null(col);
    cassert_no_null(cell);
    cell->text = i_EMPTY_TEXT;
    cell->icon = NULL;
    cell->align = col->dalign;
    cell->color = kCOLOR_DEFAULT;

    if (data->OnData != NULL)
    {
        EvTbPos pos;
        pos.col = col_id;
        pos.row = row_id;
        pos.node = NULL;
        if (data->tree_col_id != UINT32_MAX)
        {
            const TNode *tnode = arrst_get_const(data->tree_nodes, row_id, TNode);
            cassert_no_null(tnode);
            pos.node = tnode->node;
        }
        listener_event(data->OnData, ekGUI_EVENT_TBL_CELL, view, &pos, cell, TableView, EvTbPos, EvTbCell);
    }
}

/*---------------------------------------------------------------------------*/

static void i_draw_cell(const EvTbCell *cell, DCtx *ctx, const Column *col, const uint32_t x, const uint32_t y, const uint32_t width, ctrl_state_t state)
{
    cassert_no_null(col);
    cassert_no_null(cell);
    switch (col->type)
    {
    case ekCTYPE_TEXT:
        if (width > i_COLUMN_MIN_DISPLAY && width > i_COLUMN_PADDING)
        {
            uint32_t twidth = width - i_COLUMN_PADDING;
            uint32_t xpos = x + i_COLUMN_PADDING / 2;

            draw_font(ctx, col->font);

            /* Icon drawing */
            if (col->icon_height > 0 && cell->icon != NULL)
            {
                Image *trimmed_icon = NULL;
                uint32_t iwidth = image_width(cell->icon);
                cassert(image_height(cell->icon) == col->icon_height);

                if (iwidth > twidth)
                {
                    trimmed_icon = image_trim(cell->icon, 0, 0, twidth, image_height(cell->icon));
                    iwidth = twidth;
                }

                drawctrl_image(ctx, trimmed_icon ? trimmed_icon : cell->icon, (int32_t)xpos, (int32_t)(y + col->yicon));
                twidth -= iwidth;
                xpos += iwidth;

                if (twidth > col->hmargin)
                {
                    twidth -= col->hmargin;
                    xpos += col->hmargin;
                }
                else
                {
                    twidth = 0;
                }

                ptr_destopt(image_destroy, &trimmed_icon, Image);
            }

            /* Text drawing. At least, a few chars to draw */
            if (twidth > i_COLUMN_MIN_DISPLAY)
            {
                if (cell->align != ekJUSTIFY)
                {
                    draw_text_width(ctx, (real32_t)twidth);
                    draw_text_trim(ctx, ekELLIPEND);
                }
                else
                {
                    draw_text_width(ctx, (real32_t)twidth);
                    draw_text_trim(ctx, ekELLIPNONE);
                }

                draw_text_halign(ctx, cell->align);
                draw_text_color(ctx, cell->color);
                drawctrl_text(ctx, cell->text, (int32_t)xpos, (int32_t)(y + col->ytext), state);
            }
        }
        break;

    default:
        cassert_default(col->type);
    }
}

/*---------------------------------------------------------------------------*/

static uint32_t i_num_visible_rows(const uint32_t view_height, const uint32_t head_height, const uint32_t row_height, const uint32_t sty)
{
    if (view_height >= head_height)
    {
        uint32_t y = sty + head_height;
        uint32_t height = view_height - head_height;
        uint32_t first = row_height - (y % row_height);
        uint32_t nrows = 1;

        /* Visible pixels of first row */
        if (height <= first)
            return nrows;

        height -= first;
        nrows += height / row_height;

        if (height % row_height != 0)
            nrows += 1;

        return nrows;
    }

    /* View is too small or header too big */
    return 0;
}

/*---------------------------------------------------------------------------*/

static uint32_t i_freezed_width(const ArrSt(Column) *columns, const uint32_t freeze_col_id)
{
    uint32_t width = 0;

    if (freeze_col_id != UINT32_MAX)
    {
        const Column *col = arrst_all_const(columns, Column);
        uint32_t i = 0;
        for (i = 0; i <= freeze_col_id; ++i)
            width += col[i].width;
    }

    return width;
}

/*---------------------------------------------------------------------------*/

static void i_visible_cols(const ArrSt(Column) *columns, const uint32_t freeze_width, const uint32_t freeze_col_id, const uint32_t stx, const uint32_t width, uint32_t *stcol, uint32_t *edcol, uint32_t *x)
{
    uint32_t lx = 0, st = UINT32_MAX, ed = UINT32_MAX;
    cassert_no_null(stcol);
    cassert_no_null(edcol);
    cassert_no_null(x);

    arrst_foreach_const(col, columns, Column)
        {
            if (st == UINT32_MAX)
            {
                /* The column is completely to the left of the visible area */
                if (lx + col->width > stx + freeze_width)
                {
                    if (freeze_col_id == UINT32_MAX || freeze_col_id < col_i)
                    {
                        st = col_i;
                        *x = lx;
                    }
                }
            }
            else if (lx > stx + width)
            {
                /* The column is completely to the right of the visible area */
                ed = col_i;
                break;
            }

            lx += col->width;
        }
    arrst_end()

    if (st == UINT32_MAX)
    {
        cassert(ed == UINT32_MAX);
    }
    else if (ed == UINT32_MAX)
    {
        ed = arrst_size(columns, Column);
    }

    *stcol = st;
    *edcol = ed;
}

/*---------------------------------------------------------------------------*/

static int i_uint32_cmp(const uint32_t *u1, const uint32_t *u2)
{
    return (*u1 > *u2) ? 1 : (*u1 < *u2) ? -1 : 0;
}

/*---------------------------------------------------------------------------*/

static bool_t i_row_is_selected(const ArrSt(uint32_t) *selected, const uint32_t row)
{
    const uint32_t *elem = arrst_bsearch_const(selected, i_uint32_cmp, &row, NULL, uint32_t, uint32_t);
    return (bool_t)(elem != NULL);
}

/*---------------------------------------------------------------------------*/

static void i_draw_tree_marker(DCtx *ctx, const uint32_t x, const uint32_t y, const uint32_t row_height, const TNode *tnode)
{
    cassert_no_null(tnode);
    if (tnode->children == TRUE)
    {
        V2Df points[3];
        real32_t cx = (real32_t)x + (real32_t)(tnode->depth * i_TREE_INDENT) + (real32_t)i_TREE_INDENT / 2;
        real32_t cy = (real32_t)y + (real32_t)row_height / 2;
        draw_fill_color(ctx, gui_label_color());

        if (tnode->expanded == TRUE)
        {
            /* Down-pointing triangle (expanded ▼) */
            points[0].x = cx - 5;
            points[0].y = cy - 3;
            points[1].x = cx + 5;
            points[1].y = cy - 3;
            points[2].x = cx;
            points[2].y = cy + 4;
        }
        else
        {
            /* Right-pointing triangle (collapsed ▶) */
            points[0].x = cx - 3;
            points[0].y = cy - 5;
            points[1].x = cx - 3;
            points[1].y = cy + 5;
            points[2].x = cx + 4;
            points[2].y = cy;
        }

        draw_polygon(ctx, ekFILL, points, 3);
    }
}

/*---------------------------------------------------------------------------*/

static uint32_t i_draw_row_cols(TableView *view, TData *data, DCtx *ctx, const Column *cols, const uint32_t row, const uint32_t y, const uint32_t stcol, const uint32_t edcol, const uint32_t start_x, const ctrl_state_t state)
{
    uint32_t j, lx = start_x;
    for (j = stcol; j < edcol; ++j)
    {
        if (cols[j].width > 0)
        {
            uint32_t cell_x = lx;
            uint32_t cell_width = cols[j].width;
            EvTbCell cell;
            i_cell_data(view, data, j, row, &cols[j], &cell);

            if (j == data->tree_col_id)
            {
                const TNode *tnode = arrst_get_const(data->tree_nodes, row, TNode);
                uint32_t indent = (tnode->depth + 1) * i_TREE_INDENT;
                i_draw_tree_marker(ctx, cell_x, y, data->row_height, tnode);
                if (cell_width > indent)
                {
                    cell_x += indent;
                    cell_width -= indent;
                }
                else
                {
                    cell_x += cell_width;
                    cell_width = 0;
                }
            }

            i_draw_cell(&cell, ctx, cols + j, cell_x, y, cell_width, state);
            lx += cols[j].width;
        }
    }
    return lx;
}

/*---------------------------------------------------------------------------*/

static void i_OnDraw(TData *data, Event *e)
{
    const EvDraw *p = event_params(e, EvDraw);
    uint32_t freeze_width = UINT32_MAX;
    uint32_t nc = 0, nr = 0;
    cassert_no_null(data);

    freeze_width = i_freezed_width(data->columns, data->freeze_col_id);
    nc = arrst_size(data->columns, Column);
    nr = data->num_rows;

    if (freeze_width < (uint32_t)p->width)
        drawctrl_clear(p->ctx, (int32_t)p->x + (int32_t)freeze_width, (int32_t)p->y, (uint32_t)p->width - freeze_width, (uint32_t)p->height);

    if (nc > 0 && nr > 0)
    {
        TableView *view = cast(event_sender(e, View), TableView);
        uint32_t stx = (uint32_t)p->x;
        uint32_t sty = (uint32_t)p->y;
        uint32_t head_height = 0;
        const Column *cols = arrst_all(data->columns, Column);
        uint32_t strow = UINT32_MAX;
        uint32_t edrow = UINT32_MAX;
        uint32_t vrows = UINT32_MAX;
        uint32_t stcol = UINT32_MAX;
        uint32_t edcol = UINT32_MAX;
        uint32_t xmin = UINT32_MAX;
        uint32_t xmax = UINT32_MAX;
        uint32_t y = UINT32_MAX;
        int32_t focus_x = INT32_MAX;
        int32_t focus_y = INT32_MAX;
        uint32_t focus_width = UINT32_MAX;
        uint32_t focus_height = UINT32_MAX;
        ctrl_state_t focus_state = ENUM_MAX(ctrl_state_t);
        uint32_t i;

        if (data->head_visible == TRUE)
            head_height = data->head_height;

        strow = sty / data->row_height;
        vrows = i_num_visible_rows((uint32_t)p->height, head_height, data->row_height, sty);
        edrow = min_u32(nr, strow + vrows);
        i_visible_cols(data->columns, freeze_width, data->freeze_col_id, stx, (uint32_t)p->width, &stcol, &edcol, &xmin);

        /*
        #include "bstd.h"
        bstd_printf("X: %d Y: %d W: %d H: %d\n", (uint32_t)p->x, (uint32_t)p->y, (uint32_t)p->width, (uint32_t)p->height);
        bstd_printf("CX: %d CY: %d\n", data->control_width, data->control_height);
        bstd_printf("AX: %d AY: %d\n", data->content_width, data->content_height);
        bstd_printf("StRow: %d EdRow: %d\n", strow, edrow);
        bstd_printf("StCol: %d EdCol: %d X:%d\n", stcol, edcol, xmin);
        */

        y = head_height + (strow * data->row_height);

        if (data->OnData != NULL)
        {
            EvTbRect rect;
            rect.stcol = stcol;
            rect.edcol = edcol;
            rect.strow = strow;
            rect.edrow = edrow;
            listener_event(data->OnData, ekGUI_EVENT_TBL_BEGIN, view, &rect, NULL, TableView, EvTbRect, void);
        }

        for (i = strow; i < edrow; ++i)
        {
            ctrl_state_t state = data->focused == TRUE ? ekCTRL_STATE_NORMAL : ekCTRL_STATE_BKNORMAL;
            bool_t draw_row = FALSE;
            bool_t selected = i_row_is_selected(data->selected, i);
            if (selected == TRUE)
            {
                state = data->focused == TRUE ? ekCTRL_STATE_PRESSED : ekCTRL_STATE_BKPRESSED;
                draw_row = TRUE;
            }
            else if (i == data->mouse_row)
            {
                state = data->focused == TRUE ? ekCTRL_STATE_HOT : ekCTRL_STATE_BKHOT;
                draw_row = TRUE;
            }

            /* Row background color fill */
            if (draw_row == TRUE)
                drawctrl_fill(p->ctx, 0, (int32_t)y, data->fill_width, data->row_height, state);

            xmax = i_draw_row_cols(view, data, p->ctx, cols, i, y, stcol, edcol, xmin, state);

            if (data->focused == TRUE && data->focus_row == i)
            {
                focus_x = freeze_width > 0 ? (int32_t)stx : 0;
                focus_y = (int32_t)y;
                focus_width = data->fill_width - (uint32_t)focus_x;
                focus_height = data->row_height;
                focus_state = state;
            }

            y += data->row_height;
        }

        /* Draw the freezed columns */
        if (freeze_width > 0)
        {
            drawctrl_clear(p->ctx, (int32_t)p->x, (int32_t)p->y, freeze_width, (uint32_t)p->height);

            y = head_height + (strow * data->row_height);

            for (i = strow; i < edrow; ++i)
            {
                ctrl_state_t state = data->focused == TRUE ? ekCTRL_STATE_NORMAL : ekCTRL_STATE_BKNORMAL;
                bool_t draw_row = FALSE;
                bool_t selected = i_row_is_selected(data->selected, i);
                if (selected == TRUE)
                {
                    state = data->focused == TRUE ? ekCTRL_STATE_PRESSED : ekCTRL_STATE_BKPRESSED;
                    draw_row = TRUE;
                }
                else if (i == data->mouse_row)
                {
                    state = data->focused == TRUE ? ekCTRL_STATE_HOT : ekCTRL_STATE_BKHOT;
                    draw_row = TRUE;
                }

                /* Row background color fill */
                if (draw_row == TRUE)
                    drawctrl_fill(p->ctx, (int32_t)stx, (int32_t)y, freeze_width, data->row_height, state);

                i_draw_row_cols(view, data, p->ctx, cols, i, y, 0, data->freeze_col_id + 1, stx, state);

                y += data->row_height;
            }
        }

        if (data->hlines == TRUE || data->vlines == TRUE)
        {
            draw_antialias(p->ctx, FALSE);
            draw_line_color(p->ctx, gui_line_color());

            if (data->hlines == TRUE)
            {
                y = head_height + strow * data->row_height;
                for (i = strow; i < edrow; ++i)
                {
                    if (i > 0 || data->head_visible == TRUE)
                        drawctrl_line(p->ctx, (int32_t)stx, (int32_t)y, (int32_t)xmax, (int32_t)y);
                    y += data->row_height;
                }

                drawctrl_line(p->ctx, (int32_t)stx, (int32_t)y, (int32_t)xmax, (int32_t)y);
            }

            if (data->vlines == TRUE)
            {
                uint32_t j;
                uint32_t x = xmin;
                uint32_t ymin = head_height + (strow * data->row_height);
                uint32_t ymax = ymin + (edrow - strow) * data->row_height;

                for (j = stcol; j < edcol; ++j)
                {
                    if (cols[j].width > 0)
                    {
                        /* Don't draw vertial line if is in freezed area */
                        if (x > stx + freeze_width)
                            drawctrl_line(p->ctx, (int32_t)x, (int32_t)ymin, (int32_t)x, (int32_t)ymax);

                        x += cols[j].width;
                    }
                }

                drawctrl_line(p->ctx, (int32_t)x, (int32_t)ymin, (int32_t)x, (int32_t)ymax);

                /* Draw vertial line if is in freezed area */
                if (data->freeze_col_id != UINT32_MAX)
                {
                    x = stx;
                    for (j = 0; j <= data->freeze_col_id; ++j)
                    {
                        x += cols[j].width;
                        if (cols[j].width > 0)
                            drawctrl_line(p->ctx, (int32_t)x, (int32_t)ymin, (int32_t)x, (int32_t)ymax);
                    }
                }
            }

            draw_antialias(p->ctx, TRUE);
        }

        /* The focus rectangle will we draw on top of the grid lines */
        if (focus_x != INT32_MAX)
            drawctrl_focus(p->ctx, focus_x, focus_y, focus_width, focus_height, focus_state);

        if (data->OnData != NULL)
        {
            listener_event(data->OnData, ekGUI_EVENT_TBL_END, view, NULL, NULL, TableView, void, void);
        }
    }
}

/*---------------------------------------------------------------------------*/

static void i_draw_header(DCtx *ctx, const TData *data, const Column *col, const uint32_t col_i, const int32_t x)
{
    ctrl_state_t state = ekCTRL_STATE_NORMAL;
    int32_t tx = x + (int32_t)i_COLUMN_PADDING / 2;
    int32_t ty = (int32_t)data->head_yoffset;

    cassert_no_null(data);
    cassert_no_null(col);

    if (col_i == data->mouse_head)
    {
        if (data->mouse_down == TRUE && data->head_clickable == TRUE)
        {
            state = ekCTRL_STATE_PRESSED;
            tx += 1;
            ty += 1;
        }
        else
        {
            state = ekCTRL_STATE_HOT;
        }
    }
    else if (col_i == data->mouse_sep)
    {
        state = ekCTRL_STATE_HOT;
    }

    drawctrl_header(ctx, x, 0, col->width, data->head_height, state);

    if (col->width > i_COLUMN_MIN_DISPLAY)
    {
        if (col->align != ekJUSTIFY)
        {
            draw_text_width(ctx, (real32_t)(col->width - i_COLUMN_PADDING));
            draw_text_trim(ctx, ekELLIPEND);
        }

        draw_text_halign(ctx, col->align);
        arrpt_foreach_const(text, col->head_text, String)
            draw_text_color(ctx, kCOLOR_DEFAULT);
            drawctrl_text(ctx, tc(text), tx, ty, data->focused ? ekCTRL_STATE_NORMAL : ekCTRL_STATE_BKNORMAL);
            ty += (int32_t)data->head_line_height;
        arrpt_end()

        if (col->indicator != 0)
            drawctrl_indicator(ctx, x, 0, col->width, data->head_height, col->indicator);
    }
}

/*---------------------------------------------------------------------------*/

static void i_OnOverlay(TData *data, Event *e)
{
    cassert_no_null(data);
    if (data->head_visible == TRUE)
    {
        const EvDraw *p = event_params(e, EvDraw);
        const Column *cols = arrst_all(data->columns, Column);
        uint32_t control_width = scrollview_control_width(data->sview);
        uint32_t freeze_width = i_freezed_width(data->columns, data->freeze_col_id);
        uint32_t stx = UINT32_MAX;
        uint32_t stcol = UINT32_MAX;
        uint32_t edcol = UINT32_MAX;
        uint32_t x = UINT32_MAX;
        int32_t lx;
        uint32_t i;

        {
            V2Df pos;
            View *view = event_sender(e, View);
            view_viewport(view, &pos, NULL);
            stx = (uint32_t)pos.x;
        }

        i_visible_cols(data->columns, freeze_width, data->freeze_col_id, stx, control_width, &stcol, &edcol, &x);
        lx = (int32_t)x - (int32_t)stx;
        draw_font(p->ctx, data->head_font);

        for (i = stcol; i < edcol; ++i)
        {
            i_draw_header(p->ctx, data, &cols[i], i, lx);
            lx += (int32_t)cols[i].width;
        }

        if ((uint32_t)lx < control_width)
        {
            drawctrl_header(p->ctx, lx, 0, control_width - (uint32_t)lx, data->head_height, ekCTRL_STATE_NORMAL);
        }

        /* Draw the freezed headers */
        if (freeze_width > 0)
        {
            int32_t fx = 0;
            for (i = 0; i <= data->freeze_col_id; ++i)
            {
                i_draw_header(p->ctx, data, &cols[i], i, fx);
                fx += (int32_t)cols[i].width;
            }
        }
    }
}

/*---------------------------------------------------------------------------*/

static ___INLINE uint32_t i_font_height(const Font *font)
{
    return (uint32_t)bmath_ceilf(font_height(font));
}

/*---------------------------------------------------------------------------*/

static uint32_t i_col_height(const Column *col)
{
    cassert_no_null(col);
    switch (col->type)
    {
    case ekCTYPE_TEXT:
    {
        uint32_t height = i_font_height(col->font);
        if (height < col->icon_height)
            height = col->icon_height;
        height += i_ROW_PADDING;
        return height;
    }

    default:
        cassert_default(col->type);
    }

    return 0;
}

/*---------------------------------------------------------------------------*/

static void i_col_y_offset(Column *col, const uint32_t row_height)
{
    cassert_no_null(col);
    switch (col->type)
    {
    case ekCTYPE_TEXT:
    {
        uint32_t fheight = i_font_height(col->font);
        cassert(row_height >= fheight);
        cassert(row_height >= col->icon_height);

        col->ytext = (row_height - fheight) / 2;
        col->ytext += 1;

        col->yicon = (row_height - col->icon_height) / 2;
        if ((row_height - col->icon_height) % 2 == 1)
            col->yicon += 1;

        break;
    }

    default:
        cassert_default(col->type);
    }
}

/*---------------------------------------------------------------------------*/

static void i_head_height(TData *data)
{
    uint32_t num_lines = 1;
    cassert_no_null(data);

    arrst_foreach_const(col, data->columns, Column)
        uint32_t n = arrpt_size(col->head_text, String);
        if (n > num_lines)
            num_lines = n;
    arrst_end()

    if (data->head_height_forced != UINT32_MAX)
    {
        data->head_height = data->head_height_forced;
        data->head_line_height = data->head_height / num_lines;
    }
    else
    {
        data->head_line_height = i_font_height(data->head_font);
        data->head_height = data->head_line_height * num_lines;
        data->head_height += 2 * drawctrl_row_padding(NULL);
    }

    data->head_yoffset = (data->head_height - (data->head_line_height * num_lines)) / 2;
}

/*---------------------------------------------------------------------------*/

static void i_row_height(TData *data)
{
    cassert_no_null(data);
    if (data->row_height_forced == UINT32_MAX)
    {
        data->row_height = 0;
        arrst_foreach(col, data->columns, Column)
            uint32_t height = i_col_height(col);
            if (height > data->row_height)
                data->row_height = height;
        arrst_end()

        /* Fix crash if no column defined */
        if (data->row_height == 0)
            data->row_height = 15;

        if (data->hlines == TRUE)
            data->row_height += 1;
    }
    else
    {
        data->row_height = data->row_height_forced;
    }

    arrst_foreach(col, data->columns, Column)
        i_col_y_offset(col, data->row_height);
    arrst_end()
}

/*---------------------------------------------------------------------------*/

static void i_document_size(TData *data)
{
    uint32_t twidth = 0;
    uint32_t theight = 0;
    bool_t update = FALSE;
    cassert_no_null(data);

    /* Document width has been invalidated */
    if (data->recompute_width == TRUE)
    {
        arrst_foreach(col, data->columns, Column)
            twidth += col->width;
        arrst_end()

        data->fill_width = twidth;
        data->recompute_width = FALSE;
        update = TRUE;
    }
    else
    {
        twidth = data->fill_width;
    }

    twidth += i_DOCUMENT_RIGHT_MARGIN;

    /* Document height has been invalidated */
    theight = data->num_rows * data->row_height + i_BOTTOM_PADDING;

    if (data->head_visible == TRUE)
        theight += data->head_height;

    if (data->recompute_height == TRUE)
    {
        data->recompute_height = FALSE;
        update = TRUE;
    }

    if (update == TRUE)
        scrollview_content_size(data->sview, twidth, theight, 10, data->row_height);
}

/*---------------------------------------------------------------------------*/

static void i_scroll_to_row(TData *data, const uint32_t row, const align_t align)
{
    uint32_t control_height = 0;
    uint32_t ypos = UINT32_MAX;

    cassert_no_null(data);
    control_height = scrollview_control_height(data->sview);

    /* The view must be realized (dimensioned) */
    cassert(control_height > 0);

    switch (align)
    {
    case ekTOP:
        ypos = row * data->row_height;
        break;

    case ekCENTER:
    {
        uint32_t offset = 0;
        ypos = (row + 1) * data->row_height + i_BOTTOM_PADDING;

        if (data->head_visible == TRUE)
        {
            ypos += data->head_height;
            offset = control_height / 2 + data->head_height;
        }
        else
        {
            offset = control_height / 2;
        }

        if (ypos > offset)
            ypos -= offset;
        else
            ypos = 0;
        break;
    }

    case ekBOTTOM:
        ypos = (row + 1) * data->row_height + i_BOTTOM_PADDING;

        if (data->head_visible == TRUE)
            ypos += data->head_height;

        if (ypos > control_height)
            ypos -= control_height;
        else
            ypos = 0;
        break;

    case ekJUSTIFY:
    default:
        cassert_default(align);
    }

    cassert(ypos != UINT32_MAX);
    scrollview_scroll_y_visible(data->sview, ypos, TRUE);
}

/*---------------------------------------------------------------------------*/

static void i_OnSize(TData *data, Event *e)
{
    const EvSize *p = event_params(e, EvSize);
    View *view = event_sender(e, View);
    unref(view);
    cassert_no_null(data);
    scrollview_control_size(data->sview, (uint32_t)p->width, (uint32_t)p->height);
    i_head_height(data);
    i_row_height(data);

    data->recompute_width = TRUE;
    data->recompute_height = TRUE;
    i_document_size(data);

    if (data->focus_align != ENUM_MAX(align_t))
    {
        cassert(data->focus_row < data->num_rows);
        i_scroll_to_row(data, data->focus_row, data->focus_align);
        data->focus_align = ENUM_MAX(align_t);
    }
}

/*---------------------------------------------------------------------------*/

static ___INLINE void i_set_cursor(View *view, TData *data, const gui_cursor_t cursor)
{
    if (data->cursor != cursor)
    {
        if (data->window == NULL)
            data->window = _component_get_window(cast(view, GuiComponent));
        window_cursor(data->window, cursor, NULL, 0, 0);
        data->cursor = cursor;
    }
}

/*---------------------------------------------------------------------------*/

static void i_mouse_in_header(TData *data, const Column *cols, const uint32_t stcol, const uint32_t edcol, const uint32_t stx, uint32_t mouse_x)
{
    uint32_t i = 0, x = stx;
    cassert_no_null(data);
    cassert(data->mouse_head == UINT32_MAX);
    cassert(data->mouse_sep == UINT32_MAX);

    for (i = stcol; i < edcol; ++i)
    {
        if (data->head_resizable == TRUE && cols[i].resizable == TRUE)
        {
            uint32_t sep_st = x + cols[i].width - i_MOUSE_HEADER_RESIZE;
            uint32_t sep_ed = x + cols[i].width + i_MOUSE_HEADER_RESIZE;

            /* If some columns are width = 0, chose the right-most */
            if (mouse_x >= sep_st && mouse_x <= sep_ed)
            {
                data->mouse_sep = i;
                data->mouse_head = UINT32_MAX;
            }
        }

        if (data->mouse_sep == UINT32_MAX && mouse_x > x && mouse_x <= x + cols[i].width)
        {
            data->mouse_head = i;
            break;
        }

        x += cols[i].width;
    }
}

/*---------------------------------------------------------------------------*/

static void i_mouse_hover(View *view, TData *data, const uint32_t mouse_x, const uint32_t mouse_y, const uint32_t mouse_ly)
{
    uint32_t content_width = 0;
    cassert_no_null(data);
    data->mouse_row = UINT32_MAX;
    data->mouse_head = UINT32_MAX;
    data->mouse_sep = UINT32_MAX;
    content_width = scrollview_content_width(data->sview);

    if (mouse_x < content_width)
    {
        uint32_t head_height = 0;

        if (data->head_visible == TRUE)
            head_height = data->head_height;

        if (head_height > 0)
        {
            if (mouse_ly >= head_height)
                data->mouse_row = (mouse_y - head_height) / data->row_height;
        }
        else
        {
            data->mouse_row = mouse_y / data->row_height;
        }

        /* Mouse is over header */
        if (data->mouse_row == UINT32_MAX)
        {
            const Column *cols = arrst_all(data->columns, Column);
            uint32_t freeze_width = i_freezed_width(data->columns, data->freeze_col_id);
            uint32_t stx = UINT32_MAX;
            uint32_t stcol = UINT32_MAX;
            uint32_t edcol = UINT32_MAX;
            uint32_t x = UINT32_MAX;
            uint32_t control_width = scrollview_control_width(data->sview);

            {
                V2Df pos;
                view_viewport(view, &pos, NULL);
                stx = (uint32_t)pos.x;
            }

            i_visible_cols(data->columns, freeze_width, data->freeze_col_id, stx, control_width, &stcol, &edcol, &x);

            cassert(mouse_x >= stx);
            if (freeze_width == 0 || (mouse_x - stx) > freeze_width)
                i_mouse_in_header(data, cols, stcol, edcol, x, mouse_x);

            /* Check if mouse is over freezed header */
            if (data->freeze_col_id != UINT32_MAX)
            {
                if (data->mouse_head == UINT32_MAX && data->mouse_sep == UINT32_MAX)
                    i_mouse_in_header(data, cols, 0, data->freeze_col_id + 1, 0, mouse_x - stx);
            }

            if (data->mouse_sep != UINT32_MAX)
                i_set_cursor(view, data, ekGUI_CURSOR_SIZEWE);
            else
                i_set_cursor(view, data, ekGUI_CURSOR_ARROW);
        }
        else
        {
            bool_t hand = FALSE;
            if (data->tree_col_id != UINT32_MAX && data->mouse_row < data->num_rows)
            {
                const TNode *tnode = arrst_get_const(data->tree_nodes, data->mouse_row, TNode);
                if (tnode->children == TRUE)
                {
                    const Column *cols = arrst_all_const(data->columns, Column);
                    uint32_t tree_col_x = 0;
                    uint32_t j;

                    for (j = 0; j < data->tree_col_id; ++j)
                        tree_col_x += cols[j].width;

                    if (data->tree_col_id <= data->freeze_col_id)
                    {
                        V2Df vpos;
                        view_viewport(view, &vpos, NULL);
                        tree_col_x += (uint32_t)vpos.x;
                    }

                    if (mouse_x >= tree_col_x)
                    {
                        uint32_t rel_x = mouse_x - tree_col_x;
                        if (rel_x >= tnode->depth * i_TREE_INDENT && rel_x < (tnode->depth + 1) * i_TREE_INDENT)
                            hand = TRUE;
                    }
                }
            }
            i_set_cursor(view, data, hand == TRUE ? ekGUI_CURSOR_HAND : ekGUI_CURSOR_ARROW);
        }
    }
}

/*---------------------------------------------------------------------------*/

static void i_OnMove(TData *data, Event *e)
{
    const EvMouse *p = event_params(e, EvMouse);
    View *view = event_sender(e, View);
    cassert_no_null(data);
    cassert(data->mouse_down == FALSE);
    i_mouse_hover(view, data, (uint32_t)p->x, (uint32_t)p->y, (uint32_t)p->ly);
    view_update(view);
}

/*---------------------------------------------------------------------------*/

static void i_OnWheel(TData *data, Event *e)
{
    cassert_no_null(data);
    if (data->mouse_down == FALSE)
    {
        const EvWheel *p = event_params(e, EvWheel);
        View *view = event_sender(e, View);
        i_mouse_hover(view, data, (uint32_t)p->x, (uint32_t)p->y, (uint32_t)p->ly);
        view_update(view);
    }
}

/*---------------------------------------------------------------------------*/

static void i_OnDrag(TData *data, Event *e)
{
    cassert_no_null(data);
    cassert(data->mouse_down == TRUE);
    if (data->mouse_sep != UINT32_MAX)
    {
        /* Column resizing */
        const EvMouse *p = event_params(e, EvMouse);
        View *view = event_sender(e, View);
        int32_t col_width = (int32_t)data->resize_col_width + (int32_t)p->x - (int32_t)data->resize_mouse_x;
        Column *col = arrst_get(data->columns, data->mouse_sep, Column);

        if (col_width < (int32_t)col->min_width)
            col->width = col->min_width;
        else if ((uint32_t)col_width > col->max_width)
            col->width = col->max_width;
        else
            col->width = (uint32_t)col_width;

        data->recompute_width = TRUE;
        i_document_size(data);
        view_update(view);
    }
}

/*---------------------------------------------------------------------------*/

static void i_OnExit(TData *data, Event *e)
{
    View *view = event_sender(e, View);
    cassert_no_null(data);
    data->mouse_row = UINT32_MAX;
    data->mouse_head = UINT32_MAX;
    data->mouse_sep = UINT32_MAX;
    if (data->mouse_down == FALSE)
        i_set_cursor(view, data, ekGUI_CURSOR_ARROW);
    view_update(view);
    unref(e);
}

/*---------------------------------------------------------------------------*/

static void i_OnFocus(TData *data, Event *e)
{
    View *view = event_sender(e, View);
    const bool_t *p = event_params(e, bool_t);
    cassert_no_null(data);
    data->focused = *p;
    if (data->focused == TRUE && data->focus_row == UINT32_MAX && data->num_rows > 0)
        data->focus_row = 0;
    view_update(view);
}

/*---------------------------------------------------------------------------*/

static bool_t i_is_only_selected(const ArrSt(uint32_t) *selected, const uint32_t row)
{
    if (arrst_size(selected, uint32_t) != 1)
        return FALSE;
    return (bool_t)(*arrst_first_const(selected, uint32_t) == row);
}

/*---------------------------------------------------------------------------*/

static bool_t i_select(TableView *view, TData *data, const uint32_t row, const uint32_t strow, const bool_t bymouse)
{
    bool_t change_sel = FALSE;
    cassert_no_null(data);
    if (data->multisel_mode == ekCTRL_MSEL_NO)
    {
        if (data->multisel == FALSE || data->preserve == FALSE)
        {
            if (i_is_only_selected(data->selected, row) == FALSE)
            {
                arrst_clear(data->selected, NULL, uint32_t);
                arrst_append(data->selected, row, uint32_t);
                change_sel = TRUE;
            }
        }
    }
    else if (data->multisel_mode == ekCTRL_MSEL_SINGLE)
    {
        if (bymouse == TRUE)
        {
            uint32_t pos = 0;
            uint32_t *elem = arrst_bsearch(data->selected, i_uint32_cmp, &row, &pos, uint32_t, uint32_t);
            if (elem != NULL)
                arrst_delete(data->selected, pos, NULL, uint32_t);
            else
                arrst_insert(data->selected, pos, row, uint32_t);
            change_sel = TRUE;
        }
    }
    else if (data->multisel_mode == ekCTRL_MSEL_BURST)
    {
        if (bymouse == FALSE)
        {
            uint32_t i, st, ed;
            if (strow == UINT32_MAX)
            {
                st = row;
                ed = row;
            }
            else if (strow < row)
            {
                st = strow;
                ed = row;
            }
            else
            {
                st = row;
                ed = strow;
            }

            for (i = st; i <= ed; ++i)
            {
                uint32_t pos = 0;
                uint32_t *elem = arrst_bsearch(data->selected, i_uint32_cmp, &i, &pos, uint32_t, uint32_t);
                if (elem == NULL)
                {
                    arrst_insert(data->selected, pos, i, uint32_t);
                    change_sel = TRUE;
                }
            }
        }
    }

    if (change_sel == TRUE && data->multisel == FALSE && data->tree_col_id == UINT32_MAX)
    {
        uint32_t srow = UINT32_MAX;
        if (arrst_size(data->selected, uint32_t) == 1)
            srow = *arrst_first_const(data->selected, uint32_t);
        _cell_update_u32(_vctrl_cell(cast(view, View)), srow);
    }

    if (change_sel == TRUE && data->OnSelect != NULL)
    {
        EvTbSel p;
        p.sel = data->selected;
        listener_event(data->OnSelect, ekGUI_EVENT_TBL_SEL, view, &p, NULL, TableView, EvTbSel, void);
    }

    return change_sel;
}

/*---------------------------------------------------------------------------*/

static void i_build_subtree(TableView *view, TData *data, void *parent, const uint32_t child_index, const uint32_t depth)
{
    EvTbNode node;
    EvTbNodeInfo ninfo;
    TNode *tnode;

    node.parent = parent;
    node.ichild = child_index;
    ninfo.node = NULL;
    ninfo.expanded = FALSE;
    ninfo.children = FALSE;
    listener_event(data->OnData, ekGUI_EVENT_TBL_NODEINFO, view, &node, &ninfo, TableView, EvTbNode, EvTbNodeInfo);

    tnode = arrst_new(data->tree_nodes, TNode);
    tnode->node = ninfo.node;
    tnode->depth = depth;
    tnode->expanded = ninfo.expanded;
    tnode->children = ninfo.children;

    if (ninfo.expanded == TRUE && ninfo.children == TRUE)
    {
        uint32_t i, nchildren = 0;
        listener_event(data->OnData, ekGUI_EVENT_TBL_NCHILDREN, view, ninfo.node, &nchildren, TableView, void, uint32_t);
        for (i = 0; i < nchildren; ++i)
            i_build_subtree(view, data, ninfo.node, i, depth + 1);
    }
}

/*---------------------------------------------------------------------------*/

static void i_build_tree(TableView *view, TData *data)
{
    uint32_t nsel = arrst_size(data->selected, uint32_t);
    void **sel_nodes = NULL;
    void *focus_node = NULL;

    cassert_no_null(data);
    cassert(data->tree_col_id != UINT32_MAX);
    cassert_no_null(data->tree_nodes);

    if (nsel > 0)
    {
        sel_nodes = dcast(heap_malloc((uint32_t)(nsel * sizeof(void *)), "TNodeSel"), void);
        arrst_foreach_const(srow, data->selected, uint32_t)
            sel_nodes[srow_i] = arrst_get_const(data->tree_nodes, *srow, TNode)->node;
        arrst_end()
    }

    if (data->focus_row != UINT32_MAX)
        focus_node = arrst_get_const(data->tree_nodes, data->focus_row, TNode)->node;

    arrst_clear(data->tree_nodes, NULL, TNode);
    arrst_clear(data->selected, NULL, uint32_t);
    data->focus_row = UINT32_MAX;

    if (data->OnData != NULL)
    {
        uint32_t nroots = 0;
        uint32_t i;
        listener_event(data->OnData, ekGUI_EVENT_TBL_NCHILDREN, view, NULL, &nroots, TableView, void, uint32_t);
        for (i = 0; i < nroots; ++i)
            i_build_subtree(view, data, NULL, i, 0);
    }

    data->num_rows = arrst_size(data->tree_nodes, TNode);

    if (focus_node != NULL || sel_nodes != NULL)
    {
        arrst_foreach_const(tnode, data->tree_nodes, TNode)
            if (focus_node != NULL && tnode->node == focus_node)
            {
                data->focus_row = tnode_i;
                focus_node = NULL;
            }

            if (sel_nodes != NULL)
            {
                uint32_t i;
                for (i = 0; i < nsel; ++i)
                {
                    if (tnode->node == sel_nodes[i])
                    {
                        arrst_append(data->selected, tnode_i, uint32_t);
                        break;
                    }
                }
            }
        arrst_end()

        if (sel_nodes != NULL)
            heap_free(dcast(&sel_nodes, byte_t), (uint32_t)(nsel * sizeof(void *)), "TNodeSel");
    }
}

/*---------------------------------------------------------------------------*/

static uint32_t i_insert_subtree(TableView *view, TData *data, void *parent, const uint32_t child, const uint32_t depth, const uint32_t pos)
{
    EvTbNode node;
    EvTbNodeInfo ninfo;
    TNode *tnode = NULL;
    uint32_t next = pos + 1;

    node.parent = parent;
    node.ichild = child;
    ninfo.node = NULL;
    ninfo.children = FALSE;
    ninfo.expanded = FALSE;
    listener_event(data->OnData, ekGUI_EVENT_TBL_NODEINFO, view, &node, &ninfo, TableView, EvTbNode, EvTbNodeInfo);

    tnode = arrst_insert_n(data->tree_nodes, pos, 1, TNode);
    tnode->node = ninfo.node;
    tnode->depth = depth;
    tnode->children = ninfo.children;
    tnode->expanded = ninfo.expanded;

    if (ninfo.expanded == TRUE && ninfo.children == TRUE)
    {
        uint32_t i, nchildren = 0;
        listener_event(data->OnData, ekGUI_EVENT_TBL_NCHILDREN, view, ninfo.node, &nchildren, TableView, void, uint32_t);
        for (i = 0; i < nchildren; ++i)
            next = i_insert_subtree(view, data, ninfo.node, i, depth + 1, next);
    }

    return next;
}

/*---------------------------------------------------------------------------*/

static void i_expand_node(TableView *view, TData *data, const uint32_t row)
{
    void *ptr = NULL;
    uint32_t depth = 0;
    uint32_t i, nchildren = 0;
    uint32_t nc = 0;
    uint32_t next = 0;

    cassert_no_null(data);
    {
        const TNode *tnode = arrst_get_const(data->tree_nodes, row, TNode);
        cassert(tnode->expanded == FALSE);
        cassert(tnode->children == TRUE);
        ptr = tnode->node;
        depth = tnode->depth;
        listener_event(data->OnData, ekGUI_EVENT_TBL_NCHILDREN, view, ptr, &nchildren, TableView, void, uint32_t);
    }

    next = row + 1;
    for (i = 0; i < nchildren; ++i)
        next = i_insert_subtree(view, data, ptr, i, depth + 1, next);

    nc = next - (row + 1);

    if (nc > 0)
    {
        uint32_t n_sel = arrst_size(data->selected, uint32_t);
        for (i = 0; i < n_sel; ++i)
        {
            uint32_t *sel = arrst_get(data->selected, i, uint32_t);
            if (*sel > row)
                *sel += nc;
        }

        if (data->focus_row != UINT32_MAX && data->focus_row > row)
            data->focus_row += nc;
    }

    {
        TNode *mtnode = arrst_get(data->tree_nodes, row, TNode);
        mtnode->expanded = TRUE;
    }

    data->num_rows = arrst_size(data->tree_nodes, TNode);
}

/*---------------------------------------------------------------------------*/

static void i_collapse_node(TData *data, const uint32_t row)
{
    const TNode *tnode = NULL;
    uint32_t j = row + 1;
    uint32_t n = 0;
    uint32_t rc = 0;

    cassert_no_null(data);
    tnode = arrst_get_const(data->tree_nodes, row, TNode);
    n = arrst_size(data->tree_nodes, TNode);
    cassert(tnode->expanded == TRUE);

    while (j < n)
    {
        const TNode *child = arrst_get_const(data->tree_nodes, j, TNode);
        if (child->depth <= tnode->depth)
            break;
        rc += 1;
        j += 1;
    }

    if (rc > 0)
    {
        uint32_t re = row + rc;
        uint32_t i = 0;
        uint32_t n_sel = arrst_size(data->selected, uint32_t);

        while (i < n_sel)
        {
            uint32_t *sel = arrst_get(data->selected, i, uint32_t);
            if (*sel > row && *sel <= re)
            {
                arrst_delete(data->selected, i, NULL, uint32_t);
                n_sel -= 1;
            }
            else
            {
                if (*sel > re)
                    *sel -= rc;
                i += 1;
            }
        }

        if (data->focus_row > row && data->focus_row <= re)
            data->focus_row = row;
        else if (data->focus_row > re)
            data->focus_row -= rc;

        for (i = 0; i < rc; ++i)
            arrst_delete(data->tree_nodes, row + 1, NULL, TNode);
    }

    {
        TNode *mtnode = arrst_get(data->tree_nodes, row, TNode);
        mtnode->expanded = FALSE;
    }

    data->num_rows = arrst_size(data->tree_nodes, TNode);
}

/*---------------------------------------------------------------------------*/

static void i_toggle_expand(TableView *view, TData *data, const uint32_t row)
{
    TNode *tnode = arrst_get(data->tree_nodes, row, TNode);
    cassert_no_null(tnode);
    cassert(tnode->children == TRUE);

    if (data->OnData != NULL)
    {
        EvTbExpand expand;
        expand.node = tnode->node;
        expand.expanded = (bool_t)!tnode->expanded;
        listener_event(data->OnData, ekGUI_EVENT_TBL_EXPAND, view, &expand, NULL, TableView, EvTbExpand, void);
    }

    if (tnode->expanded == TRUE)
        i_collapse_node(data, row);
    else
        i_expand_node(view, data, row);

    data->recompute_height = TRUE;
    i_document_size(data);
}

/*---------------------------------------------------------------------------*/

static void i_OnDown(TData *data, Event *e)
{
    const EvMouse *p = event_params(e, EvMouse);
    uint32_t n;
    cassert_no_null(data);
    n = data->num_rows;
    if (p->button == ekGUI_MOUSE_LEFT)
    {
        View *view = event_sender(e, View);
        data->mouse_down = TRUE;

        if (data->mouse_sep != UINT32_MAX)
        {
            const Column *col = arrst_get_const(data->columns, data->mouse_sep, Column);
            data->resize_mouse_x = (uint32_t)p->x;
            data->resize_col_width = col->width;
        }
        else if (data->mouse_head != UINT32_MAX)
        {
            if (data->head_clickable == TRUE)
            {
                view_update(cast(view, View));

                if (data->OnHeaderClick != NULL)
                {
                    EvButton params;
                    params.index = data->mouse_head;
                    params.state = ekGUI_ON;
                    params.text = "";
                    listener_event(data->OnHeaderClick, ekGUI_EVENT_TBL_HEADCLICK, cast(view, TableView), &params, NULL, TableView, EvButton, void);
                }
            }
        }
        else if (data->mouse_row != UINT32_MAX)
        {
            bool_t changed = FALSE;
            bool_t previous_sel = FALSE;
            bool_t tree_click = FALSE;

            if (data->tree_col_id != UINT32_MAX && data->mouse_row < n)
            {
                const TNode *tnode = arrst_get_const(data->tree_nodes, data->mouse_row, TNode);
                if (tnode->children == TRUE)
                {
                    const Column *cols = arrst_all_const(data->columns, Column);
                    uint32_t tree_col_x = 0;
                    uint32_t j;

                    for (j = 0; j < data->tree_col_id; ++j)
                        tree_col_x += cols[j].width;

                    if (data->tree_col_id <= data->freeze_col_id)
                    {
                        V2Df vpos;
                        view_viewport(view, &vpos, NULL);
                        tree_col_x += (uint32_t)vpos.x;
                    }

                    if ((uint32_t)p->x >= tree_col_x)
                    {
                        uint32_t rel_x = (uint32_t)p->x - tree_col_x;
                        if (rel_x >= tnode->depth * i_TREE_INDENT && rel_x < (tnode->depth + 1) * i_TREE_INDENT)
                        {
                            i_toggle_expand(cast(view, TableView), data, data->mouse_row);
                            tree_click = TRUE;
                            changed = TRUE;
                        }
                    }
                }
            }

            if (tree_click == FALSE)
            {
                if (data->OnRowClick != NULL)
                    previous_sel = i_row_is_selected(data->selected, data->mouse_row);

                if (data->mouse_row < n)
                {
                    changed |= i_select(cast(view, TableView), data, data->mouse_row, UINT32_MAX, TRUE);
                    if (data->focus_row != data->mouse_row)
                    {
                        data->focus_row = data->mouse_row;
                        changed |= TRUE;
                    }
                }
                else
                {
                    if (arrst_size(data->selected, uint32_t) > 0)
                    {
                        arrst_clear(data->selected, NULL, uint32_t);
                        changed |= TRUE;
                    }
                }

                if (data->OnRowClick != NULL)
                {
                    EvTbRow row;
                    bool_t cur_sel = i_row_is_selected(data->selected, data->mouse_row);
                    row.sel = (bool_t) !(previous_sel == cur_sel);
                    row.row = data->mouse_row;
                    listener_event(data->OnRowClick, ekGUI_EVENT_TBL_ROWCLICK, cast(view, TableView), &row, NULL, TableView, EvTbRow, void);
                }
            }

            if (changed == TRUE)
                view_update(view);
        }
    }
}

/*---------------------------------------------------------------------------*/

static void i_OnUp(TData *data, Event *e)
{
    View *view = event_sender(e, View);
    cassert_no_null(data);
    data->mouse_down = FALSE;
    data->resize_mouse_x = UINT32_MAX;
    data->resize_col_width = UINT32_MAX;
    i_set_cursor(view, data, ekGUI_CURSOR_ARROW);
    view_update(view);
    unref(e);
}

/*---------------------------------------------------------------------------*/

static void i_update_sel_top(TData *data)
{
    uint32_t ypos = data->focus_row * data->row_height;
    scrollview_scroll_y_visible(data->sview, ypos, FALSE);
    scrollview_update(data->sview);
}

/*---------------------------------------------------------------------------*/

static void i_update_sel_bottom(TData *data)
{
    uint32_t ypos = (data->focus_row + 1) * data->row_height + i_BOTTOM_PADDING;

    if (data->head_visible == TRUE)
        ypos += data->head_height;

    scrollview_scroll_y_visible(data->sview, ypos, FALSE);
    scrollview_update(data->sview);
}

/*---------------------------------------------------------------------------*/

static void i_left_scroll(TData *data)
{
    cassert_no_null(data);

    /* Horizontal scroll fixed amount */
    if (data->hkey_scroll != UINT32_MAX)
    {
        scrollview_scroll_x_incr(data->sview, -(int32_t)data->hkey_scroll, TRUE);
    }
    /* Horizontal scroll forced to column */
    else
    {
        uint32_t cscroll = 0;
        uint32_t scroll_x = scrollview_xpos(data->sview);

        arrst_foreach(col, data->columns, Column)
            uint32_t ncscroll = cscroll + col->width;

            /* This is the left-most visible column --> Jump to column begin */
            if (scroll_x <= ncscroll)
                break;

            cscroll = ncscroll;
        arrst_end()

        scrollview_scroll_x(data->sview, cscroll, TRUE);
    }
}

/*---------------------------------------------------------------------------*/

static void i_right_scroll(TData *data)
{
    cassert_no_null(data);

    /* Horizontal scroll fixed amount */
    if (data->hkey_scroll != UINT32_MAX)
    {
        scrollview_scroll_x_incr(data->sview, (int32_t)data->hkey_scroll, TRUE);
    }
    /* Horizontal scroll forced to column */
    else
    {
        uint32_t cscroll = 0;
        uint32_t scroll_x = scrollview_xpos(data->sview);

        arrst_foreach(col, data->columns, Column)
            uint32_t ncscroll = cscroll + col->width;
            cscroll = ncscroll;

            /* This is the right-most visible column --> Jump to column end */
            if (scroll_x < ncscroll)
                break;

        arrst_end()

        scrollview_scroll_x(data->sview, cscroll, TRUE);
    }
}

/*---------------------------------------------------------------------------*/

static void i_OnKeyDown(TData *data, Event *e)
{
    const EvKey *p = event_params(e, EvKey);
    uint32_t n;
    cassert_no_null(data);
    n = data->num_rows;
    if (n > 0)
    {
        TableView *view = cast(event_sender(e, View), TableView);
        if (p->key == ekKEY_UP)
        {
            bool_t update = FALSE;
            uint32_t strow = UINT32_MAX;
            uint32_t edrow = UINT32_MAX;
            if (data->focus_row == UINT32_MAX)
            {
                data->focus_row = 0;
                strow = 0;
                update = TRUE;
            }
            else if (data->focus_row > 0)
            {
                if (data->multisel == TRUE)
                {
                    edrow = data->focus_row;
                    strow = data->focus_row - 1;
                }
                else
                {
                    strow = data->focus_row - 1;
                }

                data->focus_row -= 1;
                update = TRUE;
            }

            if (update == TRUE)
            {
                i_select(view, data, strow, edrow, FALSE);
                i_update_sel_top(data);
            }
        }
        else if (p->key == ekKEY_DOWN)
        {
            bool_t update = FALSE;
            uint32_t strow = UINT32_MAX;
            uint32_t edrow = UINT32_MAX;
            if (data->focus_row == UINT32_MAX)
            {
                data->focus_row = 0;
                strow = 0;
                update = TRUE;
            }
            else if (data->focus_row < n - 1)
            {
                if (data->multisel == TRUE)
                {
                    edrow = data->focus_row;
                    strow = data->focus_row + 1;
                }
                else
                {
                    strow = data->focus_row + 1;
                }

                data->focus_row += 1;
                update = TRUE;
            }

            if (update == TRUE)
            {
                i_select(view, data, strow, edrow, FALSE);
                i_update_sel_bottom(data);
            }
        }
        else if (p->key == ekKEY_HOME)
        {
            bool_t update = FALSE;
            uint32_t focus_row = data->focus_row;

            if (data->focus_row == UINT32_MAX)
            {
                data->focus_row = 0;
                focus_row = 0;
                update = TRUE;
            }
            else if (data->focus_row > 0)
            {
                data->focus_row = 0;
                update = TRUE;
            }

            if (update == TRUE)
            {
                i_select(view, data, data->focus_row, focus_row, FALSE);
                i_update_sel_top(data);
            }
        }
        else if (p->key == ekKEY_END)
        {
            bool_t update = FALSE;
            uint32_t focus_row = data->focus_row;

            if (data->focus_row == UINT32_MAX)
            {
                data->focus_row = n - 1;
                focus_row = 0;
                update = TRUE;
            }
            else if (data->focus_row < n - 1)
            {
                data->focus_row = n - 1;
                update = TRUE;
            }

            if (update == TRUE)
            {
                i_select(view, data, data->focus_row, focus_row, FALSE);
                i_update_sel_bottom(data);
            }
        }
        else if (p->key == ekKEY_PAGEUP)
        {
            bool_t update = FALSE;
            uint32_t head_height = data->head_visible ? data->head_height : 0;
            uint32_t control_height = scrollview_control_height(data->sview);
            uint32_t psize = i_num_visible_rows(control_height, head_height, data->row_height, head_height);
            uint32_t focus_row = data->focus_row;

            if (data->focus_row == UINT32_MAX)
            {
                data->focus_row = 0;
                focus_row = 0;
                update = TRUE;
            }
            else if (data->focus_row > 0)
            {
                if (data->focus_row > (psize - 1))
                    data->focus_row -= (psize - 1);
                else
                    data->focus_row = 0;
                update = TRUE;
            }

            if (update == TRUE)
            {
                i_select(view, data, data->focus_row, focus_row, FALSE);
                i_update_sel_top(data);
            }
        }
        else if (p->key == ekKEY_PAGEDOWN)
        {
            bool_t update = FALSE;
            uint32_t head_height = data->head_visible ? data->head_height : 0;
            uint32_t control_height = scrollview_control_height(data->sview);
            uint32_t psize = i_num_visible_rows(control_height, head_height, data->row_height, head_height);
            uint32_t focus_row = data->focus_row;

            if (data->focus_row == UINT32_MAX)
            {
                data->focus_row = 0;
                focus_row = 0;
                update = TRUE;
            }
            else if (data->focus_row < n - 1)
            {
                data->focus_row += (psize - 1);
                if (data->focus_row >= n)
                    data->focus_row = n - 1;
                update = TRUE;
            }

            if (update == TRUE)
            {
                i_select(view, data, data->focus_row, focus_row, FALSE);
                i_update_sel_bottom(data);
            }
        }
        else if (p->key == ekKEY_LEFT)
        {
            i_left_scroll(data);
        }
        else if (p->key == ekKEY_RIGHT)
        {
            i_right_scroll(data);
        }
        else if (p->key == ekKEY_PLUS || p->key == ekKEY_NUMADD)
        {
            if (data->tree_col_id != UINT32_MAX && data->focus_row != UINT32_MAX)
            {
                const TNode *tnode = arrst_get_const(data->tree_nodes, data->focus_row, TNode);
                if (tnode->children == TRUE && tnode->expanded == FALSE)
                {
                    i_toggle_expand(view, data, data->focus_row);
                    view_update(cast(view, View));
                }
            }
        }
        else if (p->key == ekKEY_MINUS || p->key == ekKEY_NUMMINUS)
        {
            if (data->tree_col_id != UINT32_MAX && data->focus_row != UINT32_MAX)
            {
                const TNode *tnode = arrst_get_const(data->tree_nodes, data->focus_row, TNode);
                if (tnode->expanded == TRUE)
                {
                    i_toggle_expand(view, data, data->focus_row);
                    view_update(cast(view, View));
                }
            }
        }
        else if (data->multisel == TRUE)
        {
            ctrl_msel_t msel = drawctrl_multisel(NULL, p->key);
            /* Pressed a key that activate multiselect (p.e. Ctrl) */
            if (msel != ekCTRL_MSEL_NO)
                data->multisel_mode = msel;
        }
    }
}

/*---------------------------------------------------------------------------*/

static void i_OnKeyUp(TData *data, Event *e)
{
    const EvKey *p = event_params(e, EvKey);
    ctrl_msel_t msel = drawctrl_multisel(NULL, p->key);
    cassert_no_null(data);
    /* Released a key that activate multiselect (p.e. Ctrl) */
    if (msel != ekCTRL_MSEL_NO)
        data->multisel_mode = ekCTRL_MSEL_NO;
}

/*---------------------------------------------------------------------------*/

static void i_OnScroll(TData *data, Event *e)
{
    const EvScroll *p = event_params(e, EvScroll);
    cassert_no_null(data);
    if (p->orient == ekGUI_HORIZONTAL)
    {
        if (p->scroll == ekGUI_SCROLL_STEP_LEFT)
            i_left_scroll(data);
        else if (p->scroll == ekGUI_SCROLL_STEP_RIGHT)
            i_right_scroll(data);
    }
}

/*---------------------------------------------------------------------------*/

TableView *tableview_create(void)
{
    TData *data = i_create_data();
    View *view = _vctrl_create(ekVIEW_HSCROLL | ekVIEW_VSCROLL | ekVIEW_BORDER | ekVIEW_CONTROL | ekVIEW_NOERASE, &i_TABLEVIEW_TLB, data, TData);
    data->sview = scrollview_create(view);
    view_size(view, s2df(256, 128));
    i_head_height(data);
    i_row_height(data);
    i_document_size(data);
    return cast(view, TableView);
}

/*---------------------------------------------------------------------------*/

static void i_set_empty(TableView *view)
{
    TData *data = view_get_data(cast(view, View), TData);
    cassert_no_null(data);
    if (data->multisel == FALSE && data->tree_col_id == UINT32_MAX)
        tableview_deselect_all(view);
}

/*---------------------------------------------------------------------------*/

static void i_set_uint32(TableView *view, const uint32_t value)
{
    TData *data = view_get_data(cast(view, View), TData);
    cassert_no_null(data);
    if (data->multisel == FALSE && data->tree_col_id == UINT32_MAX)
    {
        if (value < data->num_rows)
        {
            tableview_select(view, &value, 1);
            tableview_focus_row(view, value, ekCENTER);
        }
        else
        {
            tableview_deselect_all(view);
        }
    }
}

/*---------------------------------------------------------------------------*/

void tableview_OnData(TableView *view, Listener *listener)
{
    TData *data = view_get_data(cast(view, View), TData);
    cassert_no_null(data);
    listener_update(&data->OnData, listener);
}

/*---------------------------------------------------------------------------*/

void tableview_OnSelect(TableView *view, Listener *listener)
{
    TData *data = view_get_data(cast(view, View), TData);
    cassert_no_null(data);
    listener_update(&data->OnSelect, listener);
}

/*---------------------------------------------------------------------------*/

void tableview_OnRowClick(TableView *view, Listener *listener)
{
    TData *data = view_get_data(cast(view, View), TData);
    cassert_no_null(data);
    listener_update(&data->OnRowClick, listener);
}

/*---------------------------------------------------------------------------*/

void tableview_OnHeaderClick(TableView *view, Listener *listener)
{
    TData *data = view_get_data(cast(view, View), TData);
    cassert_no_null(data);
    listener_update(&data->OnHeaderClick, listener);
}

/*---------------------------------------------------------------------------*/

void tableview_font(TableView *view, const Font *font)
{
    TData *data = view_get_data(cast(view, View), TData);
    bool_t updated = FALSE;
    cassert_no_null(data);

    if (_gui_update_font(&data->head_font, NULL, font) == TRUE)
    {
        i_head_height(data);
        updated = TRUE;
    }

    updated |= _gui_update_font(&data->font, NULL, font);
    arrst_foreach(col, data->columns, Column)
        updated |= _gui_update_font(&col->font, NULL, font);
    arrst_end()

    if (updated == TRUE)
    {
        data->recompute_width = TRUE;
        data->recompute_height = TRUE;
        i_row_height(data);
        i_document_size(data);
        view_update(cast(view, View));
    }
}

/*---------------------------------------------------------------------------*/

void tableview_size(TableView *view, S2Df size)
{
    view_size(cast(view, View), size);
}

/*---------------------------------------------------------------------------*/

static ArrPt(String) *i_default_col_text(const uint32_t col_i)
{
    ArrPt(String) *texts = arrpt_create(String);
    String *text = str_printf("Column %d", col_i);
    arrpt_append(texts, text, String);
    return texts;
}

/*---------------------------------------------------------------------------*/

static Column *i_add_column(TableView *view, uint32_t *col_i)
{
    TData *data = view_get_data(cast(view, View), TData);
    Column *column = NULL;
    cassert_no_null(data);
    cassert_no_null(col_i);
    *col_i = arrst_size(data->columns, Column);
    column = arrst_new0(data->columns, Column);
    column->head_text = i_default_col_text(*col_i);
    column->font = font_copy(data->font);
    column->width = 150;
    column->min_width = 0;
    column->max_width = UINT32_MAX;
    column->align = ekLEFT;
    column->dalign = ekLEFT;
    column->editable = FALSE;
    column->resizable = TRUE;
    return column;
}

/*---------------------------------------------------------------------------*/

static void i_update_after_column(TableView *view)
{
    TData *data = view_get_data(cast(view, View), TData);
    cassert_no_null(data);
    i_row_height(data);
    data->recompute_width = TRUE;
    i_document_size(data);
    view_update(cast(view, View));
}

/*---------------------------------------------------------------------------*/

uint32_t tableview_add_column_text(TableView *view)
{
    uint32_t col_i = 0;
    Column *column = i_add_column(view, &col_i);
    cassert_no_null(column);
    column->type = ekCTYPE_TEXT;
    i_update_after_column(view);
    return col_i;
}

/*---------------------------------------------------------------------------*/

void tableview_tree(TableView *view, const uint32_t column_id)
{
    TData *data = view_get_data(cast(view, View), TData);
    cassert_no_null(data);
    if (data->tree_col_id != column_id)
    {
        cassert(column_id == UINT32_MAX || column_id < arrst_size(data->columns, Column));
        data->tree_col_id = column_id;
        arrst_clear(data->selected, NULL, uint32_t);
        data->focus_row = UINT32_MAX;
        if (column_id != UINT32_MAX)
        {
            if (data->tree_nodes == NULL)
                data->tree_nodes = arrst_create(TNode);
        }
        else
        {
            arrst_destopt(&data->tree_nodes, NULL, TNode);
        }
        view_update(cast(view, View));
    }
}

/*---------------------------------------------------------------------------*/

void tableview_del_column(TableView *view, const uint32_t column_id)
{
    TData *data = view_get_data(cast(view, View), TData);
    cassert_no_null(data);
    arrst_delete(data->columns, column_id, i_remove_column, Column);

    if (data->freeze_col_id != UINT32_MAX && column_id <= data->freeze_col_id)
    {
        if (data->freeze_col_id == 0)
            data->freeze_col_id = UINT32_MAX;
        else
            data->freeze_col_id -= 1;
    }

    i_update_after_column(view);
}

/*---------------------------------------------------------------------------*/

uint32_t tableview_column_count(const TableView *view)
{
    TData *data = view_get_data(cast(view, View), TData);
    cassert_no_null(data);
    return arrst_size(data->columns, Column);
}

/*---------------------------------------------------------------------------*/

void tableview_column_icon(TableView *view, const uint32_t column_id, const real32_t icon_height, const real32_t hmargin)
{
    TData *data = view_get_data(cast(view, View), TData);
    Column *column = NULL;
    cassert_no_null(data);
    column = arrst_get(data->columns, column_id, Column);
    column->icon_height = (uint32_t)icon_height;
    column->hmargin = (uint32_t)hmargin;
    i_update_after_column(view);
}

/*---------------------------------------------------------------------------*/

void tableview_column_width(TableView *view, const uint32_t column_id, const real32_t width)
{
    TData *data = view_get_data(cast(view, View), TData);
    Column *column = NULL;
    cassert_no_null(data);
    column = arrst_get(data->columns, column_id, Column);
    if (column->width != (uint32_t)width)
    {
        column->width = (uint32_t)width;

        if (column->width < column->min_width)
            column->width = column->min_width;
        else if (column->width > column->max_width)
            column->width = column->max_width;

        data->recompute_width = TRUE;
        i_document_size(data);
        view_update(cast(view, View));
    }
}

/*---------------------------------------------------------------------------*/

void tableview_column_limits(TableView *view, const uint32_t column_id, const real32_t min, const real32_t max)
{
    TData *data = view_get_data(cast(view, View), TData);
    Column *column = NULL;
    cassert_no_null(data);
    column = arrst_get(data->columns, column_id, Column);
    cassert(min >= 0);
    cassert(max >= min);
    if (column->min_width != (uint32_t)min || column->max_width != (uint32_t)max)
    {
        column->min_width = (uint32_t)min;
        column->max_width = (uint32_t)max;
        if (column->width < column->min_width)
        {
            column->width = column->min_width;
            data->recompute_width = TRUE;
            i_document_size(data);
            view_update(cast(view, View));
        }
        else if (column->width > column->max_width)
        {
            column->width = column->max_width;
            data->recompute_width = TRUE;
            i_document_size(data);
            view_update(cast(view, View));
        }
    }
}

/*---------------------------------------------------------------------------*/

real32_t tableview_column_extents(const TableView *view, const uint32_t column_id, const char_t *reftext, const Image *reficon)
{
    TData *data = view_get_data(cast(view, View), TData);
    const Column *column = NULL;
    real32_t width = (real32_t)i_COLUMN_PADDING;
    cassert_no_null(data);
    column = arrst_get_const(data->columns, column_id, Column);
    cassert_no_null(column);

    if (reficon != NULL)
    {
        cassert(column->icon_height > 0);
        cassert(image_height(reficon) == column->icon_height);
        width += (real32_t)image_width(reficon);
        width += (real32_t)column->hmargin;
    }

    if (reftext != NULL)
    {
        real32_t twidth = 0;
        real32_t theight = 0;
        font_extents(column->font, reftext, -1, &twidth, &theight);
        width += twidth;
    }

    return width;
}

/*---------------------------------------------------------------------------*/

void tableview_column_align(TableView *view, const uint32_t column_id, const align_t align)
{
    TData *data = view_get_data(cast(view, View), TData);
    Column *column = NULL;
    cassert_no_null(data);
    column = arrst_get(data->columns, column_id, Column);
    cassert_no_null(column);
    column->dalign = align;
}

/*---------------------------------------------------------------------------*/

void tableview_column_resizable(TableView *view, const uint32_t column_id, const bool_t resizable)
{
    TData *data = view_get_data(cast(view, View), TData);
    Column *column = NULL;
    cassert_no_null(data);
    column = arrst_get(data->columns, column_id, Column);
    if (column->resizable != resizable)
    {
        column->resizable = resizable;
    }
}

/*---------------------------------------------------------------------------*/

void tableview_column_freeze(TableView *view, const uint32_t last_column_id)
{
    TData *data = view_get_data(cast(view, View), TData);
    cassert_no_null(data);
    if (data->freeze_col_id != last_column_id)
    {
        cassert(last_column_id == UINT32_MAX || last_column_id < arrst_size(data->columns, Column));
        data->freeze_col_id = last_column_id;
        view_update(cast(view, View));
    }
}

/*---------------------------------------------------------------------------*/

void tableview_header_title(TableView *view, const uint32_t column_id, const char_t *text)
{
    TData *data = view_get_data(cast(view, View), TData);
    Column *column = NULL;
    const char_t *ltext = NULL;
    cassert_no_null(data);
    column = arrst_get(data->columns, column_id, Column);
    ltext = _gui_respack_text(text, &column->head_textid);
    arrpt_destroy(&column->head_text, str_destroy, String);
    column->head_text = str_splits(ltext, "\n", TRUE, FALSE);
    i_head_height(data);
    view_update(cast(view, View));
}

/*---------------------------------------------------------------------------*/

void tableview_header_align(TableView *view, const uint32_t column_id, const align_t align)
{
    TData *data = view_get_data(cast(view, View), TData);
    Column *column = NULL;
    cassert_no_null(data);
    column = arrst_get(data->columns, column_id, Column);
    if (column->align != align)
    {
        column->align = align;
        view_update(cast(view, View));
    }
}

/*---------------------------------------------------------------------------*/

void tableview_header_indicator(TableView *view, const uint32_t column_id, const uint32_t indicator)
{
    TData *data = view_get_data(cast(view, View), TData);
    Column *column = NULL;
    cassert_no_null(data);
    column = arrst_get(data->columns, column_id, Column);
    if (column->indicator != indicator)
    {
        column->indicator = indicator;
        view_update(cast(view, View));
    }
}

/*---------------------------------------------------------------------------*/

void tableview_header_visible(TableView *view, const bool_t visible)
{
    TData *data = view_get_data(cast(view, View), TData);
    if (data->head_visible != visible)
    {
        data->head_visible = visible;
        view_update(cast(view, View));
    }
}

/*---------------------------------------------------------------------------*/

void tableview_header_clickable(TableView *view, const bool_t clickable)
{
    TData *data = view_get_data(cast(view, View), TData);
    if (data->head_clickable != clickable)
    {
        data->head_clickable = clickable;
    }
}

/*---------------------------------------------------------------------------*/

void tableview_header_resizable(TableView *view, const bool_t resizable)
{
    TData *data = view_get_data(cast(view, View), TData);
    if (data->head_resizable != resizable)
    {
        data->head_resizable = resizable;
    }
}

/*---------------------------------------------------------------------------*/

void tableview_header_height(TableView *view, const real32_t height)
{
    TData *data = view_get_data(cast(view, View), TData);
    data->head_height_forced = (uint32_t)height;
    i_head_height(data);
}

/*---------------------------------------------------------------------------*/

void tableview_row_height(TableView *view, const real32_t height)
{
    TData *data = view_get_data(cast(view, View), TData);
    data->row_height_forced = (uint32_t)height;
    i_row_height(data);
}

/*---------------------------------------------------------------------------*/

void tableview_hkey_scroll(TableView *view, const bool_t force_column, const real32_t scroll)
{
    TData *data = view_get_data(cast(view, View), TData);
    if (force_column == TRUE)
        data->hkey_scroll = UINT32_MAX;
    else
        data->hkey_scroll = (uint32_t)scroll;
}

/*---------------------------------------------------------------------------*/

void tableview_multisel(TableView *view, const bool_t multisel, const bool_t preserve)
{
    TData *data = view_get_data(cast(view, View), TData);
    data->multisel = multisel;
    data->preserve = preserve;
    if (multisel == FALSE)
    {
        uint32_t sel = UINT32_MAX;
        if (arrst_size(data->selected, uint32_t) > 0)
            sel = *arrst_first_const(data->selected, uint32_t);
        arrst_clear(data->selected, NULL, uint32_t);
        if (sel != UINT32_MAX)
            arrst_append(data->selected, sel, uint32_t);
        view_update(cast(view, View));
    }
}

/*---------------------------------------------------------------------------*/

void tableview_grid(TableView *view, const bool_t hlines, const bool_t vlines)
{
    TData *data = view_get_data(cast(view, View), TData);
    bool_t update = FALSE;

    if (data->hlines != hlines)
    {
        data->hlines = hlines;
        data->recompute_height = TRUE;
        i_row_height(data);
        i_document_size(data);
        update = TRUE;
    }

    if (data->vlines != vlines)
    {
        data->vlines = vlines;
        update = TRUE;
    }

    if (update == TRUE)
        view_update(cast(view, View));
}

/*---------------------------------------------------------------------------*/

static void i_delete_out_bounds(ArrSt(uint32_t) *selected, const uint32_t bound)
{
    uint32_t i, n = arrst_size(selected, uint32_t);
    for (i = 0; i < n;)
    {
        uint32_t *v = arrst_get(selected, i, uint32_t);
        if (*v < bound)
        {
            i += 1;
        }
        else
        {
            arrst_delete(selected, i, NULL, uint32_t);
            n -= 1;
        }
    }
}

/*---------------------------------------------------------------------------*/

static void i_num_rows(TableView *view, TData *data)
{
    cassert_no_null(data);
    data->num_rows = 0;
    if (data->OnData != NULL)
    {
        listener_event(data->OnData, ekGUI_EVENT_TBL_NROWS, view, NULL, &data->num_rows, TableView, void, uint32_t);
    }

    i_delete_out_bounds(data->selected, data->num_rows);

    if (data->focus_row != UINT32_MAX)
    {
        if (data->num_rows == 0)
            data->focus_row = UINT32_MAX;
        else if (data->focus_row >= data->num_rows)
            data->focus_row = data->num_rows - 1;
    }
}

/*---------------------------------------------------------------------------*/

void tableview_update(TableView *view)
{
    TData *data = view_get_data(cast(view, View), TData);
    cassert_no_null(data);
    if (data->tree_col_id != UINT32_MAX)
        i_build_tree(view, data);
    else
        i_num_rows(view, data);
    data->recompute_height = TRUE;
    i_document_size(data);
    view_update(cast(view, View));
}

/*---------------------------------------------------------------------------*/

uint32_t tableview_node_row(const TableView *view, void *node)
{
    const TData *data = view_get_data(cast(view, View), TData);
    cassert_no_null(data);
    if (data->tree_col_id != UINT32_MAX)
    {
        arrst_foreach_const(tnode, data->tree_nodes, TNode)
            if (tnode->node == node)
                return tnode_i;
        arrst_end()
    }
    return UINT32_MAX;
}

/*---------------------------------------------------------------------------*/

void *tableview_row_node(const TableView *view, const uint32_t row)
{
    const TData *data = view_get_data(cast(view, View), TData);
    cassert_no_null(data);
    if (data->tree_col_id != UINT32_MAX)
    {
        const TNode *tnode = arrst_get_const(data->tree_nodes, row, TNode);
        return tnode->node;
    }
    return NULL;
}

/*---------------------------------------------------------------------------*/

void tableview_select(TableView *view, const uint32_t *rows, const uint32_t n)
{
    TData *data = view_get_data(cast(view, View), TData);
    bool_t updated = FALSE;

    cassert_no_null(data);
    if (data->multisel == TRUE)
    {
        uint32_t i;
        for (i = 0; i < n; ++i)
        {
            uint32_t row = rows[i];
            if (row < data->num_rows)
            {
                uint32_t pos = 0;
                uint32_t *elem = arrst_bsearch(data->selected, i_uint32_cmp, &row, &pos, uint32_t, uint32_t);
                if (elem == NULL)
                {
                    arrst_insert(data->selected, pos, row, uint32_t);
                    updated = TRUE;
                }
            }
        }
    }
    else
    {
        if (n > 0 && rows[0] < data->num_rows)
        {
            if (i_is_only_selected(data->selected, rows[0]) == FALSE)
            {
                arrst_clear(data->selected, NULL, uint32_t);
                arrst_append(data->selected, rows[0], uint32_t);
                updated = TRUE;
            }
        }
    }

    if (updated == TRUE)
        view_update(cast(view, View));
}

/*---------------------------------------------------------------------------*/

void tableview_deselect(TableView *view, const uint32_t *rows, const uint32_t n)
{
    TData *data = view_get_data(cast(view, View), TData);
    bool_t updated = FALSE;

    cassert_no_null(data);
    if (data->multisel == TRUE)
    {
        uint32_t i;
        for (i = 0; i < n; ++i)
        {
            uint32_t row = rows[i];
            uint32_t pos = 0;
            uint32_t *elem = arrst_bsearch(data->selected, i_uint32_cmp, &row, &pos, uint32_t, uint32_t);
            if (elem != NULL)
            {
                arrst_delete(data->selected, pos, NULL, uint32_t);
                updated = TRUE;
            }
        }
    }
    else
    {
        if (n > 0)
        {
            if (i_is_only_selected(data->selected, rows[0]) == TRUE)
            {
                arrst_clear(data->selected, NULL, uint32_t);
                updated = TRUE;
            }
        }
    }

    if (updated == TRUE)
        view_update(cast(view, View));
}

/*---------------------------------------------------------------------------*/

void tableview_deselect_all(TableView *view)
{
    TData *data = view_get_data(cast(view, View), TData);
    bool_t updated = FALSE;
    cassert_no_null(data);

    if (arrst_size(data->selected, uint32_t) > 0)
    {
        arrst_clear(data->selected, NULL, uint32_t);
        updated = TRUE;
    }

    if (updated == TRUE)
        view_update(cast(view, View));
}

/*---------------------------------------------------------------------------*/

const ArrSt(uint32_t) *tableview_selected(const TableView *view)
{
    TData *data = view_get_data(cast(view, View), TData);
    return data->selected;
}

/*---------------------------------------------------------------------------*/

void tableview_focus_row(TableView *view, const uint32_t row, const align_t align)
{
    TData *data = view_get_data(cast(view, View), TData);
    cassert_no_null(data);

    if (row < data->num_rows && row != data->focus_row)
    {
        data->focus_row = row;
        if (scrollview_control_height(data->sview) > 0)
        {
            i_scroll_to_row(data, row, align);
            data->focus_align = ENUM_MAX(align_t);
        }
        else
        {
            /* The view is not realized (dimensioned) */
            data->focus_align = align;
        }
    }
}

/*---------------------------------------------------------------------------*/

uint32_t tableview_get_focus_row(const TableView *view)
{
    TData *data = view_get_data(cast(view, View), TData);
    return data->focus_row;
}

/*---------------------------------------------------------------------------*/

void tableview_scroll_visible(TableView *view, const bool_t horizontal, const bool_t vertical)
{
    view_scroll_visible(cast(view, View), horizontal, vertical);
}

/*---------------------------------------------------------------------------*/

const Font *tableview_get_font(const TableView *view)
{
    TData *data = view_get_data(cast(view, View), TData);
    cassert_no_null(data);
    return data->font;
}

/*---------------------------------------------------------------------------*/

real32_t tableview_get_header_height(const TableView *view)
{
    TData *data = view_get_data(cast(view, View), TData);
    cassert_no_null(data);
    return (real32_t)data->head_height;
}

/*---------------------------------------------------------------------------*/

uint32_t tableview_get_num_columns(const TableView *view)
{
    TData *data = view_get_data(cast(view, View), TData);
    cassert_no_null(data);
    return arrst_size(data->columns, Column);
}

/*---------------------------------------------------------------------------*/

real32_t tableview_get_column_width(const TableView *view, const uint32_t column_id)
{
    TData *data = view_get_data(cast(view, View), TData);
    const Column *column = NULL;
    cassert_no_null(data);
    column = arrst_get_const(data->columns, column_id, Column);
    cassert_no_null(column);
    return (real32_t)column->width;
}

/*---------------------------------------------------------------------------*/

const char_t *tableview_get_header_title(const TableView *view, const uint32_t column_id)
{
    TData *data = view_get_data(cast(view, View), TData);
    const Column *column = NULL;
    cassert_no_null(data);
    column = arrst_get_const(data->columns, column_id, Column);
    cassert_no_null(column);
    if (arrpt_size(column->head_text, String) > 0)
    {
        const String *text = arrpt_get_const(column->head_text, 0, String);
        return tc(text);
    }
    else
    {
        return "";
    }
}

/*---------------------------------------------------------------------------*/

align_t tableview_get_header_align(const TableView *view, const uint32_t column_id)
{
    TData *data = view_get_data(cast(view, View), TData);
    const Column *column = NULL;
    cassert_no_null(data);
    column = arrst_get_const(data->columns, column_id, Column);
    cassert_no_null(column);
    return column->align;
}
