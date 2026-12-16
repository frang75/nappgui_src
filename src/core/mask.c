/*
 * NAppGUI Cross-platform C SDK
 * 2015-2026 Francisco Garcia Collado
 * MIT Licence
 * https://www.nappgui.com/en/legal/license.html
 *
 * File: mask.c
 *
 */

/* Edit masks */

#include "mask.h"
#include "arrst.h"
#include "heap.h"
#include "strings.h"
#include <sewer/bmath.h>
#include <sewer/bstd.h>
#include <sewer/cassert.h>
#include <sewer/unicode.h>

typedef enum _mtype_t
{
    ekMTYPE_PICTURE,
    ekMTYPE_NUMBER
} mtype_t;

typedef enum _mfunc_t
{
    ekMFUNC_UPPER = 1,
    ekMFUNC_EURO = 2,
    ekMFUNC_ZERO = 4,
    ekMFUNC_PAREN = 8,
    ekMFUNC_CREDIT = 16,
    ekMFUNC_DEBIT = 32,
    ekMFUNC_UNSIGNED = 64
} mfunc_t;

typedef enum _mslot_t
{
    ekMSLOT_LITERAL,
    ekMSLOT_DIGIT,
    ekMSLOT_DIGSIGN,
    ekMSLOT_ALPHA,
    ekMSLOT_ALNUM,
    ekMSLOT_ANY,
    ekMSLOT_UPPER,
    ekMSLOT_NDIGIT,
    ekMSLOT_NCOMMA,
    ekMSLOT_NPOINT
} mslot_t;

typedef struct _mchar_t MChar;

struct _mchar_t
{
    uint32_t code;
    bool_t literal;
    mslot_t slot;
};

DeclSt(MChar);

struct _mask_t
{
    uint32_t num_instances;
    mtype_t type;
    uint32_t funcs;
    uint32_t hole;
    uint32_t fill;
    uint32_t first;
    uint32_t last;
    uint32_t point;
    uint32_t int_digits;
    uint32_t dec_digits;
    ArrSt(MChar) *chars;
};

/*---------------------------------------------------------------------------*/

static const uint32_t i_PICTURE_FUNCS = ekMFUNC_UPPER;
static const uint32_t i_NUMBER_FUNCS = ekMFUNC_EURO | ekMFUNC_ZERO | ekMFUNC_PAREN | ekMFUNC_CREDIT | ekMFUNC_DEBIT | ekMFUNC_UNSIGNED;
static const uint32_t i_NUMBER_EXTRA = 3;
static const uint32_t i_NUMBER_SIZE = 512;

/*---------------------------------------------------------------------------*/

static uint32_t i_func(const uint32_t code)
{
    uint32_t ucode = unicode_toupper(code);
    switch (ucode)
    {
    case '!':
        return ekMFUNC_UPPER;
    case 'E':
        return ekMFUNC_EURO;
    case 'Z':
        return ekMFUNC_ZERO;
    case '(':
        return ekMFUNC_PAREN;
    case 'C':
        return ekMFUNC_CREDIT;
    case 'X':
        return ekMFUNC_DEBIT;
    case 'U':
        return ekMFUNC_UNSIGNED;
    default:
        return 0;
    }
}

/*---------------------------------------------------------------------------*/

static const char_t *i_parse_funcs(const char_t *picture, const uint32_t allowed, uint32_t *funcs)
{
    const char_t *it = picture;
    uint32_t code = unicode_to_u32(it, ekUTF8);
    cassert_no_null(funcs);
    *funcs = 0;
    if (code == '@')
    {
        it = unicode_next(it, ekUTF8);
        code = unicode_to_u32(it, ekUTF8);
        while (code != ' ' && code != 0)
        {
            uint32_t func = i_func(code);
            cassert(func != 0);
            cassert_unref((func & allowed) == func, allowed);
            *funcs |= func;
            it = unicode_next(it, ekUTF8);
            code = unicode_to_u32(it, ekUTF8);
        }

        cassert(code == ' ');
        cassert(*funcs != 0);
        it = unicode_next(it, ekUTF8);
    }

    return it;
}

/*---------------------------------------------------------------------------*/

static ArrSt(MChar) *i_parse_chars(const char_t *str)
{
    ArrSt(MChar) *chars = arrst_create(MChar);
    const char_t *it = str;
    uint32_t code = unicode_to_u32(it, ekUTF8);
    while (code != 0)
    {
        MChar *mchar = arrst_new(chars, MChar);
        mchar->literal = FALSE;
        mchar->slot = ekMSLOT_LITERAL;
        if (code == '\\')
        {
            it = unicode_next(it, ekUTF8);
            code = unicode_to_u32(it, ekUTF8);
            cassert(code != 0);
            mchar->literal = TRUE;
        }

        mchar->code = code;
        it = unicode_next(it, ekUTF8);
        code = unicode_to_u32(it, ekUTF8);
    }

    cassert(arrst_size(chars, MChar) > 0);
    return chars;
}

/*---------------------------------------------------------------------------*/

static mslot_t i_picture_slot(const MChar *mchar)
{
    cassert_no_null(mchar);
    if (mchar->literal == TRUE)
        return ekMSLOT_LITERAL;

    switch (mchar->code)
    {
    case '9':
        return ekMSLOT_DIGIT;
    case '#':
        return ekMSLOT_DIGSIGN;
    case 'A':
        return ekMSLOT_ALPHA;
    case 'N':
        return ekMSLOT_ALNUM;
    case 'X':
        return ekMSLOT_ANY;
    case '!':
        return ekMSLOT_UPPER;
    default:
        return ekMSLOT_LITERAL;
    }
}

/*---------------------------------------------------------------------------*/

static mslot_t i_number_slot(const MChar *mchar)
{
    cassert_no_null(mchar);
    if (mchar->literal == TRUE)
        return ekMSLOT_LITERAL;

    switch (mchar->code)
    {
    case '9':
    case '#':
    case '$':
    case '*':
        return ekMSLOT_NDIGIT;
    case ',':
        return ekMSLOT_NCOMMA;
    case '.':
        return ekMSLOT_NPOINT;
    default:
        return ekMSLOT_LITERAL;
    }
}

/*---------------------------------------------------------------------------*/

static Mask *i_create(const mtype_t type, const uint32_t funcs, const uint32_t hole, ArrSt(MChar) **chars)
{
    Mask *mask = heap_new0(Mask);
    cassert_no_null(chars);
    mask->num_instances = 1;
    mask->type = type;
    mask->funcs = funcs;
    mask->hole = hole;
    mask->fill = ' ';
    mask->point = UINT32_MAX;
    mask->chars = *chars;
    *chars = NULL;
    return mask;
}

/*---------------------------------------------------------------------------*/

Mask *mask_picture(const char_t *picture, const uint32_t hole)
{
    uint32_t funcs = 0;
    const char_t *tmpl = i_parse_funcs(picture, i_PICTURE_FUNCS, &funcs);
    ArrSt(MChar) *chars = i_parse_chars(tmpl);
    cassert(hole != 0);
    cassert(unicode_valid(hole) == TRUE);
    cassert(unicode_isalnum(hole) == FALSE);
    arrst_foreach(mchar, chars, MChar)
        mchar->slot = i_picture_slot(mchar);
        cassert(mchar->slot != ekMSLOT_LITERAL || mchar->code != hole);
    arrst_end()
    return i_create(ekMTYPE_PICTURE, funcs, hole, &chars);
}

/*---------------------------------------------------------------------------*/

static void i_number_layout(Mask *mask)
{
    uint32_t n = arrst_size(mask->chars, MChar);
    uint32_t i;
    mask->first = UINT32_MAX;
    for (i = 0; i < n; ++i)
    {
        MChar *mchar = arrst_get(mask->chars, i, MChar);
        mchar->slot = i_number_slot(mchar);
        if (mchar->slot != ekMSLOT_LITERAL)
        {
            if (mask->first == UINT32_MAX)
                mask->first = i;
            mask->last = i;
        }

        if (mask->fill == ' ' && mchar->slot == ekMSLOT_NDIGIT && (mchar->code == '$' || mchar->code == '*'))
            mask->fill = mchar->code;
    }

    cassert(mask->first != UINT32_MAX);
    for (i = mask->first; i <= mask->last; ++i)
    {
        const MChar *mchar = arrst_get_const(mask->chars, i, MChar);
        switch (mchar->slot)
        {
        case ekMSLOT_NDIGIT:
            if (mask->point == UINT32_MAX)
                mask->int_digits += 1;
            else
                mask->dec_digits += 1;
            break;
        case ekMSLOT_NCOMMA:
            cassert(mask->point == UINT32_MAX);
            break;
        case ekMSLOT_NPOINT:
            cassert(mask->point == UINT32_MAX);
            mask->point = i;
            break;
        case ekMSLOT_LITERAL:
        case ekMSLOT_DIGIT:
        case ekMSLOT_DIGSIGN:
        case ekMSLOT_ALPHA:
        case ekMSLOT_ALNUM:
        case ekMSLOT_ANY:
        case ekMSLOT_UPPER:
        default:
            cassert_default(mchar->slot);
        }
    }

    cassert(mask->int_digits + mask->dec_digits > 0);
}

/*---------------------------------------------------------------------------*/

Mask *mask_number(const char_t *picture)
{
    uint32_t funcs = 0;
    const char_t *tmpl = i_parse_funcs(picture, i_NUMBER_FUNCS, &funcs);
    ArrSt(MChar) *chars = NULL;
    Mask *mask = NULL;
    cassert((funcs & ekMFUNC_PAREN) == 0 || (funcs & ekMFUNC_DEBIT) == 0);
    cassert((funcs & ekMFUNC_UNSIGNED) == 0 || (funcs & (ekMFUNC_PAREN | ekMFUNC_DEBIT)) == 0);
    chars = i_parse_chars(tmpl);
    mask = i_create(ekMTYPE_NUMBER, funcs, 0, &chars);
    i_number_layout(mask);
    return mask;
}

/*---------------------------------------------------------------------------*/

Mask *mask_copy(const Mask *mask)
{
    cassert_no_null(mask);
    cast(mask, Mask)->num_instances += 1;
    return cast(mask, Mask);
}

/*---------------------------------------------------------------------------*/

void mask_destroy(Mask **mask)
{
    cassert_no_null(mask);
    cassert_no_null(*mask);
    if ((*mask)->num_instances == 1)
    {
        (*mask)->num_instances = 0;
        arrst_destroy(&(*mask)->chars, NULL, MChar);
        heap_delete(mask, Mask);
    }
    else
    {
        cassert((*mask)->num_instances > 0);
        (*mask)->num_instances -= 1;
        *mask = NULL;
    }
}

/*---------------------------------------------------------------------------*/

static uint32_t *i_decode(const char_t *str, uint32_t *n)
{
    uint32_t len = unicode_nchars(str, ekUTF8);
    uint32_t *codes = heap_new_n(len + 1, uint32_t);
    const char_t *it = str;
    uint32_t i;
    cassert_no_null(n);
    for (i = 0; i < len; ++i)
    {
        codes[i] = unicode_to_u32(it, ekUTF8);
        it = unicode_next(it, ekUTF8);
    }

    codes[len] = 0;
    *n = len;
    return codes;
}

/*---------------------------------------------------------------------------*/

static void i_encode(const uint32_t *codes, const uint32_t n, char_t *dest, const uint32_t size)
{
    uint32_t offset = 0;
    uint32_t i;
    cassert_no_null(codes);
    cassert_no_null(dest);
    cassert(size > 0);
    for (i = 0; i < n; ++i)
    {
        char_t utf8[8];
        uint32_t nb = unicode_to_char(codes[i], utf8, ekUTF8);
        uint32_t j;
        if (offset + nb >= size)
            break;
        for (j = 0; j < nb; ++j)
            dest[offset + j] = utf8[j];
        offset += nb;
    }

    dest[offset] = 0;
}

/*---------------------------------------------------------------------------*/

static bool_t i_is_digit(const uint32_t code)
{
    return (bool_t)(code >= '0' && code <= '9');
}

/*---------------------------------------------------------------------------*/

static uint32_t i_accept(const Mask *mask, const mslot_t slot, const uint32_t code)
{
    uint32_t res = 0;
    cassert_no_null(mask);
    if (code == mask->hole)
        return 0;

    switch (slot)
    {
    case ekMSLOT_DIGIT:
        if (i_is_digit(code) == TRUE)
            res = code;
        break;
    case ekMSLOT_DIGSIGN:
        if (i_is_digit(code) == TRUE || code == '+' || code == '-' || code == ' ')
            res = code;
        break;
    case ekMSLOT_ALPHA:
        if (unicode_isalpha(code) == TRUE)
            res = code;
        break;
    case ekMSLOT_ALNUM:
        if (unicode_isalpha(code) == TRUE || i_is_digit(code) == TRUE)
            res = code;
        break;
    case ekMSLOT_ANY:
        res = code;
        break;
    case ekMSLOT_UPPER:
        res = unicode_toupper(code);
        break;
    case ekMSLOT_LITERAL:
    case ekMSLOT_NDIGIT:
    case ekMSLOT_NCOMMA:
    case ekMSLOT_NPOINT:
    default:
        cassert_default(slot);
    }

    if (res != 0 && (mask->funcs & ekMFUNC_UPPER) != 0)
        res = unicode_toupper(res);

    return res;
}

/*---------------------------------------------------------------------------*/

static void i_template(const Mask *mask, uint32_t *codes)
{
    cassert_no_null(mask);
    cassert_no_null(codes);
    arrst_foreach_const(mchar, mask->chars, MChar)
        if (mchar->slot == ekMSLOT_LITERAL)
            codes[mchar_i] = mchar->code;
        else
            codes[mchar_i] = mask->hole;
    arrst_end()
}

/*---------------------------------------------------------------------------*/

static bool_t i_picture_format(const Mask *mask, const uint32_t *text, const uint32_t m, uint32_t *codes)
{
    uint32_t j = 0;
    cassert_no_null(mask);
    cassert_no_null(text);
    cassert_no_null(codes);
    arrst_foreach_const(mchar, mask->chars, MChar)
        if (mchar->slot == ekMSLOT_LITERAL)
        {
            if (j < m && text[j] == mchar->code)
                j += 1;
            codes[mchar_i] = mchar->code;
        }
        else if (j < m)
        {
            if (text[j] == mask->hole && mchar->slot == ekMSLOT_DIGSIGN)
            {
                codes[mchar_i] = mask->hole;
            }
            else
            {
                uint32_t code = i_accept(mask, mchar->slot, text[j]);
                if (code == 0)
                    return FALSE;
                codes[mchar_i] = code;
            }

            j += 1;
        }
        else if (mchar->slot == ekMSLOT_DIGSIGN)
        {
            codes[mchar_i] = mask->hole;
        }
        else
        {
            return FALSE;
        }
    arrst_end()

    return (bool_t)(j == m);
}

/*---------------------------------------------------------------------------*/

static uint32_t i_place(const Mask *mask, uint32_t *codes, const uint32_t pos, const uint32_t code)
{
    uint32_t n = arrst_size(mask->chars, MChar);
    uint32_t i;
    for (i = pos; i < n; ++i)
    {
        const MChar *mchar = arrst_get_const(mask->chars, i, MChar);
        if (mchar->slot == ekMSLOT_LITERAL)
        {
            if (mchar->code == code)
                return i + 1;
        }
        else if (code == mask->hole)
        {
            codes[i] = mask->hole;
            return i + 1;
        }
        else
        {
            uint32_t acc = i_accept(mask, mchar->slot, code);
            if (acc == 0)
                return pos;
            codes[i] = acc;
            return i + 1;
        }
    }

    return pos;
}

/*---------------------------------------------------------------------------*/

static uint32_t i_old_code(const uint32_t *text, const uint32_t cpos, const uint32_t pos)
{
    cassert_no_null(text);
    cassert(pos != cpos);
    if (pos < cpos)
        return text[pos];
    return text[pos - 1];
}

/*---------------------------------------------------------------------------*/

static bool_t i_shift_delete(const Mask *mask, const uint32_t *text, const uint32_t m, const uint32_t cpos, const bool_t back, uint32_t *codes, uint32_t *ncpos)
{
    uint32_t n = arrst_size(mask->chars, MChar);
    const MChar *mchars = arrst_all_const(mask->chars, MChar);
    uint32_t k = cpos;
    uint32_t j = 0;
    uint32_t i;
    cassert_no_null(ncpos);
    cassert_unref(m + 1 == n, m);
    cassert(cpos < n);
    *ncpos = cpos;
    if (mchars[cpos].slot == ekMSLOT_LITERAL)
    {
        if (back == TRUE)
        {
            while (k > 0 && mchars[k - 1].slot == ekMSLOT_LITERAL)
                k -= 1;

            if (k == 0)
                return FALSE;

            k -= 1;
            *ncpos = k;
        }
        else
        {
            k = cpos + 1;
            while (k < n && mchars[k].slot == ekMSLOT_LITERAL)
                k += 1;

            if (k == n)
                return FALSE;
        }
    }

    i_template(mask, codes);
    for (i = 0; i < k; ++i)
    {
        if (mchars[i].slot != ekMSLOT_LITERAL)
        {
            uint32_t code = i_old_code(text, cpos, i);
            if (code != mask->hole)
            {
                code = i_accept(mask, mchars[i].slot, code);
                if (code == 0)
                    return FALSE;
            }

            codes[i] = code;
        }
    }

    j = k;
    for (i = k + 1; i < n; ++i)
    {
        if (mchars[i].slot != ekMSLOT_LITERAL)
        {
            uint32_t code = i_old_code(text, cpos, i);
            while (mchars[j].slot == ekMSLOT_LITERAL)
                j += 1;

            if (code != mask->hole)
            {
                code = i_accept(mask, mchars[j].slot, code);
                if (code == 0)
                    return FALSE;
            }

            codes[j] = code;
            j += 1;
        }
    }

    return TRUE;
}

/*---------------------------------------------------------------------------*/

static uint32_t i_picture_filter(const Mask *mask, const uint32_t *text, const uint32_t m, const uint32_t cpos, uint32_t *codes)
{
    uint32_t n = arrst_size(mask->chars, MChar);
    uint32_t tail = 0;
    uint32_t start = 0;
    uint32_t pos = 0;
    uint32_t i;
    cassert(cpos <= m);
    tail = m - cpos;
    if (tail > n)
        tail = n;

    start = n - tail;
    i_template(mask, codes);

    for (i = 0; i < cpos; ++i)
        pos = i_place(mask, codes, pos, text[i]);

    for (i = start; i < n; ++i)
    {
        const MChar *mchar = arrst_get_const(mask->chars, i, MChar);
        if (i >= pos && mchar->slot != ekMSLOT_LITERAL)
        {
            uint32_t code = text[m - tail + i - start];
            if (code != mask->hole)
                code = i_accept(mask, mchar->slot, code);

            if (code == 0)
                codes[i] = mask->hole;
            else
                codes[i] = code;
        }
    }

    if (m > n)
    {
        while (pos < n)
        {
            const MChar *mchar = arrst_get_const(mask->chars, pos, MChar);
            if (mchar->slot != ekMSLOT_LITERAL)
                break;
            pos += 1;
        }
    }

    return pos;
}

/*---------------------------------------------------------------------------*/

static uint32_t i_decsep(const Mask *mask)
{
    cassert_no_null(mask);
    if ((mask->funcs & ekMFUNC_EURO) != 0)
        return ',';
    return '.';
}

/*---------------------------------------------------------------------------*/

static uint32_t i_thsep(const Mask *mask)
{
    cassert_no_null(mask);
    if ((mask->funcs & ekMFUNC_EURO) != 0)
        return '.';
    return ',';
}

/*---------------------------------------------------------------------------*/

static uint32_t i_round(const Mask *mask, const real64_t value, char_t *digits, const uint32_t size)
{
    uint32_t i = 0;
    cassert_no_null(mask);
    bstd_sprintf(digits, size, "%.*f", (int)mask->dec_digits, value);
    while (digits[i] != 0 && digits[i] != '.')
        i += 1;
    return i;
}

/*---------------------------------------------------------------------------*/

static void i_overflow(uint32_t *codes, const uint32_t n)
{
    uint32_t i;
    for (i = 0; i < n; ++i)
        codes[i] = '*';
}

/*---------------------------------------------------------------------------*/

static void i_insert(uint32_t *codes, uint32_t *len, const uint32_t pos, const uint32_t code)
{
    uint32_t i;
    cassert_no_null(codes);
    cassert_no_null(len);
    cassert(pos <= *len);
    for (i = *len; i > pos; --i)
        codes[i] = codes[i - 1];
    codes[pos] = code;
    *len += 1;
}

/*---------------------------------------------------------------------------*/

static void i_sign(const Mask *mask, uint32_t *codes, uint32_t *len, uint32_t *msd, const uint32_t code)
{
    cassert_no_null(mask);
    cassert_no_null(msd);
    if (*msd > mask->first)
    {
        *msd -= 1;
        codes[*msd] = code;
    }
    else
    {
        i_insert(codes, len, mask->first, code);
    }
}

/*---------------------------------------------------------------------------*/

static bool_t i_number_format(const Mask *mask, const real64_t value, uint32_t *codes, uint32_t *len)
{
    char_t digits[512];
    uint32_t n = arrst_size(mask->chars, MChar);
    real64_t abs = bmath_absd(value);
    uint32_t intlen = i_round(mask, abs, digits, sizeof(digits));
    const char_t *decstr = digits + intlen;
    bool_t zero = TRUE;
    bool_t neg = FALSE;
    uint32_t msd = 0;
    uint32_t lead = 0;
    uint32_t k = 0;
    uint32_t i;
    cassert_no_null(len);

    for (i = 0; digits[i] != 0; ++i)
    {
        if (digits[i] != '0' && digits[i] != '.')
            zero = FALSE;
    }

    if (value < 0 && zero == FALSE)
        neg = TRUE;

    if (*decstr == '.')
        decstr += 1;

    if (intlen == 1 && digits[0] == '0' && mask->int_digits == 0)
        intlen = 0;

    *len = n;

    if (intlen > mask->int_digits)
    {
        i_overflow(codes, n);
        return FALSE;
    }

    if (neg == TRUE && (mask->funcs & ekMFUNC_UNSIGNED) != 0)
    {
        i_overflow(codes, n);
        return FALSE;
    }

    if (zero == TRUE && (mask->funcs & ekMFUNC_ZERO) != 0)
    {
        *len = 0;
        return TRUE;
    }

    for (i = 0; i < n; ++i)
    {
        const MChar *mchar = arrst_get_const(mask->chars, i, MChar);
        if (mchar->slot == ekMSLOT_LITERAL)
            codes[i] = mchar->code;
        else
            codes[i] = 0;
    }

    if (mask->point != UINT32_MAX)
    {
        codes[mask->point] = i_decsep(mask);
        for (i = mask->point + 1; i <= mask->last; ++i)
        {
            codes[i] = (uint32_t)*decstr;
            decstr += 1;
        }

        msd = mask->point;
    }
    else
    {
        msd = mask->last + 1;
    }

    k = intlen;
    for (i = msd; i > mask->first; --i)
    {
        const MChar *mchar = arrst_get_const(mask->chars, i - 1, MChar);
        if (k > 0)
        {
            if (mchar->slot == ekMSLOT_NDIGIT)
            {
                k -= 1;
                codes[i - 1] = (uint32_t)digits[k];
                msd = i - 1;
            }
            else
            {
                codes[i - 1] = i_thsep(mask);
            }
        }
    }

    if (neg == TRUE && (mask->funcs & ekMFUNC_PAREN) != 0)
    {
        i_insert(codes, len, mask->last + 1, ')');
        i_sign(mask, codes, len, &msd, '(');
    }
    else if (neg == TRUE && (mask->funcs & ekMFUNC_DEBIT) == 0)
    {
        i_sign(mask, codes, len, &msd, '-');
    }

    lead = msd - mask->first;
    if (mask->fill != ' ')
    {
        for (i = mask->first; i < msd; ++i)
            codes[i] = mask->fill;
        lead = 0;
    }

    if (neg == FALSE && zero == FALSE && (mask->funcs & ekMFUNC_CREDIT) != 0)
    {
        i_insert(codes, len, *len, ' ');
        i_insert(codes, len, *len, 'C');
        i_insert(codes, len, *len, 'R');
    }
    else if (neg == TRUE && (mask->funcs & ekMFUNC_DEBIT) != 0)
    {
        i_insert(codes, len, *len, ' ');
        i_insert(codes, len, *len, 'D');
        i_insert(codes, len, *len, 'B');
    }

    if (lead > 0)
    {
        for (i = mask->first; i + lead < *len; ++i)
            codes[i] = codes[i + lead];
        *len -= lead;
    }

    return TRUE;
}

/*---------------------------------------------------------------------------*/

static bool_t i_ends_with(const uint32_t *text, const uint32_t b, const uint32_t e, const uint32_t *str, const uint32_t n)
{
    uint32_t i;
    if (n == 0 || e - b < n)
        return FALSE;

    for (i = 0; i < n; ++i)
    {
        if (text[e - n + i] != str[i])
            return FALSE;
    }

    return TRUE;
}

/*---------------------------------------------------------------------------*/

static bool_t i_starts_with(const uint32_t *text, const uint32_t b, const uint32_t e, const uint32_t *str, const uint32_t n)
{
    uint32_t i;
    if (n == 0 || e - b < n)
        return FALSE;

    for (i = 0; i < n; ++i)
    {
        if (text[b + i] != str[i])
            return FALSE;
    }

    return TRUE;
}

/*---------------------------------------------------------------------------*/

static void i_trim(const uint32_t *text, uint32_t *b, uint32_t *e)
{
    while (*b < *e && text[*b] == ' ')
        *b += 1;
    while (*e > *b && text[*e - 1] == ' ')
        *e -= 1;
}

/*---------------------------------------------------------------------------*/

static uint32_t i_literal(const Mask *mask, const uint32_t from, const uint32_t to, uint32_t *str)
{
    uint32_t b = from;
    uint32_t e = to;
    uint32_t n = 0;
    uint32_t i;
    while (b < e && arrst_get_const(mask->chars, b, MChar)->code == ' ')
        b += 1;
    while (e > b && arrst_get_const(mask->chars, e - 1, MChar)->code == ' ')
        e -= 1;
    for (i = b; i < e; ++i)
    {
        str[n] = arrst_get_const(mask->chars, i, MChar)->code;
        n += 1;
    }

    return n;
}

/*---------------------------------------------------------------------------*/

static bool_t i_number_read(const Mask *mask, const uint32_t *text, const uint32_t m, char_t *dest, const uint32_t size)
{
    uint32_t n = arrst_size(mask->chars, MChar);
    uint32_t *affix = heap_new_n(n + 1, uint32_t);
    uint32_t decsep = i_decsep(mask);
    uint32_t thsep = i_thsep(mask);
    uint32_t b = 0;
    uint32_t e = m;
    uint32_t len = 0;
    uint32_t nint = 0;
    uint32_t ndec = 0;
    uint32_t pos = 0;
    bool_t neg = FALSE;
    bool_t seen = FALSE;
    bool_t ok = TRUE;
    uint32_t i;
    cassert_no_null(dest);
    cassert(size > 2);

    i_trim(text, &b, &e);
    if ((mask->funcs & ekMFUNC_DEBIT) != 0 && e - b >= 2 && text[e - 2] == 'D' && text[e - 1] == 'B')
    {
        neg = TRUE;
        e -= 2;
        i_trim(text, &b, &e);
    }
    else if ((mask->funcs & ekMFUNC_CREDIT) != 0 && e - b >= 2 && text[e - 2] == 'C' && text[e - 1] == 'R')
    {
        e -= 2;
        i_trim(text, &b, &e);
    }

    len = i_literal(mask, mask->last + 1, n, affix);
    if (i_ends_with(text, b, e, affix, len) == TRUE)
    {
        e -= len;
        i_trim(text, &b, &e);
    }

    len = i_literal(mask, 0, mask->first, affix);
    if (i_starts_with(text, b, e, affix, len) == TRUE)
    {
        b += len;
        i_trim(text, &b, &e);
    }

    heap_delete_n(&affix, n + 1, uint32_t);

    while (b < e && (text[b] == ' ' || (text[b] == mask->fill && mask->fill != ' ')))
        b += 1;

    if (b < e && text[b] == '-')
    {
        neg = TRUE;
        b += 1;
    }
    else if (b < e && text[b] == '(')
    {
        if (text[e - 1] != ')')
            return FALSE;
        neg = TRUE;
        b += 1;
        e -= 1;
    }

    if (neg == TRUE && (mask->funcs & ekMFUNC_UNSIGNED) != 0)
        return FALSE;

    dest[pos] = '-';
    if (neg == TRUE)
        pos += 1;

    for (i = b; i < e && ok == TRUE; ++i)
    {
        uint32_t code = text[i];
        if (i_is_digit(code) == TRUE)
        {
            if (pos + 2 >= size)
            {
                ok = FALSE;
            }
            else
            {
                if (seen == TRUE)
                    ndec += 1;
                else
                    nint += 1;
                dest[pos] = (char_t)code;
                pos += 1;
            }
        }
        else if (code == decsep && seen == FALSE && mask->dec_digits > 0)
        {
            seen = TRUE;
            dest[pos] = '.';
            pos += 1;
        }
        else if (code != thsep || seen == TRUE || nint == 0)
        {
            ok = FALSE;
        }
    }

    dest[pos] = 0;
    if (nint + ndec == 0)
        ok = FALSE;

    return ok;
}

/*---------------------------------------------------------------------------*/

static bool_t i_number_value(const Mask *mask, const uint32_t *text, const uint32_t m, real64_t *value)
{
    char_t num[512];
    bool_t ok = i_number_read(mask, text, m, num, sizeof(num));
    cassert_no_null(value);
    if (ok == TRUE)
    {
        bool_t error = FALSE;
        real64_t v = str_to_r64(num, &error);
        if (error == FALSE)
        {
            char_t digits[512];
            i_round(mask, v, digits, sizeof(digits));
            *value = str_to_r64(digits, NULL);
        }
        else
        {
            ok = FALSE;
        }
    }

    return ok;
}

/*---------------------------------------------------------------------------*/

static bool_t i_number_valid(const Mask *mask, const uint32_t *codes, const uint32_t n)
{
    uint32_t decsep = i_decsep(mask);
    uint32_t nint = 0;
    uint32_t ndec = 0;
    bool_t seen = FALSE;
    uint32_t i = 0;
    if (n > 0 && codes[0] == '-')
    {
        if ((mask->funcs & ekMFUNC_UNSIGNED) != 0)
            return FALSE;
        i = 1;
    }

    for (; i < n; ++i)
    {
        if (i_is_digit(codes[i]) == TRUE)
        {
            if (seen == TRUE)
                ndec += 1;
            else
                nint += 1;
        }
        else if (codes[i] == decsep && seen == FALSE)
        {
            seen = TRUE;
        }
        else
        {
            return FALSE;
        }
    }

    if (nint > mask->int_digits)
        return FALSE;

    if (seen == TRUE && mask->dec_digits == 0)
        return FALSE;

    return (bool_t)(ndec <= mask->dec_digits);
}

/*---------------------------------------------------------------------------*/

static uint32_t i_map(const Mask *mask, const uint32_t code)
{
    if (code == '.' || code == ',')
        return i_decsep(mask);
    return code;
}

/*---------------------------------------------------------------------------*/

static uint32_t i_editable(const Mask *mask, const char_t *num, uint32_t *codes)
{
    uint32_t n = 0;
    uint32_t i;
    for (i = 0; num[i] != 0; ++i)
    {
        if (num[i] == '.')
            codes[n] = i_decsep(mask);
        else
            codes[n] = (uint32_t)num[i];
        n += 1;
    }

    return n;
}

/*---------------------------------------------------------------------------*/

static uint32_t i_append(uint32_t *codes, const uint32_t n, const uint32_t *tail, const uint32_t ntail)
{
    uint32_t i;
    for (i = 0; i < ntail; ++i)
        codes[n + i] = tail[i];
    return n + ntail;
}

/*---------------------------------------------------------------------------*/

static uint32_t i_number_filter(const Mask *mask, const uint32_t *text, const uint32_t m, const uint32_t cpos, uint32_t *codes, uint32_t *len)
{
    char_t num[512];
    const uint32_t *tail = text + cpos;
    uint32_t ntail = 0;
    uint32_t n = 0;
    uint32_t i;
    cassert(cpos <= m);
    cassert_no_null(len);
    ntail = m - cpos;

    for (i = 0; i < cpos; ++i)
        codes[i] = i_map(mask, text[i]);

    *len = i_append(codes, cpos, tail, ntail);
    if (i_number_valid(mask, codes, *len) == TRUE)
        return cpos;

    if (i_number_read(mask, text, cpos, num, sizeof(num)) == TRUE)
    {
        n = i_editable(mask, num, codes);
        *len = i_append(codes, n, tail, ntail);
        if (i_number_valid(mask, codes, *len) == TRUE)
            return n;
    }

    n = 0;
    for (i = 0; i < cpos; ++i)
    {
        uint32_t total = 0;
        codes[n] = i_map(mask, text[i]);
        total = i_append(codes, n + 1, tail, ntail);
        if (i_number_valid(mask, codes, total) == TRUE)
            n += 1;
    }

    *len = i_append(codes, n, tail, ntail);
    return n;
}

/*---------------------------------------------------------------------------*/

void mask_editable(const Mask *mask, const char_t *text, char_t *dest, const uint32_t size)
{
    cassert_no_null(mask);
    if (mask->type == ekMTYPE_PICTURE)
    {
        if (str_empty_c(text) == TRUE)
        {
            uint32_t n = arrst_size(mask->chars, MChar);
            uint32_t *codes = heap_new_n(n, uint32_t);
            i_template(mask, codes);
            i_encode(codes, n, dest, size);
            heap_delete_n(&codes, n, uint32_t);
        }
        else
        {
            str_copy_c(dest, size, text);
        }
    }
    else
    {
        char_t num[512];
        uint32_t m = 0;
        uint32_t *tcodes = i_decode(text, &m);
        if (i_number_read(mask, tcodes, m, num, sizeof(num)) == TRUE)
        {
            uint32_t n = 0;
            uint32_t *codes = heap_new_n(i_NUMBER_SIZE, uint32_t);
            n = i_editable(mask, num, codes);
            i_encode(codes, n, dest, size);
            heap_delete_n(&codes, i_NUMBER_SIZE, uint32_t);
        }
        else
        {
            str_copy_c(dest, size, text);
        }

        heap_delete_n(&tcodes, m + 1, uint32_t);
    }
}

/*---------------------------------------------------------------------------*/

uint32_t mask_filter(const Mask *mask, const char_t *text, const uint32_t cpos, const uint32_t ndel, const uint32_t nins, const bool_t back, char_t *dest, const uint32_t size)
{
    uint32_t m = 0;
    uint32_t *tcodes = i_decode(text, &m);
    uint32_t res = 0;
    cassert_no_null(mask);
    if (mask->type == ekMTYPE_PICTURE)
    {
        uint32_t n = arrst_size(mask->chars, MChar);
        uint32_t *codes = heap_new_n(n, uint32_t);
        bool_t shifted = FALSE;
        if (ndel == 1 && nins == 0 && m + 1 == n && cpos < n)
            shifted = i_shift_delete(mask, tcodes, m, cpos, back, codes, &res);

        if (shifted == FALSE)
            res = i_picture_filter(mask, tcodes, m, cpos, codes);

        i_encode(codes, n, dest, size);
        heap_delete_n(&codes, n, uint32_t);
    }
    else
    {
        uint32_t n = m + 2;
        uint32_t len = 0;
        uint32_t *codes = heap_new_n(n, uint32_t);
        res = i_number_filter(mask, tcodes, m, cpos, codes, &len);
        i_encode(codes, len, dest, size);
        heap_delete_n(&codes, n, uint32_t);
    }

    heap_delete_n(&tcodes, m + 1, uint32_t);
    return res;
}

/*---------------------------------------------------------------------------*/

bool_t mask_format(const Mask *mask, const char_t *text, char_t *dest, const uint32_t size)
{
    uint32_t n = arrst_size(mask->chars, MChar) + i_NUMBER_EXTRA;
    uint32_t len = arrst_size(mask->chars, MChar);
    uint32_t m = 0;
    uint32_t *tcodes = i_decode(text, &m);
    uint32_t *codes = heap_new_n(n, uint32_t);
    bool_t ok = FALSE;
    cassert_no_null(mask);
    if (mask->type == ekMTYPE_PICTURE)
    {
        ok = i_picture_format(mask, tcodes, m, codes);
    }
    else
    {
        real64_t value = 0;
        ok = i_number_value(mask, tcodes, m, &value);
        if (ok == TRUE)
            ok = i_number_format(mask, value, codes, &len);
    }

    if (dest != NULL)
    {
        if (ok == TRUE)
        {
            i_encode(codes, len, dest, size);
        }
        else
        {
            cassert(size > 0);
            dest[0] = 0;
        }
    }

    heap_delete_n(&codes, n, uint32_t);
    heap_delete_n(&tcodes, m + 1, uint32_t);
    return ok;
}

/*---------------------------------------------------------------------------*/

bool_t mask_is_number(const Mask *mask)
{
    cassert_no_null(mask);
    return (bool_t)(mask->type == ekMTYPE_NUMBER);
}

/*---------------------------------------------------------------------------*/

bool_t mask_number_value(const Mask *mask, const char_t *text, real64_t *value)
{
    uint32_t m = 0;
    uint32_t *tcodes = i_decode(text, &m);
    bool_t ok = FALSE;
    cassert_no_null(mask);
    cassert(mask->type == ekMTYPE_NUMBER);
    ok = i_number_value(mask, tcodes, m, value);
    heap_delete_n(&tcodes, m + 1, uint32_t);
    return ok;
}

/*---------------------------------------------------------------------------*/

bool_t mask_number_format(const Mask *mask, const real64_t value, char_t *dest, const uint32_t size)
{
    uint32_t n = arrst_size(mask->chars, MChar) + i_NUMBER_EXTRA;
    uint32_t len = 0;
    uint32_t *codes = heap_new_n(n, uint32_t);
    bool_t ok = FALSE;
    cassert_no_null(mask);
    cassert(mask->type == ekMTYPE_NUMBER);
    ok = i_number_format(mask, value, codes, &len);
    i_encode(codes, len, dest, size);
    heap_delete_n(&codes, n, uint32_t);
    return ok;
}
