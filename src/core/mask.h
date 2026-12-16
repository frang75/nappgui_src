/*
 * NAppGUI Cross-platform C SDK
 * 2015-2026 Francisco Garcia Collado
 * MIT Licence
 * https://www.nappgui.com/en/legal/license.html
 *
 * File: mask.h
 * https://www.nappgui.com/en/core/mask.html
 *
 */

/* Edit masks */

#include "core.hxx"

__EXTERN_C

_core_api Mask *mask_picture(const char_t *picture, const uint32_t hole);

_core_api Mask *mask_number(const char_t *picture);

_core_api Mask *mask_copy(const Mask *mask);

_core_api void mask_destroy(Mask **mask);

_core_api void mask_editable(const Mask *mask, const char_t *text, char_t *dest, const uint32_t size);

_core_api uint32_t mask_filter(const Mask *mask, const char_t *text, const uint32_t cpos, const uint32_t ndel, const uint32_t nins, const bool_t back, char_t *dest, const uint32_t size);

_core_api bool_t mask_format(const Mask *mask, const char_t *text, char_t *dest, const uint32_t size);

_core_api bool_t mask_is_number(const Mask *mask);

_core_api bool_t mask_number_value(const Mask *mask, const char_t *text, real64_t *value);

_core_api bool_t mask_number_format(const Mask *mask, const real64_t value, char_t *dest, const uint32_t size);

__END_C
