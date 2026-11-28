/*
 * A058361  a(n) is the least k in A002977 with a gap of n. Also n + a(n) is
 *          the least k in A007448 which is repeated n times.
 * https://oeis.org/A058361
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k in A002977 (Klarner-Rado: 1 in, m in => 2m+1,
 *            3m+1 in) such that the next term of A002977 after k is k+n;
 *            computed by generating A002977 in order (two-pointer merge) and
 *            recording the first k for each gap
 * Range:     u8 n <= 6, u16 n <= 24, u32 n <= 84, u64 n <= 84, u128 n <= 84,
 *            big any n
 * Validated: full, pass, 84 terms through n = 84 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A058361_grow(seq_t *old, idx_t oldlen, idx_t newlen)
{
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    idx_t i;
    for (i = 0; i < oldlen; i++) p[i] = old[i];
    if (old) mem_free(old);
    return p;
}

static seq_t *A058361_vals = NULL;
static idx_t A058361_len = 0, A058361_cap = 0;
static idx_t A058361_i2 = 0, A058361_i3 = 0;
static seq_t *A058361_found = NULL;
static idx_t A058361_fcap = 0;

static void A058361_reset(idx_t fcap)
{
    if (A058361_vals) mem_free(A058361_vals);
    if (A058361_found) mem_free(A058361_found);
    A058361_cap = 16;
    A058361_vals = A058361_grow(NULL, 0, A058361_cap);
    A058361_vals[0] = 1;
    A058361_len = 1;
    A058361_i2 = 0;
    A058361_i3 = 0;
    A058361_fcap = fcap;
    A058361_found = A058361_grow(NULL, 0, fcap);
}

seq_t a(idx_t n) {
    if (A058361_vals == NULL || n >= A058361_fcap) {
        idx_t c = n + 1;
        if (c < 128) c = 128;
        A058361_reset(c);
    }
    while (A058361_found[n] == 0) {
        if (A058361_len == A058361_cap) {
            A058361_vals = A058361_grow(A058361_vals, A058361_cap, A058361_cap * 2);
            A058361_cap *= 2;
        }
        seq_t x = A058361_vals[A058361_i2] * 2 + 1;
        seq_t y = A058361_vals[A058361_i3] * 3 + 1;
        seq_t m = (x < y) ? x : y;
        if (x == m) A058361_i2++;
        if (y == m) A058361_i3++;
        seq_t prev = A058361_vals[A058361_len - 1];
        A058361_vals[A058361_len++] = m;
        seq_t gap = m - prev;
        if (gap < (seq_t)A058361_fcap && A058361_found[(idx_t)(unsigned long long)gap] == 0)
            A058361_found[(idx_t)(unsigned long long)gap] = prev;
    }
    return A058361_found[n];
}
