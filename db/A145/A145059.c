/*
 * A145059  Sum of successive values in A031443.
 * https://oeis.org/A145059
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn, base
 * Formula:   a(n) = A031443(n) + A031443(n+1), where A031443 lists numbers
 *            with equally many 0's and 1's in binary (found by search with a
 *            cache)
 * Range:     u8 n <= 14, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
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

static unsigned int A031443_pop(seq_t v)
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
        unsigned int pc = A031443_pop(cand);
        if (2u * pc == bl) {
            A031443_grow(A031443_len + 1);
            A031443_cache[A031443_len++] = cand;
        }
    }
    return A031443_cache[(size_t)n - 1];
}

seq_t a(idx_t n)
{
    return A031443_a(n) + A031443_a(n + 1);
}
