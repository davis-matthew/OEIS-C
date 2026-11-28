/*
 * A145058  Second differences of A031443.
 * https://oeis.org/A145058
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, sign, base
 * Formula:   a(n) = b(n) - 2*b(n-1) + b(n-2), where b = A031443 (b(0) = b(-1)
 *            = 0); computed by search
 * Range:     i8 n <= 14, i16 n <= 82, i32 n <= 82, i64 n <= 82, i128 n <= 82,
 *            big any n
 * Validated: partial, pass, 82 terms through n = 82 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <limits.h>
#include "../utils/mem.h"

static seq_t *A031443_cache = NULL;
static size_t A031443_cap = 0;
static size_t A031443_len = 0;
static seq_t A031443_last = 0;

static void A031443_grow(size_t new_len)
{
    if (new_len <= A031443_cap)
        return;
    size_t new_cap = A031443_cap ? A031443_cap * 2 : 64;
    while (new_cap < new_len)
        new_cap <<= 1;
    seq_t *tmp = mem_resize(seq_t, A031443_cache, new_cap);
    if (!tmp)
        abort();
    A031443_cache = tmp;
    A031443_cap = new_cap;
}

static unsigned int A031443_popcount(seq_t v)
{
    unsigned int c = 0;
    while (v) {
        c += (unsigned int)(v & 1);
        v >>= 1;
    }
    return c;
}

static unsigned int A031443_bitlen(seq_t v)
{
    unsigned int l = 0;
    while (v) {
        v >>= 1;
        ++l;
    }
    return l;
}

static seq_t A031443_a(idx_t n)
{
    if (n == 0)
        return 0;
    while (A031443_len < (size_t)n) {
        seq_t cand = A031443_last + 1;
        if (cand == A031443_last)
            break;
        A031443_last = cand;
        unsigned int bl = A031443_bitlen(cand);
        if ((bl & 1u) != 0)
            continue;
        unsigned int pc = A031443_popcount(cand);
        if (2u * pc == bl) {
            A031443_grow(A031443_len + 1);
            A031443_cache[A031443_len++] = cand;
        }
    }
    return A031443_cache[(size_t)n - 1];
}

seq_t a(idx_t n)
{
    seq_t b0 = A031443_a(n);
    seq_t b1 = (n >= 2) ? A031443_a(n - 1) : (seq_t)0;
    seq_t b2 = (n >= 3) ? A031443_a(n - 2) : (seq_t)0;
    return b0 - 2 * b1 + b2;
}
