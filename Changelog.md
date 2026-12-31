# NAppGUI Changelog

## v1.7.0 - WIP

### Added

- Panel scrollbar gutter handling. [Issue](https://github.com/frang75/nappgui_src/issues/275). [Commit](https://github.com/frang75/nappgui_src/commit/8364d4a069ac5137607eebb926d2512d69b2a748). [Doc](https://www.nappgui.com/en/gui/panel.html#h3).
    - `panel_scroll_mode()`.
- Support for **Shift + Wheel** for horizontal scrolling in Panel and View. [Commit](https://github.com/frang75/nappgui_src/commit/8364d4a069ac5137607eebb926d2512d69b2a748).
- Pointer coordinates on the control in `EvWheel`. [Commit](https://github.com/frang75/nappgui_src/commit/e11521d6dc7ff44bf6a2c7760b976f76fa8b69fe).
    - `EvWheel::lx`.
    - `EvWheel::ly`.
- `tableview_column_extents()`. [Issue](https://github.com/frang75/nappgui_src/issues/287). [Commit](https://github.com/frang75/nappgui_src/commit/780981a789473596ae38fd537da9edae5c094aed).
- `stm_token_octal()`. [Commit](https://github.com/frang75/nappgui_src/commit/4a23a88c3c65f451cc11a1efaf324b1cae07ccb1).
- `regex_search()`. [Doc](https://www.nappgui.com/en/core/regex.html#h2). [Commit](https://github.com/frang75/nappgui_src/commit/4a23a88c3c65f451cc11a1efaf324b1cae07ccb1).
- `gui_accent_color()`. [Commit](https://github.com/frang75/nappgui_src/commit/7865f5347dab73d1d3bf0faa301697657fd9ab21).
- DateView control. [Doc](https://www.nappgui.com/en/gui/dateview.html). [Commit](https://github.com/frang75/nappgui_src/commit/8b5a915826474575dfec22675dcbc240d7fe0fa3).
    - `layout_dateview()`.
    - `layout_get_dateview()`.
    - `cell_dateview()`.
    - `guicontrol_dateview()`.
    - New type: `DateView`.
    - New event: `EvDate`.
- Locale calendar settings. [Doc](https://www.nappgui.com/en/osbs/btime.html). [Commit](https://github.com/frang75/nappgui_src/commit/8b5a915826474575dfec22675dcbc240d7fe0fa3).
    - `btime_first_wday()`.
    - `btime_month_name()`.
    - `btime_wday_name()`.
- Date functions. [Doc](https://www.nappgui.com/en/core/date.html). [Commit](https://github.com/frang75/nappgui_src/commit/8b5a915826474575dfec22675dcbc240d7fe0fa3).
    - `date_is_leap()`
    - `date_month_days()`
    - `date_to_days()`
    - `date_from_days()`
- Text masks. [Doc](https://www.nappgui.com/en/core/mask.html). [Commit](https://github.com/frang75/nappgui_src/commit/b5b5082a9f21dfe68f3ee7ccfe09a1887cb133bb).
    - `edit_mask()`.
    - `edit_get_mask()`.
    - `combo_mask()`.
    - `combo_get_mask()`.
    - New type: `Mask`.
- `date_from_format()`. [Doc](https://www.nappgui.com/en/core/date.html). [Commit](https://github.com/frang75/nappgui_src/commit/b5b5082a9f21dfe68f3ee7ccfe09a1887cb133bb).
- Edit details in `EvText`. [Doc](https://www.nappgui.com/en/gui/edit.html). [Commit](https://github.com/frang75/nappgui_src/commit/b5b5082a9f21dfe68f3ee7ccfe09a1887cb133bb).
    - `EvText::ndel`.
    - `EvText::nins`.
    - `EvText::back`.
- `imageview_tooltip()`. [Commit](https://github.com/frang75/nappgui_src/commit/b5b5082a9f21dfe68f3ee7ccfe09a1887cb133bb).
- `dateview_get_font()`. [Commit](https://github.com/frang75/nappgui_src/commit/1474332609f3bf49ee7f6769ca2a6997d82c40f0).
- `listbox_ins_elem()`. [Commit](https://github.com/frang75/nappgui_src/commit/1474332609f3bf49ee7f6769ca2a6997d82c40f0).
- Support for trackpads. [Doc](https://www.nappgui.com/en/gui/view.html#h5). [Commit](https://github.com/frang75/nappgui_src/commit/e6e7df24d7fb37125eadffda6d6cdf8df4aa37b9).
- Text color per cell in TableView `EvTbCell::color`. [Commit]().

### Fixed

- GTK3 backend support narrowing widgets to 5px. [Commit](https://github.com/frang75/nappgui_src/commit/3c28e80f479a1145e53835c34979d87da91f15a2).
- TableView draws vertical scrollbar when column resize. [Issue](https://github.com/frang75/nappgui_src/issues/277). [Commit](https://github.com/frang75/nappgui_src/commit/780981a789473596ae38fd537da9edae5c094aed).
- Scrollbar Panel management (overlay/solid). [Commit](https://github.com/frang75/nappgui_src/commit/8364d4a069ac5137607eebb926d2512d69b2a748).
- Scrollbar View management (overlay/solid). [Commit](https://github.com/frang75/nappgui_src/commit/8364d4a069ac5137607eebb926d2512d69b2a748).
- ListBox and TableView hover row not updated on mouse wheel scroll. [Commit](https://github.com/frang75/nappgui_src/commit/e11521d6dc7ff44bf6a2c7760b976f76fa8b69fe).
- Issues when processing tokens in `stm_read_token()` (escape sequences, numbers, eof, `unicode_is*()`). [Commit](https://github.com/frang75/nappgui_src/commit/4a23a88c3c65f451cc11a1efaf324b1cae07ccb1).
- Issues in `hfile_dir_sync()`. [Commit](https://github.com/frang75/nappgui_src/commit/4a23a88c3c65f451cc11a1efaf324b1cae07ccb1).
- Issue in `label_trim()` with `ekELLIPNONE`. [Commit](https://github.com/frang75/nappgui_src/commit/7865f5347dab73d1d3bf0faa301697657fd9ab21).
- Data binding in TableView, ComboBox, ListBox. [Commit](https://github.com/frang75/nappgui_src/commit/8b5a915826474575dfec22675dcbc240d7fe0fa3).
- Buffer overflow in `unicode_convers()` with CJK font names in Win32. [Issue](https://github.com/frang75/nappgui_src/issues/309). [Commit](https://github.com/frang75/nappgui_src/commit/67d0b470085fc1222d83b26b332004d02b1ad199).
- TableView without header draws an extra grid line at the top. [Issue](https://github.com/frang75/nappgui_src/issues/299). [Commit](https://github.com/frang75/nappgui_src/commit/f4c654cc4e9e3e29f3db6604d9ccb9779bd1cb84).
- ListBox item text not centered with images after `listbox_font()`. [Issue](https://github.com/frang75/nappgui_src/issues/296). [Commit](https://github.com/frang75/nappgui_src/commit/f4c654cc4e9e3e29f3db6604d9ccb9779bd1cb84).
- `window_hotkey()` can ignore the keystroke. [Commit](https://github.com/frang75/nappgui_src/commit/1474332609f3bf49ee7f6769ca2a6997d82c40f0).
- Mouse wheel only scrolls in one direction on GTK3. [Issue](https://github.com/frang75/nappgui_src/issues/310). [Commit](https://github.com/frang75/nappgui_src/commit/e6e7df24d7fb37125eadffda6d6cdf8df4aa37b9).
- Horizontal scrolling with trackpad and Magic Mouse. [Issue](https://github.com/frang75/nappgui_src/issues/99). [Commit](https://github.com/frang75/nappgui_src/commit/e6e7df24d7fb37125eadffda6d6cdf8df4aa37b9).
- Scroll-to-focus with **[Tab]** in nested scrolled panels. [Commit]().

### Build System

- Support for `NMake Makefiles` CMake generator. [Issue](https://github.com/frang75/nappgui_src/issues/239). [Commit](https://github.com/frang75/nappgui_src/commit/20cc7d9a7d0cdc679c001ebfe940969a15e834a1).
- Installing `libcurl4-openssl-dev` is no longer necessary. On Linux, `libcurl` is loaded at runtime using `dlib_open()`. [Issue](https://github.com/frang75/nappgui_src/issues/215). [Commit](https://github.com/frang75/nappgui_src/commit/20cc7d9a7d0cdc679c001ebfe940969a15e834a1).
- OpenGL development libraries are no longer required. If not found, `ogl3d` is not compiled. [Issue](https://github.com/frang75/nappgui_src/issues/215). [Commit](https://github.com/frang75/nappgui_src/commit/20cc7d9a7d0cdc679c001ebfe940969a15e834a1).
- Removed the CMake option `NAPPGUI_WEB`. Installing `libwebkit2gtk-*-dev` is no longer necessary. On Linux, WebKitGTK is loaded at runtime using `dlib_open()`. [Commit](https://github.com/frang75/nappgui_src/commit/20cc7d9a7d0cdc679c001ebfe940969a15e834a1).

### Changed

- `gui_update()` adds two parameters (`const bool_t theme, const bool_t scrollers`). [Commit](https://github.com/frang75/nappgui_src/commit/8364d4a069ac5137607eebb926d2512d69b2a748).
- `dlib_open()` adds a new parameter (`const char_t *libvers`). [Commit](https://github.com/frang75/nappgui_src/commit/20cc7d9a7d0cdc679c001ebfe940969a15e834a1).
- Regular expressions use POSIX ERE syntax with RE2 extensions. [Issue](https://github.com/frang75/nappgui_src/issues/126). [Doc](https://www.nappgui.com/en/core/regex.html). [Commit](https://github.com/frang75/nappgui_src/commit/4a23a88c3c65f451cc11a1efaf324b1cae07ccb1).
    - `regex_create()` adds two parameters (`rerror_t *error, uint32_t *errpos`).
    - New type: `rerror_t`.
    - `regex_match()` is thread-safe.
    - Fix crashes and invalid patterns.
- `Heap` is always thread-safe. [Doc](https://www.nappgui.com/en/core/heap.html#h1). [Commit](https://github.com/frang75/nappgui_src/commit/4a23a88c3c65f451cc11a1efaf324b1cae07ccb1).
    - Fix memory corruption in `osapp_task()` threads.
- `stm_read_*_tok()` accept octal and hexadecimal integers. [Commit](https://github.com/frang75/nappgui_src/commit/4a23a88c3c65f451cc11a1efaf324b1cae07ccb1).

### Removed

- `panel_scroll_size()`. [Issue](https://github.com/frang75/nappgui_src/issues/275). [Commit](https://github.com/frang75/nappgui_src/commit/8364d4a069ac5137607eebb926d2512d69b2a748).
- `heap_start_mt()` and `heap_end_mt()`. [Commit](https://github.com/frang75/nappgui_src/commit/4a23a88c3c65f451cc11a1efaf324b1cae07ccb1).

## v1.6.3 - October 01, 2026 (r7077)

### Added

- HiDPI (Per-Monitor-v2) support in the Windows backend. [Issue](https://github.com/frang75/nappgui_src/issues/40). [Doc](https://nappgui.com/en/gui/gui.html#h3). [Commit](https://github.com/frang75/nappgui_src/commit/c4f5990b76c62194e6afd2b024f17ecc6d86a0d5).
    - `gui_dpi_aware()`.
    - `font_native_dpi()`.
    - `font_metrics_dpi()`.
    - `font_with_cell_size()`.
- Wayland support in the GTK3 backend. [Issue](https://github.com/frang75/nappgui_src/issues/279). [Doc](https://nappgui.com/en/gui/gui.html#h4). [Commit](https://github.com/frang75/nappgui_src/commit/d955e72ef15ceb43e295084013c5990727b309ea).
    - `"-gdkbackend=x11"`/`"-gdkbackend=wayland"` `osmain()`/`osmain_sync()` option, to force a specific GDK backend.
- Support for macOS Golden Gate. [Commit](https://github.com/frang75/nappgui_src/commit/d307bdaa3670d577f7345170198b0d8d927f6770).
- OpenGL 4.1 demo in `GLHello`. [Commit](https://github.com/frang75/nappgui_src/commit/cb405fbf5173fe636b0b228f4ba11d26df70759d).

### Fixed

- GTK3 backend no longer forces `GDK_BACKEND=x11`, breaking Wayland-only distros without an X11 session (Ubuntu 26.04+). [Issue](https://github.com/frang75/nappgui_src/issues/279). [Commit](https://github.com/frang75/nappgui_src/commit/d955e72ef15ceb43e295084013c5990727b309ea).
- GTK3 resize issues. [Issue](https://github.com/frang75/nappgui_src/issues/291) [Commit](https://github.com/frang75/nappgui_src/commit/cb405fbf5173fe636b0b228f4ba11d26df70759d).
- GTK3 theme colors: `View` border, `TableView`/`ListBox` row hover/select. [Commit](https://github.com/frang75/nappgui_src/commit/cb405fbf5173fe636b0b228f4ba11d26df70759d).
- GTK3 Scroll-to-focus inside a scrolled `Panel` didn't land on the correct position. [Commit](https://github.com/frang75/nappgui_src/commit/cb405fbf5173fe636b0b228f4ba11d26df70759d).
- GTK3 application dock icon missing since Ubuntu 24.04. [Commit](https://github.com/frang75/nappgui_src/commit/cb405fbf5173fe636b0b228f4ba11d26df70759d).
- GTK3 `UpDown` control clipped its bottom pixel row. [Commit](https://github.com/frang75/nappgui_src/commit/cb405fbf5173fe636b0b228f4ba11d26df70759d).

### Changed

- `window_overlay()` now takes `origin`, `halign` and `valign`. [Commit](https://github.com/frang75/nappgui_src/commit/d955e72ef15ceb43e295084013c5990727b309ea).
- `menu_launch()` coordinates are now local to the parent window. [Commit](https://github.com/frang75/nappgui_src/commit/d955e72ef15ceb43e295084013c5990727b309ea).

### Removed

- `ekFPIXELS`, `ekFPOINTS`, `ekFCELL` font size unit flags in `fstyle_t`. [Commit](https://github.com/frang75/nappgui_src/commit/c4f5990b76c62194e6afd2b024f17ecc6d86a0d5).
- `font_units()`. [Commit](https://github.com/frang75/nappgui_src/commit/c4f5990b76c62194e6afd2b024f17ecc6d86a0d5).
- `textview_units()`. [Commit](https://github.com/frang75/nappgui_src/commit/c4f5990b76c62194e6afd2b024f17ecc6d86a0d5).

## v1.6.2 - July 02, 2026 (r6905)

### Added

- GroupBox `layout_group()`. [Doc](https://nappgui.com/en/gui/layout.html#h5). [Commit](https://github.com/frang75/nappgui_src/commit/ef308181ade42bb9e5d3b2d6a19810d8a9250072).
- `view_tooltip()`. [Commit](https://github.com/frang75/nappgui_src/commit/ef308181ade42bb9e5d3b2d6a19810d8a9250072).
- `panel_scroll_size()`. [Commit](https://github.com/frang75/nappgui_src/commit/ef308181ade42bb9e5d3b2d6a19810d8a9250072).
- `panel_viewport()`. [Commit](https://github.com/frang75/nappgui_src/commit/ef308181ade42bb9e5d3b2d6a19810d8a9250072).
- Support for text in flat buttons. [Commit](https://github.com/frang75/nappgui_src/commit/0a1eaf3bdbe9e1b530550fe3a392e2d37a065687).
    - `button_image_pos()`.
- `stm_read_to_char()`. [Commit](https://github.com/frang75/nappgui_src/commit/7e3c8d30a71c8264a0d235b1ce92b7434f095d0f).
- HTTP request new methods. [Commit](https://github.com/frang75/nappgui_src/commit/7e3c8d30a71c8264a0d235b1ce92b7434f095d0f).
    - `http_put()`.
    - `http_patch()`.
    - `http_delete()`.
- HTTP cookies support. [Issue](https://github.com/frang75/nappgui_src/issues/245). [Doc](https://nappgui.com/en/inet/httpreq.html#h3). [Commit](https://github.com/frang75/nappgui_src/commit/7e3c8d30a71c8264a0d235b1ce92b7434f095d0f).
    - `http_cookies_policy()`.
    - `http_cookies_reload()`.
    - `http_cookies_size()`.
    - `http_cookie_name()`.
    - `http_cookie_value()`.
    - `http_cookie_search()`.
    - `http_cookie_delete()`.
    - `http_cookie_delete_all()`.
- Support for tab control. [Issue](https://github.com/frang75/nappgui_src/issues/37). [Commit](https://github.com/frang75/nappgui_src/commit/930282053741904dad3e5aeda91da0ef2849e6a1).
    * New `Tabs` widget `tabs.h`. [Doc](https://nappgui.com/en/gui/tabs.html).
    * `guicontrol_tabs()`.
    * `cell_tabs()`.
    * `layout_tabs()`.
    * `layout_get_tabs()`.
- TreeView mode support in `TableView`. [Issue](https://github.com/frang75/nappgui_src/issues/36). [Doc](https://nappgui.com/en/gui/tableview.html#h1). [Commit](https://github.com/frang75/nappgui_src/commit/29c7bd3e0243eb38aa9a7e2eafe6cf74830c4ee8).
    - `tableview_tree()`.
    - `tableview_node_row()`.
    - `tableview_row_node()`.
    - New events: `ekGUI_EVENT_TBL_NCHILDREN`, `ekGUI_EVENT_TBL_NODEINFO`, `ekGUI_EVENT_TBL_EXPAND`.
    - New types: `EvTbNode`, `EvTbNodeInfo`, `EvTbExpand`.
    - New field `void *node` in `EvTbPos`, populated in tree mode.
    - `[+]/[Numpad+]` expands the focused node.
    - `[-]/[Numpad-]` collapses the focused node.
- TreeSt/TreePt new data structures. [Doc](https://nappgui.com/en/core/treest.html). [Commit](https://github.com/frang75/nappgui_src/commit/6d2d5cbe202a0106f63f4a8e26bbc6bd847ce03e).
    - `core/treest.h`.
    - `core/treept.h`.
    - `core/treest.hpp`.
    - `core/treept.hpp`.

### Fixed

- Issue in `label_color()`. [Commit](https://github.com/frang75/nappgui_src/commit/ef308181ade42bb9e5d3b2d6a19810d8a9250072).
- Issue in `window_control_frame()` with SplitViews. [Commit](https://github.com/frang75/nappgui_src/commit/ef308181ade42bb9e5d3b2d6a19810d8a9250072).
- Issue in `comwin_color()` position in macOS. [Commit](https://github.com/frang75/nappgui_src/commit/ef308181ade42bb9e5d3b2d6a19810d8a9250072).
- GIF support for Ubuntu 26.04 LTS. [Commit](https://github.com/frang75/nappgui_src/commit/7b8fa4ce0721b5af318b0041cd120c070677de5c).
- Vulnerabilities in HTTP request. [Commit](https://github.com/frang75/nappgui_src/commit/e3b7b9cc35ec756b46079524858ae53cced71bf4). [Commit](https://github.com/frang75/nappgui_src/commit/f2925652de4ebebbff4480b1b1f24ea02e156086).
- Vulnerabilities in resource packs. [Commit](https://github.com/frang75/nappgui_src/commit/cd6471f5f86cfe9e3f54085ea5cf7f913d696189).

### Changed

- `http_add_header()` now returns `bool_t`. [Commit](https://github.com/frang75/nappgui_src/commit/f2925652de4ebebbff4480b1b1f24ea02e156086).

### Removed

- `panel_scroll_width()`. [Commit](https://github.com/frang75/nappgui_src/commit/ef308181ade42bb9e5d3b2d6a19810d8a9250072).
- `panel_scroll_height()`. [Commit](https://github.com/frang75/nappgui_src/commit/ef308181ade42bb9e5d3b2d6a19810d8a9250072).

## v1.6.1 - Apr 02, 2026 (r6787)

### Added

- `gui_device()`. [Commit](https://github.com/frang75/nappgui_src/commit/6b83033f585fa3d12fee07a121ab3f2a6516d427).
- `gui_workarea()`. [Commit](https://github.com/frang75/nappgui_src/commit/6b83033f585fa3d12fee07a121ab3f2a6516d427).
- Support for gui lines. [Commit](https://github.com/frang75/nappgui_src/commit/2b0099603323ae7a35b8ee6998d35af94f5b16c8).
    * New `Line` widget `line.h`. [Doc](https://nappgui.com/en/gui/line.html).
    * `guicontrol_line()`.
    * `cell_line()`.
    * `layout_line()`.
    * `layout_get_line()`.

### Changed

- `label_min_width()` renamed by `label_width()`. [Commit](https://github.com/frang75/nappgui_src/commit/2b0099603323ae7a35b8ee6998d35af94f5b16c8).
- `button_min_width()` renamed by `button_width()`. [Commit](https://github.com/frang75/nappgui_src/commit/2b0099603323ae7a35b8ee6998d35af94f5b16c8).
- `edit_min_width()` renamed by `edit_width()`. [Commit](https://github.com/frang75/nappgui_src/commit/2b0099603323ae7a35b8ee6998d35af94f5b16c8).
- `edit_min_height()` renamed by `edit_height()`. [Commit](https://github.com/frang75/nappgui_src/commit/2b0099603323ae7a35b8ee6998d35af94f5b16c8).
- `combo_min_width()` renamed by `combo_width()`. [Commit](https://github.com/frang75/nappgui_src/commit/2b0099603323ae7a35b8ee6998d35af94f5b16c8).
- `slider_min_width()` renamed by `slider_length()`. [Commit](https://github.com/frang75/nappgui_src/commit/2b0099603323ae7a35b8ee6998d35af94f5b16c8).
- `progress_min_width()` renamed by `progress_width()`. [Commit](https://github.com/frang75/nappgui_src/commit/2b0099603323ae7a35b8ee6998d35af94f5b16c8).

### Fixed

- Avoid flickering in Win32 when `SplitView` divider moves. [Commit](https://github.com/frang75/nappgui_src/commit/5f75ca09943e18eba72334435253fffbf80f8d50).
- Fix scrolling in macOS when `Panel` has scrollbars. [Commit](https://github.com/frang75/nappgui_src/commit/0acdbc2f9aa63fac8d6c140b7aa35ec577f6dc5b).
- Fix crash in `window.c`. [Commit](https://github.com/frang75/nappgui_src/commit/385971c00d805f1c4e7d4068ad55110e1c5ee9a7).

## v1.6.0 - Dec 31, 2025 (r6721)

### Added

- `label_trim()`. [Commit](https://github.com/frang75/nappgui_src/commit/09a008fef1b66acca91f36a241ef189d81c217cd).
- `dbind_sizeof()`. [Commit](https://github.com/frang75/nappgui_src/commit/f82f076aab6cbacf31a83589c29af42f81051e0e).
- `str_mem()`. [Commit](https://github.com/frang75/nappgui_src/commit/f82f076aab6cbacf31a83589c29af42f81051e0e).
- `image_mem()`. [Commit](https://github.com/frang75/nappgui_src/commit/f82f076aab6cbacf31a83589c29af42f81051e0e).
- Support for maximize/minimize windows. [Doc](https://nappgui.com/en/gui/window.html#h1). [Commit](https://github.com/frang75/nappgui_src/commit/628d23d0961d5a6aafc5162af7973743cf87ca1e).
    - `window_maximize()`.
    - `window_minimize()`.
    - `window_get_maximize()`.
    - `window_get_minimize()`.
- `layout_hexpandn()`, `layout_vexpandn()`. [Commit](https://github.com/frang75/nappgui_src/commit/5e1caadc4f5c288dc9a5be42b39551e88a0524fb).

### Changed

- `comwin_open_file()` adds a new parameter `const char_t *filename`. [Commit](https://github.com/frang75/nappgui_src/commit/5e6cc6b509cbb8e16824086abb4de59634e3b87d).
- `comwin_save_file()` adds a new parameter `const char_t *filename`. [Commit](https://github.com/frang75/nappgui_src/commit/5e6cc6b509cbb8e16824086abb4de59634e3b87d).
- `dbind_binary()` adds a new parameter `FPtr_size`. [Commit](https://github.com/frang75/nappgui_src/commit/f82f076aab6cbacf31a83589c29af42f81051e0e).
- `window_size()` renamed by `window_client_size()`. [Commit](https://github.com/frang75/nappgui_src/commit/628d23d0961d5a6aafc5162af7973743cf87ca1e).
- `window_is_visible()` renamed by `window_get_visible()`. [Commit](https://github.com/frang75/nappgui_src/commit/628d23d0961d5a6aafc5162af7973743cf87ca1e).

### Improved

- Text rendering backend. Refactor and full tests. [Commit](https://github.com/frang75/nappgui_src/commit/749332c36d2a3c3ad989a057a859ef5da73d3550).
- `Label` implementation as custom control. Removed `OSLabel` and all platform-specific code. [Commit](https://github.com/frang75/nappgui_src/commit/09a008fef1b66acca91f36a241ef189d81c217cd).
- Custom controls use an optimized `View` API `vctrl.inl`. No changes in public API. [Commit](https://github.com/frang75/nappgui_src/commit/08d76bad19e94ce016889e2843e51c4a0612fc95).

### Fixed

- Minor issue when removing columns or rows dynamically from layouts. [Commit](https://github.com/frang75/nappgui_src/commit/db6de0df4a7453182376f9f54cddceae98a716e9).
- Flickering in toolbutton (Win32). [Commit](https://github.com/frang75/nappgui_src/commit/0975bd1846369d3ebe56a34138221e7fcaae8a44).
- Win32 multiple tooltips in same window. [Commit](https://github.com/frang75/nappgui_src/commit/582457afb98db79e3be08df810ebdb1467ff008a).
- Win32 popup avoid change selection with mouse wheel. [Commit](https://github.com/frang75/nappgui_src/commit/5e1caadc4f5c288dc9a5be42b39551e88a0524fb).
- `ekGUI_OFF` issue in Gtk menu. [Issue](https://github.com/frang75/nappgui_src/issues/202). [Commit](https://github.com/frang75/nappgui_src/commit/5c113a422114f03ef97883b85aed83ed98a98cbd).
- `SplitView` minor fix macOS/Linux. [Commit](https://github.com/frang75/nappgui_src/commit/5c113a422114f03ef97883b85aed83ed98a98cbd).

### Build System

- Support for Visual Studio 2026. [Commit](https://github.com/frang75/nappgui_src/commit/9c393aeac96ba5ccdd6fb60c94a03a773ceeb581).
- Support for Windows ARM. [Issue](https://github.com/frang75/nappgui_src/issues/141). [Commit](https://github.com/frang75/nappgui_src/commit/9c393aeac96ba5ccdd6fb60c94a03a773ceeb581).

## v1.5.3 - Sep 25, 2025 (r6604)

### Added

- `button_hpadding()`. [Doc](https://nappgui.com/en/gui/button.html#h3). [Commit](https://github.com/frang75/nappgui_src/commit/81e47587d356757dabaae565df0ddb54599ccf19).
- `label_get_text()`. [Commit](https://github.com/frang75/nappgui_src/commit/c57f87ff5916ca624bf5bd93484b68f693c7eb25).
- `button_get_text()`. [Commit](https://github.com/frang75/nappgui_src/commit/c57f87ff5916ca624bf5bd93484b68f693c7eb25).
- `button_get_image()`. [Commit](https://github.com/frang75/nappgui_src/commit/7d158af6719910c4c89425830ac55bc6d65d1e17).
- `button_get_image_alt()`. [Commit](https://github.com/frang75/nappgui_src/commit/7d158af6719910c4c89425830ac55bc6d65d1e17).
- `combo_get_image()`. [Commit](https://github.com/frang75/nappgui_src/commit/5ef9bf3009fbf1737c0e24fee1eb49a73de2d3e3).
- `imageview_get_image()`. [Commit](https://github.com/frang75/nappgui_src/commit/5ef9bf3009fbf1737c0e24fee1eb49a73de2d3e3).
- `listbox_get_image()`. [Commit](https://github.com/frang75/nappgui_src/commit/5ef9bf3009fbf1737c0e24fee1eb49a73de2d3e3).
- `popup_get_image()`. [Commit](https://github.com/frang75/nappgui_src/commit/5ef9bf3009fbf1737c0e24fee1eb49a73de2d3e3).

- New functions in `PopUp` and `Combo`. [Doc](https://nappgui.com/en/gui/combo.html). [Commit](https://github.com/frang75/nappgui_src/commit/850954a50d2dfde51cd846dbb306cd9c6345c2dc).
    - `popup_ins_elem()`.
    - `popup_del_elem()`.
    - `combo_OnFocus()`.
    - `combo_OnSelect()`.
    - `combo_min_width()`.
    - `combo_passmode()`.
    - `combo_editable()`.
    - `combo_autoselect()`.
    - `combo_select()`.
    - `combo_copy()`.
    - `combo_cut()`.
    - `combo_paste()`.
    - `combo_clear()`.
    - `combo_list_height()`.
    - `combo_selected()`.
    - `combo_get_selected()`.
- `font_units()`. [Commit](https://github.com/frang75/nappgui_src/commit/5d83237eaa6e4918f35f8ee46acf197d7cf4cb78).
- Support for `ekFCELL` in `textview_units()`. [Commit](https://github.com/frang75/nappgui_src/commit/5d83237eaa6e4918f35f8ee46acf197d7cf4cb78).
- `osbs_macos()` and `macos_t`. [Commit](https://github.com/frang75/nappgui_src/commit/d2b98c9cdd0ea04391272cf3490b6e55073978a7).
- `tableview_del_column()`. [Commit](https://github.com/frang75/nappgui_src/commit/e63b52b4376e47613fceec0da60829640a9a398c).
- `tableview_column_count()`. [Commit](https://github.com/frang75/nappgui_src/commit/e63b52b4376e47613fceec0da60829640a9a398c).
- `tableview_column_icon()`. [Commit](https://github.com/frang75/nappgui_src/commit/e63b52b4376e47613fceec0da60829640a9a398c).
- `EvTbCell` adds a `const Image *icon` member. [Commit](https://github.com/frang75/nappgui_src/commit/e63b52b4376e47613fceec0da60829640a9a398c).
- `comwin_select_dir()`. [Commit](https://github.com/frang75/nappgui_src/commit/88ea5d393dfe9c2e07e8b400e0eff9433f98bead).
- Array serialization with user data. [Commit](https://github.com/frang75/nappgui_src/commit/8b83f3700788998794a6b790237c844fe34ebb3e).
    - `arrst_read_ex()`.
    - `arrst_write_ex()`.
    - `arrpt_read_ex()`.
    - `arrpt_write_ex()`.

### Fixed

- Issue in `label_align()`. [Issue](https://github.com/frang75/nappgui_src/issues/225). [Commit](https://github.com/frang75/nappgui_src/commit/0afe4f04611fc14ce8274bcb2f200660f3745f0e).
- Issue in `Edit` single-line scroll in macOS. [Issue](https://github.com/frang75/nappgui_src/issues/230). [Commit](https://github.com/frang75/nappgui_src/commit/9f54924b9b0cc1f405a13d47a6b305a8f69f5fc0).
- Issues in `Combo`. [Issue](https://github.com/frang75/nappgui_src/issues/86). [Issue](https://github.com/frang75/nappgui_src/issues/81). [Issue](https://github.com/frang75/nappgui_src/issues/68). [Commit](https://github.com/frang75/nappgui_src/commit/850954a50d2dfde51cd846dbb306cd9c6345c2dc).
- Added include guard to `bmath.hpp`. [Issue](https://github.com/frang75/nappgui_src/issues/235). [Commit](https://github.com/frang75/nappgui_src/commit/5d83237eaa6e4918f35f8ee46acf197d7cf4cb78).
- `image_trim()`. [Issue](https://github.com/frang75/nappgui_src/issues/238). [Commit](https://github.com/frang75/nappgui_src/commit/e63b52b4376e47613fceec0da60829640a9a398c).

### Changed

- `button_vpadding()` also is applied to flat buttons. [Doc](https://nappgui.com/en/gui/button.html#h3). [Commit](https://github.com/frang75/nappgui_src/commit/81e47587d356757dabaae565df0ddb54599ccf19).
- `label_OnClick()` pass `EvMouse` event param, instead `EvText`. [Commit](https://github.com/frang75/nappgui_src/commit/c57f87ff5916ca624bf5bd93484b68f693c7eb25).
- `listbox_text()` renamed by `listbox_get_text()` for API coherence. [Commit](https://github.com/frang75/nappgui_src/commit/c57f87ff5916ca624bf5bd93484b68f693c7eb25).
- `tableview_new_column_text()` renamed by `tableview_add_column_text()`. [Commit](https://github.com/frang75/nappgui_src/commit/e63b52b4376e47613fceec0da60829640a9a398c).
- `comwin_open_file()` adds a new `caption` parameter. [Commit](https://github.com/frang75/nappgui_src/commit/88ea5d393dfe9c2e07e8b400e0eff9433f98bead).
- `comwin_save_file()` adds a new `caption` parameter. [Commit](https://github.com/frang75/nappgui_src/commit/88ea5d393dfe9c2e07e8b400e0eff9433f98bead).

### Removed

- `combo_duplicates()`. [Commit](https://github.com/frang75/nappgui_src/commit/850954a50d2dfde51cd846dbb306cd9c6345c2dc).

### Build system

- Fix issue in macOS with CMake 4. [Commit](https://github.com/frang75/nappgui_src/commit/9eea4b36544305e4d5c4c6b57e87ceb941e657cf).
- Moved Win32 Web depends to `src/osgui/win/depends` from `prj/depend/web`. [Commit](https://github.com/frang75/nappgui_src/commit/ea1734559c62e21bc8862826074db804e0a129ba).
- Renamed macros definition files `.def` to `.hdf`, because incompatibility with older MSVC versions. [Commit](https://github.com/frang75/nappgui_src/commit/2e5ea8e89b3ca0ab4d3819016ccc8d823452a0aa).
- Fix conversions and switch warnings. [Commit](https://github.com/frang75/nappgui_src/commit/03d8004eca22aeada4f3a95386b9a9e6e7e4f68d).
- Updated to macOS Tahoe. [Commit](https://github.com/frang75/nappgui_src/commit/7e3a3b03aacdfceec62b6b08c4758f6837497020).

## v1.5.2 - June 30, 2025 (r6370)

### Added

- `tableview_column_align()`. [Commit](https://github.com/frang75/nappgui_src/commit/6062c1daf0cfe35acdcb99b5b5119a05455447c3).
- Improved `SplitView` support. [Doc](https://nappgui.com/en/gui/splitview.html). [Commit](https://github.com/frang75/nappgui_src/commit/2cb829bb4f1d69678d6ebb0d819f8b5b6f551125).
    * Added `split_mode_t` enum.
    * Added `splitview_get_pos()`.
    * Added `splitview_visible0()`.
    * Added `splitview_visible1()`.
    * Added `splitview_minsize0()`.
    * Added `splitview_minsize1()`.
    * Added `splitview_get_pos()`.
    * Added `splitview_webview()`.
    * Added `splitview_tableview()`.
    * `splitview_pos()` adds a new `mode` parameter.
    * Removed `splitview_size()`.
    * Renamed `splitview_text()` by `splitview_textview()`.
    * Renamed `splitview_split()` by `splitview_splitview()`.
- New library `encode` with support for data formats and encodings. [Issue](https://github.com/frang75/nappgui_src/issues/176) **Set5**. [Commit](https://github.com/frang75/nappgui_src/commit/b936b4d388dcc2eef40b0d6ef11bb55dc50e0999).

### Fixed

- `gui_text()` bypass `const char_t*` strings. [Commit](https://github.com/frang75/nappgui_src/commit/e6cf5a6dbd9f39a6283130f18e5ef9ef65442d9a).

### Changed

- `Json`, `Base64` and `Url` modules moved from `inet` to `encode` to avoid `libcurl` dependencies when using them. [Issue](https://github.com/frang75/nappgui_src/issues/176) **Set5**. [Commit](https://github.com/frang75/nappgui_src/commit/b936b4d388dcc2eef40b0d6ef11bb55dc50e0999).

### Build system

- NAppGUI demos use `nap_link_inet()`, `nap_link_opengl()` for coherence with documentation. [Issue](https://github.com/frang75/nappgui_src/issues/182). [Commit](https://github.com/frang75/nappgui_src/commit/fe8b336e1dae40d10dfebc667e7cc97d47801e24).
- Added `RelWithDebInfo` and `MinSizeRel` to NAppGUI configurations. [Issue](https://github.com/frang75/nappgui_src/issues/155). [Commit](https://github.com/frang75/nappgui_src/commit/e8398c8ee1bcb391a5c30c02b2efa0bc5c5506e7).
- Fix warnings in legacy versions of GCC/Clang. [Commit](https://github.com/frang75/nappgui_src/commit/48dc3cb85379b8c3262f6626fadabd8dbccbdb0b).
- Support for CMake 4.0. [Commit](https://github.com/frang75/nappgui_src/commit/156ae3fdc93d40e9e0f141f22e724107947f3124).
- Fix issue when build NAppGUI shared libraries. [Issue](https://github.com/frang75/nappgui_src/issues/214). [Commit](https://github.com/frang75/nappgui_src/commit/850b45300ae6efd00b3b293477969077885e4cd5).

## v1.5.1 - March 30, 2025 (r6128)

### Added

- `window_is_visible()`. [Issue](https://github.com/frang75/nappgui_src/issues/173). [Commit](https://github.com/frang75/nappgui_src/commit/a415b4f3db1abd6d147f5a35d103debb6973e629).
- `ekGUI_SCALE_ADJUST` to `gui_scale_t`, for `imageview_scale()`. [Commit](https://github.com/frang75/nappgui_src/commit/814e28b45ac1cbf91b70de412f55724b819e158a).
- `button_min_width()`. [Commit](https://github.com/frang75/nappgui_src/commit/8639d19df195376620179e17f523646242a5e823).
- `edit_min_width()`. [Commit](https://github.com/frang75/nappgui_src/commit/8639d19df195376620179e17f523646242a5e823).
- `edit_min_height()`. [Commit](https://github.com/frang75/nappgui_src/commit/788f43a0d26cc80540671a822933d48fb593f93e).
- `button_get_font()`. [Commit](https://github.com/frang75/nappgui_src/commit/8639d19df195376620179e17f523646242a5e823).
- `label_min_width()`. [Commit](https://github.com/frang75/nappgui_src/commit/bccc5d36a6ec9f68b0f3e682067da456b2b98ba4).
- `label_get_font()`. [Commit](https://github.com/frang75/nappgui_src/commit/bccc5d36a6ec9f68b0f3e682067da456b2b98ba4).
- `progress_min_width()`. [Commit](https://github.com/frang75/nappgui_src/commit/bccc5d36a6ec9f68b0f3e682067da456b2b98ba4).
- `slider_min_width()`. [Commit](https://github.com/frang75/nappgui_src/commit/bccc5d36a6ec9f68b0f3e682067da456b2b98ba4).
- Dynamic menus. [Doc](https://nappgui.com/en/gui/menu.html). [Issue](https://github.com/frang75/nappgui_src/issues/174). [Commit](https://github.com/frang75/nappgui_src/commit/bd9fb788c687bd7a6c31bf115cd9a82e2b87ffe2).
    * Renamed `menu_add_item()`, previously `menu_item()`.
    * Renamed `menu_count()`, previously `menu_size()`.
    * Removed `menu_hide()`.
    * Added `menu_ins_item()`.
    * Added `menu_del_item()`.
    * Added `menu_get_citem()`.
    * Added `menu_is_menubar()`.
    * Added `menuitem_get_text()`.
    * Added `menuitem_get_image()`.
    * Added `menuitem_get_separator()`.
    * Added `menuitem_get_enabled()`.
    * Added `menuitem_get_visible()`.
    * Added `menuitem_get_state()`.
- `edit_OnChange()` set `cpos` and `len` values in `EvText` event parameters. [Commit](https://github.com/frang75/nappgui_src/commit/788f43a0d26cc80540671a822933d48fb593f93e).
- `b64_encode_from_cstr()`. [Commit](https://github.com/frang75/nappgui_src/commit/788f43a0d26cc80540671a822933d48fb593f93e).
- `menuitem_get_submenu()`. [Commit](https://github.com/frang75/nappgui_src/commit/7e7f4da78c6b18aa25956356dfa853e134e027da).
- `layout_dbind_get_obj()`. [Commit](https://github.com/frang75/nappgui_src/commit/7e7f4da78c6b18aa25956356dfa853e134e027da).
- `listbox_get_selected()`. [Commit](https://github.com/frang75/nappgui_src/commit/7e7f4da78c6b18aa25956356dfa853e134e027da).
- `listbox_get_row_height()`. [Commit](https://github.com/frang75/nappgui_src/commit/7e7f4da78c6b18aa25956356dfa853e134e027da).
- `textview_cpos_printf()`. [Issue](https://github.com/frang75/nappgui_src/issues/193). [Commit](https://github.com/frang75/nappgui_src/commit/4732dc96bdbc879f999d760887efa18f293ceb3c).
- `textview_cpos_writef()`. [Issue](https://github.com/frang75/nappgui_src/issues/193). [Commit](https://github.com/frang75/nappgui_src/commit/4732dc96bdbc879f999d760887efa18f293ceb3c).
- `textview_del_select()`. [Issue](https://github.com/frang75/nappgui_src/issues/193). [Commit](https://github.com/frang75/nappgui_src/commit/4732dc96bdbc879f999d760887efa18f293ceb3c).

### Changed

- `label_multiline()` in now a setter and not a constructor. [Commit](https://github.com/frang75/nappgui_src/commit/bccc5d36a6ec9f68b0f3e682067da456b2b98ba4).
- `menu_launch()` adds a new `Window` parameter. [Commit](https://github.com/frang75/nappgui_src/commit/7e7f4da78c6b18aa25956356dfa853e134e027da).
- `textview_apply_sel()` renamed by `textview_apply_select()`. [Issue](https://github.com/frang75/nappgui_src/issues/193). [Commit](https://github.com/frang75/nappgui_src/commit/4732dc96bdbc879f999d760887efa18f293ceb3c).

### Improved

- Full review and rewrite layout compose, natural sizing and expand algorithms, to avoid known problems in user resizing. [Commit](https://github.com/frang75/nappgui_src/commit/a84740a54512af6e1f49577478406f733079fb5e).

### Fixed

- `popup_clear()` issue in macOS. [Issue](https://github.com/frang75/nappgui_src/issues/123). [Commit](https://github.com/frang75/nappgui_src/commit/b61c5cdda50b1587646c6b2fa7df3a99b8a25741).
- `json_write()` issue with `null` values. [Issue](https://github.com/frang75/nappgui_src/issues/175). [Commit](https://github.com/frang75/nappgui_src/commit/d2baa3f2823aeebf554f7492cad205b7ca29a7ca).
- Issue in NRC generated string with new lines. [Issue](https://github.com/frang75/nappgui_src/issues/177). [Commit](https://github.com/frang75/nappgui_src/commit/c4359a9ff45e5c54547048f1046d64d5f22e987a).
- Issue in `str_relpath()`. [Commit](https://github.com/frang75/nappgui_src/commit/b34b6832c361ada1acc3a6a3235ea2fa65a71d88).
- `image_write()` in macOS, with indexed BMPs. [Commit](https://github.com/frang75/nappgui_src/commit/4bc8cd66ff0d4d9a341ad4a7cd17604cc36827f3).
- Issue in `dbind()` default values in struct types. [Commit](https://github.com/frang75/nappgui_src/commit/73a8e0775588edd053ba707c8a748ce2b0b8c9e7).
- Avoid GTK Warnings in `edit_OnFilter()` events with multiline controls. [Issue](https://github.com/frang75/nappgui_src/issues/187). [Commit](https://github.com/frang75/nappgui_src/commit/788f43a0d26cc80540671a822933d48fb593f93e).
- Excessive internal padding in GTK `button_flat()`. [Commit](https://github.com/frang75/nappgui_src/commit/788f43a0d26cc80540671a822933d48fb593f93e).
- `dlib_open()` supports MinGW DLL naming `libXXXX.dll`. [Commit](https://github.com/frang75/nappgui_src/commit/71cf9b6bd7fa452e1a240832e005ebce96a498a6).

### Build system

- Updated to macOS Sequoia. [Commit](https://github.com/frang75/nappgui_src/commit/a524558a4267bd53f7853ce7161846cf42a75361).

## v1.5.0 - Jan 1, 2025 (r5810)

### Added

- `.clang-format` file. [Issue](https://github.com/frang75/nappgui_src/issues/161). [Commit](https://github.com/frang75/nappgui_src/commit/40356b8b17a7cb1f39c2bdfa3c7d4e8ce6ef35d8).
- `arrst_insert_n0()`. [Doc](https://nappgui.com/en/core/arrst.html#f24). [Commit](https://github.com/frang75/nappgui_src/commit/50887ca89b6a844f6b683ca1d2937f3a03cfb004).
- `listbox_del_elem()`. [Doc](https://nappgui.com/en/gui/listbox.html#f9). [Commit](https://github.com/frang75/nappgui_src/commit/50887ca89b6a844f6b683ca1d2937f3a03cfb004).
- `bfile_rename()`. [Doc](https://nappgui.com/en/osbs/bfile.html#f21). [Commit](https://github.com/frang75/nappgui_src/commit/50887ca89b6a844f6b683ca1d2937f3a03cfb004).
- Improved support for data binding [Doc](https://nappgui.com/en/core/dbind.html). [Commit](https://github.com/frang75/nappgui_src/commit/ed4d43572d6c93ca6ee1ddfbe00d8640a519fa76).
    * Added `core::dbindst_t` result type.
    * `dbind()` returns now `dbindst_t`.
    * `dbind_enum()` returns now `dbindst_t`.
    * Added `dbind_binary()`.
    * Added `dbind_alias()`.
    * Added `dbind_unreg()`.
    * Added `dbind_copy()`.
    * Added `dbind_cmp()`.
    * Added `dbind_equ()`.
    * Added `json_read_str()`.
    * Added `json_write_str()`.
    * Added `buffer_read()`.
    * Added `buffer_write()`.
    * Added `JsonOpts` new field `ArrPt(String) *log`.
- `bfile_dir_tmp()`. [Commit](https://github.com/frang75/nappgui_src/commit/f7b5470cbcabeb7bceb27268f718ccd118a7b9c0).
- `hfile_tmp_path()`. [Commit](https://github.com/frang75/nappgui_src/commit/f7b5470cbcabeb7bceb27268f718ccd118a7b9c0).
- `b64_encode_from_stm`. [Commit](https://github.com/frang75/nappgui_src/commit/f7b5470cbcabeb7bceb27268f718ccd118a7b9c0).
- `b64_encode_from_file`. [Commit](https://github.com/frang75/nappgui_src/commit/f7b5470cbcabeb7bceb27268f718ccd118a7b9c0).
- `b64_decode_from_str`. [Commit](https://github.com/frang75/nappgui_src/commit/f7b5470cbcabeb7bceb27268f718ccd118a7b9c0).
- `b64_decode_from_data`. [Commit](https://github.com/frang75/nappgui_src/commit/f7b5470cbcabeb7bceb27268f718ccd118a7b9c0).
- `b64_encode_from_data`. [Commit](https://github.com/frang75/nappgui_src/commit/f7b5470cbcabeb7bceb27268f718ccd118a7b9c0).

### Changed

- `SetSt()`, `SetPt()` use compare-key instead compare-objects. [Commit](https://github.com/frang75/nappgui_src/commit/ed4d43572d6c93ca6ee1ddfbe00d8640a519fa76).

### Fixed

- Issue in `Layout` when window becomes very small. [Commit](https://github.com/frang75/nappgui_src/commit/3d616fa82e072b6c46f4cf196df0516912ab634c).
- Issue in `bmath_prec()`. [Commit](https://github.com/frang75/nappgui_src/commit/062d2a69ea187c2c983b0db02f022a7552295a19).
- Vulnerability in `str_upd()`. [Commit](https://github.com/frang75/nappgui_src/commit/50887ca89b6a844f6b683ca1d2937f3a03cfb004).
- Issue in `dlib_open()` in macOS. [Issue](https://github.com/frang75/nappgui_src/issues/164). [Commit](https://github.com/frang75/nappgui_src/commit/393f098c8153dba0282546cb48b47b4dbe4fc217).
- Issue in `heap_realloc_n()` macro parenthesis. [Issue](https://github.com/frang75/nappgui_src/issues/166). [Commit](https://github.com/frang75/nappgui_src/commit/7653f529f15d8e748d47ef3772ac349ddd6f4231).

### Improved

- Refactor code using `cast()` macro for pointer conversion. [Commit](https://github.com/frang75/nappgui_src/commit/569e797f74f94c54b81d6b7f5f3bd56e43f812c0), [Commit](https://github.com/frang75/nappgui_src/commit/79c15ce90743d9f58488e10d41a992613ebb092e), [Commit](https://github.com/frang75/nappgui_src/commit/dd459fbe248735fef5ba08f71ca77325b55e5bde).

### Build system

- Avoid NAppGUI library paths used as global headers search path. [Issue](https://github.com/frang75/nappgui_src/issues/153). [Commit](https://github.com/frang75/nappgui_src/commit/07b481226c16974707b83ecad6ac5554af5b2f34).

## v1.4.3 - Oct 12, 2024 (r5533)

### Added

* macOS support for `edit_select()`. [Commit](https://github.com/frang75/nappgui_src/commit/d54bdc23f73800817975a840d3d927f00b720452).
* macOS support for `edit_copy()`, `edit_paste()` and `edit_cut()`. [Commit](https://github.com/frang75/nappgui_src/commit/63e667c951ff4850b25de073643c9bdda7069e5e).
* New demo on text selection and clipboard. [Doc](https://nappgui.com/en/howto/guihello.html#h5). [Commit](https://github.com/frang75/nappgui_src/commit/96f6fc272850376103050f283171d60da1f0c00b).
* macOS support for `textview_select()`. [Commit](https://github.com/frang75/nappgui_src/commit/f6f7ca5a2adbab9119c4c3b168747738ad40a96d).
* macOS support for `textview_copy()`, `textview_paste()` and `textview_cut()`. [Commit](https://github.com/frang75/nappgui_src/commit/f6f7ca5a2adbab9119c4c3b168747738ad40a96d).
* macOS support for `textview_OnFilter()`. [Commit](https://github.com/frang75/nappgui_src/commit/f6f7ca5a2adbab9119c4c3b168747738ad40a96d).
* `unicode_move()`. [Doc](https://nappgui.com/en/sewer/unicode.html#f15). [Commit](https://github.com/frang75/nappgui_src/commit/f6f7ca5a2adbab9119c4c3b168747738ad40a96d).
* Button shortcuts. [Doc](https://nappgui.com/en/gui/button.html#h2). [Commit](https://github.com/frang75/nappgui_src/commit/199ffb74dd61105ae6ee541d6c71d21d1fe1d328).
* `textview_wrap()`. [Doc](https://nappgui.com/en/gui/textview.html#h4). [Issue](https://github.com/frang75/nappgui_src/issues/97). [Commit](https://github.com/frang75/nappgui_src/commit/25ea6095a5143249de454379cf222f06610bb258).
* `view_allow_tab()`. [Doc](https://nappgui.com/en/gui/view.html#f24). [Commit](https://github.com/frang75/nappgui_src/commit/811c72ebe9d198e87398c7060628580f81cb8573).
* `textview_apply_all()`, `textview_apply_sel()`. [Doc](https://nappgui.com/en/gui/textview.html#h4). [Issue](https://github.com/frang75/nappgui_src/issues/147). [Commit](https://github.com/frang75/nappgui_src/commit/f6c2ee06145f6f8c830c1e3870a1ecb6ff517b36).
* `textview_show_select()`. [Commit](https://github.com/frang75/nappgui_src/commit/f6c2ee06145f6f8c830c1e3870a1ecb6ff517b36).
* New TextEditor demo. [Doc](https://nappgui.com/en/howto/guihello.html#h6). [Commit](https://github.com/frang75/nappgui_src/commit/f6c2ee06145f6f8c830c1e3870a1ecb6ff517b36).
* Support for OpenGL 3D graphics. [Issue](https://github.com/frang75/nappgui_src/issues/84). [Commit](https://github.com/frang75/nappgui_src/commit/241be10f0258ff2ecaf2087a3a033876aa4b58cd).
    * New library `OGL3D`.
    * OpenGL context `<ogl3d/ogl3d.h>`.
    * [Documentation](https://nappgui.com/en/ogl3d/ogl3d.html).
    * [Demo](https://nappgui.com/en/howto/glhello.html).
* `draw_r2df()`, `draw_r2dd()`, `Draw::r2d()`. [Commit](https://github.com/frang75/nappgui_src/commit/51d4022b5d7535f325b253a29e653b9b88b5ced7).
* `draw2d_preferred_monospace()`. [Commit](https://github.com/frang75/nappgui_src/commit/3e0bb15a8244d8d5e21a055148deda48ab09c74b).
* `listbox_font()`. [Commit](https://github.com/frang75/nappgui_src/commit/3e0bb15a8244d8d5e21a055148deda48ab09c74b).
* `ekFCELL` in font style to indicate the font size means cell height. [Commit](https://github.com/frang75/nappgui_src/commit/3e0bb15a8244d8d5e21a055148deda48ab09c74b).
* Support for font stretch. [Doc](https://nappgui.com/en/draw2d/font.html#h6). [Commit](https://github.com/frang75/nappgui_src/commit/3e0bb15a8244d8d5e21a055148deda48ab09c74b).
    * `font_with_width()`.
    * `font_with_xscale()`.
    * `font_width()`.
    * `font_xscale()`.

### Fixed

* GTK scrollbars position. [Commit](https://github.com/frang75/nappgui_src/commit/5c41f9697ea7e6664b8b9db6cf16c32229ea8c36).
* GTK flatbutton padding. [Commit](https://github.com/frang75/nappgui_src/commit/5c41f9697ea7e6664b8b9db6cf16c32229ea8c36).
* GTK render listbox checks in Xubuntu. [Commit](https://github.com/frang75/nappgui_src/commit/3c6247159f311195b2871b1fa10492c986b4f42d).
* macOS HighSierra and lowers focus ring drawing issue. [Commit](https://github.com/frang75/nappgui_src/commit/a163cb2555101b831414b6deb781a1d1c49ccd42).
* Issue in `dbind_destroy()`. [Commit](https://github.com/frang75/nappgui_src/commit/f8e16ad9d7712339400ca55b1a3ab4a426f1da2a).
* Issue in `layout_panel_replace()`. [Commit](https://github.com/frang75/nappgui_src/commit/f8e16ad9d7712339400ca55b1a3ab4a426f1da2a).
* GTK buttons always show shortcut underscore. [Commit](https://github.com/frang75/nappgui_src/commit/3e0bb15a8244d8d5e21a055148deda48ab09c74b).
* macOS pushbuttons images were not shown. [Commit](https://github.com/frang75/nappgui_src/commit/3e0bb15a8244d8d5e21a055148deda48ab09c74b).
* `gui_alt_color()` avoid to register twice the same color. [Commit](https://github.com/frang75/nappgui_src/commit/3e0bb15a8244d8d5e21a055148deda48ab09c74b).

### Improved

* NAppGUI build documentation. [Doc](https://nappgui.com/en/guide/build.html).

### Build system

* CMake install use `NAppGUIOptions.txt` for build info. [Commit](https://github.com/frang75/nappgui_src/commit/dcbdbcd38926450a7ffd259604e591190e77b377).
* MinGW desktop apps don't require a local `Application.manifest`. They reference the same file in `/prj/templates`. [Commit](https://github.com/frang75/nappgui_src/commit/ff6a60fab7333bb721c55e5000268107758813f4).
* New function `nap_link_inet(targetName)`. [Commit](https://github.com/frang75/nappgui_src/commit/241be10f0258ff2ecaf2087a3a033876aa4b58cd).
* New function `nap_link_opengl(targetName)`. [Commit](https://github.com/frang75/nappgui_src/commit/241be10f0258ff2ecaf2087a3a033876aa4b58cd).
* New CMake option `-DNAPPGUI_NO_CRTDBG=YES` to disable the CRT debugger in Windows. [Issue](https://github.com/frang75/nappgui_src/issues/152). [Commit](https://github.com/frang75/nappgui_src/commit/b65fc3194b22b77bab00ba079e25de96a4d3accc).

## v1.4.2 - Jun 30, 2024 (r5177)

### Added

* `osapp_argc()` and `osapp_argv()`. [Commit](https://github.com/frang75/nappgui_src/commit/10a8dbc659bc270ed6811ff92926d1f0b388818f).
* Improved font monospace support and metrics. [Doc](https://nappgui.com/en/draw2d/font.html#h5). [Commit](https://github.com/frang75/nappgui_src/commit/e3697de2eb0e83da8946bda33ce11fe8ea588618).
    * `font_ascent()`.
    * `font_descent()`.
    * `font_leading()`.
    * `font_is_monospace()`.
    * `font_installed_monospace()`.
* WebView support. [Doc](https://nappgui.com/en/gui/webview.html). [Issue](https://github.com/frang75/nappgui_src/issues/83). [Commit](https://github.com/frang75/nappgui_src/commit/586a6a156a222c5a30fa03e41efe782f08e898d2).
    * New public header `webview.h`.
    * `guicontrol_webview()`.
    * `layout_webview()`.
    * `layout_get_webview()`.
    * `cell_webview()`.
* `blib_setenv()` [Doc](https://nappgui.com/en/sewer/blib.html#f18). [Commit](https://github.com/frang75/nappgui_src/commit/d7e68115418498eea0f8f48cc6966bece5b731f6).

### Fixed

* WindowsXP TableView/ListBox select colors. [Commit](https://github.com/frang75/nappgui_src/commit/fd0983ff06cbea190a543e9f119e749c436b954d).
* macOS TableView/ListBox select colors. [Issue](https://github.com/frang75/nappgui_src/issues/115). [Commit](https://github.com/frang75/nappgui_src/commit/7485964f68e5647c5a31e267ce3a8d2b059ca031).
* WindowsXP flat buttons drawing. [Commit](https://github.com/frang75/nappgui_src/commit/adbb2db0f614db810a17f6c945a44134294efa60).
* macOS Snow Leopard focus ring. [Commit](https://github.com/frang75/nappgui_src/commit/0bd24f6dcb2135e8de763a8a98dd64dc7c98d6c6).
* Crash in ColorView demo. [Issue](https://github.com/frang75/nappgui_src/issues/131). [Commit](https://github.com/frang75/nappgui_src/commit/761ce9ab81a33f74f7591609f02508d5da2c1dc7).
* Crash in `str_repl()` on macOS.[Doc](https://nappgui.com/en/core/string.html#f13).
* GTK `window_OnClose()` doesn't hide the window when `FALSE` is returned. [Commit](https://github.com/frang75/nappgui_src/commit/a2dec614102697283d9a80cbd9e9e132fee17dae).

### Removed

* `guicontrol_enabled()` and `guicontrol_visible()` because unsafe. Use `cell_enabled()`, `cell_visible()`. [Commit](https://github.com/frang75/nappgui_src/commit/8b1fecce6a44adffc827c1fd55fbd86d72f71ad9).

### Improved

* `gui_text_t` properties in private API. [Commit](https://github.com/frang75/nappgui_src/commit/579766ab451eb445ce5013a93892261997137706).
* `str_splits()` adds a new `add_empty` parameter. [Issue](https://github.com/frang75/nappgui_src/issues/124). [Doc](https://nappgui.com/en/core/string.html#f52). [Commit](https://github.com/frang75/nappgui_src/commit/845c4c01ca282abbe6751ed51cb6a28b1860076f).

### Build system

* macOS Snow Leopard/Lion compiler warnings. [Commit](https://github.com/frang75/nappgui_src/commit/66a2305261121dacd7449d4f689ca18a14fc1dc0).
* Support for Ubuntu 24.04 LTS (gcc-13, clang-18).
* Support for MinGW. [Doc](https://nappgui.com/en/guide/win_mac_linux.html#h4). [Commit](https://github.com/frang75/nappgui_src/commit/5f638074231f028a5eb8a07c2f0d232edad408c6). [Issue](https://github.com/frang75/nappgui_src/issues/125). [Issue](https://github.com/frang75/nappgui_src/issues/48). [Issue](https://github.com/frang75/nappgui_src/issues/5). [Discussion](https://github.com/frang75/nappgui_src/discussions/111).
* Avoid warnings using modern C/C++ standards. [Issue](https://github.com/frang75/nappgui_src/issues/137). [Commit](https://github.com/frang75/nappgui_src/commit/86265ffe3c7c933d09b179d431d0025ec2985ddc).
* Avoid CMake warnings with latest version. [Issue](https://github.com/frang75/nappgui_src/issues/119). [Issue](https://github.com/frang75/nappgui_src/issues/118). [Commit](https://github.com/frang75/nappgui_src/commit/cda8a3fccf101ecae03a383fd481517518d70075).

## v1.4.1 - Apr 3, 2024 (r4993)

### Added

* `unicode_convers_nbytes_n()`. [Commit](https://github.com/frang75/nappgui_src/commit/9df21d8294237acb47b6c088a57e58f43ebdfbd8).
* `popup_get_text()`. [Commit](https://github.com/frang75/nappgui_src/commit/8177e951cdb5a0d9670e7a499491d209a8dfbc9c).
* `modifiers` field in `EvMouse`. [Commit](https://github.com/frang75/nappgui_src/commit/68a59be2fd922f0738daeba10fbfb82ed779a693).
* `tag` field in `EvMouse`. [Commit](https://github.com/frang75/nappgui_src/commit/711ea786b8d5dabede70180b57e2414fc8b3533c).
* `listbox_OnDown()`. [Commit](https://github.com/frang75/nappgui_src/commit/711ea786b8d5dabede70180b57e2414fc8b3533c).
* Overlay windows (flyout) [Issue](https://github.com/frang75/nappgui_src/issues/50). [Doc](https://nappgui.com/en/gui/window.html#h4). [Commit](https://github.com/frang75/nappgui_src/commit/ee5c8c8d76b3604151f5d4bbea2e2f405dbfc2ed).
    * `window_overlay()`.
    * `window_control_frame()` and `window_client_to_screen()` [Issue](https://github.com/frang75/nappgui_src/issues/103).
    * `gui_OnIdle()`.
* Dynamic layouts [Issue](https://github.com/frang75/nappgui_src/issues/74). [Doc](https://nappgui.com/en/gui/layout.html#h6).
    * `arrpt_insert_n()`.
    * `cell_empty()`.
    * `layout_panel_replace()` [Issue](https://github.com/frang75/nappgui_src/issues/18).
    * `guicontrol_tag()`.
    * `guicontrol_get_tag()`.
    * `layout_ncols()`.
    * `layout_nrows()`.
    * `layout_insert_col()`.
    * `layout_insert_row()`.
    * `layout_remove_col()`.
    * `layout_remove_row()`.
* `label_size_text()`. [Doc](https://nappgui.com/en/gui/label.html#f5). [Commit](https://github.com/frang75/nappgui_src/commit/e63bd8aaf157ad029e0174fcabc2987393d6885f).
* `window_focus_info`.

### Improved

* DrawBig demo [Doc](https://nappgui.com/en/howto/drawbig.html). [Commit](https://github.com/frang75/nappgui_src/commit/e63bd8aaf157ad029e0174fcabc2987393d6885f).

### Fixed

* macOS Sonoma OSView clipping. [Commit](https://github.com/frang75/nappgui_src/commit/ac038f90e555f8751e4dab1889e0448b47c900ae). [Doc](https://developer.apple.com/documentation/macos-release-notes/appkit-release-notes-for-macos-14#NSView).
* macOS Sonoma NSMenu check obsolete. [Doc](https://developer.apple.com/documentation/macos-release-notes/appkit-release-notes-for-macos-14#Menus). [Issue](https://github.com/frang75/nappgui_src/issues/96). [Commit](https://github.com/frang75/nappgui_src/commit/197c7db6c41b8bde7e01532d4943ee95d4e8ca7e).
* macOS Sonoma OSLabel clipping. [Commit](https://github.com/frang75/nappgui_src/commit/d7930efee0031f8b4269601fe767a695e5e9ff20).
* Windows XP THEME issue. [Commit](https://github.com/frang75/nappgui_src/commit/7f4d10bbd53a26c3e6719c859ab585bb53d6888f).
* `modifiers` field in `EvKey` issue. [Issue](https://github.com/frang75/nappgui_src/issues/95). [Commit](https://github.com/frang75/nappgui_src/commit/68a59be2fd922f0738daeba10fbfb82ed779a693).
* `listbox_color` issue in macOS and GTK+3. [Commit](https://github.com/frang75/nappgui_src/commit/5abe4d13e767ddd1145dfbe5c0cc2b9c0d7c26ab).
* macOS version adapts to Light/Dark/Accents colors at runtime. [Commit](https://github.com/frang75/nappgui_src/commit/46a3e4aa3dd920bd85d89b3387e3b2169b3a0b1e).
* Read/write memory streams `END_BIT` issue. [Commit](https://github.com/frang75/nappgui_src/commit/3a75a1e7bb261fe567f72e487696079ca8eae935).
* Missed unix implementation of `bfile_dir_work()`. [Commit](https://github.com/frang75/nappgui_src/commit/5b92d4fd6ca7ebabea180022de52e101bfb323b5).
* macOS `comwin_open_file()` issue with file types. [Issue](https://github.com/frang75/nappgui_src/issues/107). [Commit](https://github.com/frang75/nappgui_src/commit/32acdb539adeed859986cb6472c34c29a4b0ebd0).
* macOS `ekGUI_CURSOR_SIZENS` bitmap [Commit](https://github.com/frang75/nappgui_src/commit/5b247f67a1ac386ac75f2053c715010d9049f0e4).

### Build system

* Fix Multi-config install issue [Commit](https://github.com/frang75/nappgui_src/commit/5eb39e984bbebed023bc4846dc5e99e318ab89f8).
* Compiler warning in `dlib_proc`. [Commit](https://github.com/frang75/nappgui_src/commit/357960f16e80b9ac72d06c9fb10c9b17fcc4b520).
* GCC Warnings. [Commit](https://github.com/frang75/nappgui_src/commit/16bae6f9c0540e54282a30b1ead3bbf9604b0e7f).
* RaspPI ARM7. [Commit](https://github.com/frang75/nappgui_src/commit/28f86a97d9e82174babea15fb040d645ebf288a2).

## v1.4.0 - Dec 31, 2023 (r4772)

### Added

* String functions: `str_relpath()`, `str_crelpath()` and `str_splits()`.
* `guicontrol` base object [Doc](https://nappgui.com/en/gui/guicontrol.html).
* `layout_control()` and `cell_control()`.
* TableView freeze column [Doc](https://nappgui.com/en/gui/tableview.html#h5). `tableview_column_freeze()`.
* TableView row click event [Doc](https://nappgui.com/en/gui/tableview.html#h6). `tableview_OnRowClick()`, `EvTbRow` and `ekGUI_EVENT_TBL_ROWCLICK`.
* TableView force row height [Doc](https://nappgui.com/en/gui/tableview.html#h7). `tableview_header_height()` and `tableview_row_height()`.
* TableView column-by-column horizontal navigation [Doc](https://nappgui.com/en/gui/tableview.html#h4). `tableview_hkey_scroll()`.
* TableView focus row [Doc](https://nappgui.com/en/gui/tableview.html#h4). `tableview_focus_row()`, `tableview_get_focus_row()`.
* TableView hide scrollbars [Doc](https://nappgui.com/en/gui/tableview.html#h7). `tableview_scroll_visible()`, `view_scroll_visible()` and `view_scroll_size()`.
* TableView multiline headers [Doc](https://nappgui.com/en/gui/tableview.html#h5). `'\n'` in `tableview_header_title()`.
* TextView get full text: `textview_get_text()`.
* TextView select text: `textview_select()`.
* TextView scroll to caret: `textview_scroll_caret()`.
* TextView hide scrollbars: `textview_scroll_visible()`.
* TextView new events: `textview_OnFilter()`, `textview_OnFocus()`.
* TextView clipboard: `textview_copy()`, `textview_cut()`, `textview_paste()`.
* `edit_OnFilter()`: Number of characters inserted or deleted in caret position `EvText::len`.
* `edit_OnChange()`: If event returns `FALSE`, the focus remains in control.
* Edit focus detection: `edit_OnFocus()`.
* Edit select text: `edit_select()`.
* Edit clipboard: `edit_copy()`, `edit_cut()`, `edit_paste()`.
* Keyboard focus result: `gui_focus_t`, `window_focus()`, `window_get_focus()`, `view_OnResignFocus()` and `view_OnAcceptFocus()`.
* Non-cycle tabstops: `window_cycle_tabstop()`.
* Window hotkey support: `window_hotkey()`, `window_clear_hotkeys()` [Doc](https://nappgui.com/en/gui/window.html#h6).
* Window modal avoid hide when close: `ekWINDOW_MODAL_NOHIDE` [Doc](https://nappgui.com/en/gui/window.html#h3).
* View scrollbar event: `view_OnScroll()`, `gui_scroll_t`.
* View new constructor: `view_custom()`.
* View draw overlays: `view_OnOverlay()` [Doc](https://nappgui.com/en/gui/view.html#h3).
* Panel new constructor: `panel_custom()`.
* Button vertical padding: `button_vpadding()` and `button_get_height()`.
* Edit vertical padding: `edit_vpadding()`.
* `blib_getenv()` and `blib_end()`.
* Date functions: `blib_strftime()`, `date_pack()`, `date_ellapsed_seconds()`, `date_format()`, `date_is_valid()`, `date_weekday()`.
* `gui_info_window()`.

### Improved

* Tabstops [Doc](https://nappgui.com/en/gui/layout.html#h6).
* View border change color when focus (focus ring).
* Window keyboard focus [Doc](https://nappgui.com/en/gui/window.html#h4).
* Window default button [Doc](https://nappgui.com/en/gui/window.html#h5).
* `splitview_text()` and `splitview_view()` add a new tabstop parameter.
* Clang-format in all source code.

### Fixed

* Vulnerability in `str_split_trim()`.
* TableView scrollers always visible: [Issue](https://github.com/frang75/nappgui_src/issues/43).
* `edit_color()` issue.
* ListBox scrollbar adjustment.
* Support for full modal application where all windows are modal.
* Removed visible 64x64 artifact when ImageView is used in Windows.
* macOS Panel automatic scrolls when non-visible child control is TAB-focused.
* blib secure functions: `blib_strcpy()`, `blib_strncpy()` and `blib_strcat()`. [Issue](https://github.com/frang75/nappgui_src/issues/61).
* Issue Win32 Alt+Tab navigation with modal windows.
* macOS TableView drawing.
* GTK3 "dummy" control navigation with arrow keys.
* GTK3 lost focus when ALT+TAB navigation.
* GTK3 focus a control when NO tabstops in window.
* GTK3 issue in TextView editable.
* GTK3 get screen resolution.
* window_OnMoved crash on macOS.
* window_OnMoved GTK implementation.

### Removed

* `layout_next_tabstop()` and `layout_previous_tabstop()`.
* `textview_scroll_down()`. Use now `textview_scroll_caret()`.
* `date_DD_MM_YYYY_HH_MM_SS()` and `date_YYYY_MM_DD_HH_MM_SS()`. Use now `date_format()`.
* `date_month_en()` and `date_month_es()`. Use now `date_format()`.

### Build system

* `nrc` compiler builds from source. Deleted binary executables from repo. [Issue](https://github.com/frang75/nappgui_src/issues/44), [Issue](https://github.com/frang75/nappgui_src/issues/22).
* Support for `cmake --install`.
* Support for CMake `find_package()`.
* Support for CMake Ninja generator.
* Support for Clang in Linux.
* Headers in a single directory. [Issue](https://github.com/frang75/nappgui_src/issues/54).
* `NAppProject.cmake` module for help in NAppGUI-based applications.
   * `nap_project_desktop_app()`.
   * `nap_project_command_app()`.
   * `nap_project_library()`.
   * `nap_config_compiler()`.
   * `nap_target_c_standard()`.
   * `nap_target_cxx_standard()`.

## v1.3.1 - Sep 05, 2023 (r4181)

### Added

* Methods to move to next/previous tabstop. [Commit](https://github.com/frang75/nappgui_src/commit/22d30249fa6614f31a994d76d630295a8b334694), [Doc](https://nappgui.com/en/gui/layout.html#h6).
    * `layout_next_tabstop`
    * `layout_previous_tabstop`
    * `window_next_tabstop`
    * `window_previous_tabstop`

### Fixed

* `.def` files compatibles with BUSY build system. [Issue](https://github.com/frang75/nappgui_src/issues/4#issuecomment-1376431375), [Commit](https://github.com/frang75/nappgui_src/commit/34b3f2551c4b884e65270b0f35f50240a26e0935).
* Bug in `SplitView` with nested panels. [Issue](https://github.com/frang75/nappgui_src/issues/33), [Commit](https://github.com/frang75/nappgui_src/commit/dfaf85f801890e0dcd62f31836d87e3fc2267ff6).
* Bug in `LexicalScanner`. [Commit](https://github.com/frang75/nappgui_src/commit/57bf61c42f8617e5d73117c9d51b8890248f8921).
* macOS issue in empty-text checkboxes. [Commit](https://github.com/frang75/nappgui_src/commit/57bf61c42f8617e5d73117c9d51b8890248f8921).
* Json issues and improved documentation. [Commit](https://github.com/frang75/nappgui_src/commit/57bf61c42f8617e5d73117c9d51b8890248f8921), [Doc](https://nappgui.com/en/inet/json.html).
* macOS Lion edit focus issue. [Commit](https://github.com/frang75/nappgui_src/commit/22d30249fa6614f31a994d76d630295a8b334694).


## v1.3.0 - Dec 26, 2022 (r4146)

### Added

* New header `<blib.h>` [Doc](https://nappgui.com/en/sewer/blib.html).
* New header `<dlib.h>` [Doc](https://nappgui.com/en/osbs/dlib.html).
* Support for TableView [Doc](https://nappgui.com/en/gui/tableview.html).
* Compiler definitions for static/dynamic functions export/import
  * `_sewer_api`
  * `_osbs_api`
  * `_core_api`
  * `_geom2d_api`
  * `_draw2d_api`
  * `_osgui_api`
  * `_gui_api`
  * `_osapp_api`
  * `_inet_api`

### Improved

* Full review of ANSI C90
* New .pdf ebook edition

### Build system

* Support for generate dynamic libraries `dynamicLib()`. [Doc](https://nappgui.com/en/guide/build.html#h2).
* Possibility to choose the standard C/C++ per project. [Doc](https://nappgui.com/en/guide/newprj.html#h4).
* `staticLib()` adds libName parameter.
* `commandLib()` adds appName parameter.
* `dynamicLib()` new build command.
* Support for multiple targets from same source folder.
* `generateSolution() `should be added at the end of src/CMakeLists.txt


## v1.2.4 - Dec 26, 2022 (r3888)

### Fixed

* Fix Right-Shift tabstop in Windows.
* GTK+3 issue in Wayland (forced X11).


## v1.2.3 - Jun 5, 2022 (r3778)

### Added
* Linux ARM64 build support.
* Build support for "AppleClang" compiler ID.

### Fixed

* TextView rich text working on macOS
* Solved compile warnings with macOS SDK 12.0


## v1.2.2 - Apr 30, 2022 (r3744)

### Added

* GCC11 Ubuntu 22.04 support.

### Fixed

* GTK3 issues in older versions (Ubuntu 12, 14, 16).
* Proc deadlock in Win32 `bproc_read_close`.


## v1.2.1 - Apr 9, 2022 (r3657)

### Added

* `buffer_const()`
* `buffer_with_data()`
* `heap_leaks()`
* `heap_stats()`
* `bfile_pos()`
* `bfile_seek()`
* `layout_dbind_update()`
* `evbind_modify()`
* `evbind_object()`
* `r2d_centerf()`
* VisualStudio 2022 support.
* Xcode 13 macOS Monterey support.

### Improved

* Containers 'const' treatment (Arrays, Sets).
* Linux Gtk3/Curl/Pthread package dependencies management.
* GUI data binding implementation and docs: [Doc](https://nappgui.com/en/gui/gbind.html).

### Fixed

* GIF animations in GTK/Linux.


## v1.2.0 - Oct 16, 2021 (r3382)

* First Open Source release.
