/*
 * NAppGUI Cross-platform C SDK
 * 2015-2026 Francisco Garcia Collado
 * MIT Licence
 * https://www.nappgui.com/en/legal/license.html
 *
 * File: warn.hxx
 *
 */

/* This header will restore ALL warnings from 'nowarn.hxx' */
/* USE ONLY FOR THIRD PARTY HEADERS, NOT FOR PROJECT ONES */
/* #include "nowarn.hxx"    Disable all warnings */
/* #include <gdiplus.h>     Include third party header */
/* #include "warn.hxx"      Restore all warnings */

#if defined(_MSC_VER)
#pragma pop_macro("Set")
#pragma warning(pop)
#undef _CRT_SECURE_NO_WARNINGS

#elif defined(__clang__)
#pragma clang diagnostic pop

#elif defined(__GNUC__)
#if (__GNUC__ > 4 || (__GNUC__ == 4 && __GNUC_MINOR__ >= 6))
#pragma GCC diagnostic pop
#else
#pragma GCC diagnostic warning "-Wall"
#pragma GCC diagnostic warning "-Wswitch-enum"
#pragma GCC diagnostic warning "-Wswitch-default"
#endif

#endif
