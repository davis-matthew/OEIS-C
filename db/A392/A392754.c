/*
 * A392754  a(n) = the smallest value k such that A381466(k) = n or -1 if no
 *          such k exists.
 * https://oeis.org/A392754
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   search: a(n) = least k >= 0 with A381466(k) = n, scanning k <=
 *            6*n^2 - 2*n; else -1. A381466 is computed natively: a(0)=4,
 *            a(k)=a(k-1)+k if gcd(a(k-1),k)=1 else k/gcd(a(k-1),k)
 * Range:     i8 n <= 23, i16 n <= 2000, i32 n <= 2000, i64 n <= 2000,
 *            i128 n <= 2000, big any n
 * Validated: full, pass, 2000 terms through n = 2000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

#define A392754_NONE (~(uint64_t)0)

static uint64_t *A392754_first = NULL;  /* first index where A381466 hits value v */
static uint64_t A392754_cap = 0;        /* table covers values 0..cap-1 */
static uint64_t A392754_pos = 0;        /* last index of A381466 computed */
static uint64_t A392754_prev = 4;       /* A381466(A392754_pos) */

static uint64_t A392754_gcd(uint64_t u, uint64_t v)
{
    if (u == 0) return v;
    if (v == 0) return u;
    int shift = __builtin_ctzll(u | v);
    u >>= __builtin_ctzll(u);
    do {
        v >>= __builtin_ctzll(v);
        if (u > v) { uint64_t t = u; u = v; v = t; }
        v -= u;
    } while (v != 0);
    return u << shift;
}

static void A392754_reset(uint64_t cap)
{
    free(A392754_first);
    A392754_first = (uint64_t *)malloc((size_t)cap * sizeof(uint64_t));
    if (!A392754_first) abort();
    for (uint64_t i = 0; i < cap; i++) A392754_first[i] = A392754_NONE;
    A392754_cap = cap;
    A392754_pos = 0;
    A392754_prev = 4;
    if (4 < cap) A392754_first[4] = 0;
}

static void A392754_extend(uint64_t limit)
{
    uint64_t prev = A392754_prev;
    uint64_t pos = A392754_pos;
    uint64_t cap = A392754_cap;
    uint64_t *first = A392754_first;
    while (pos < limit) {
        uint64_t i = pos + 1;
        uint64_t g = A392754_gcd(prev, i);
        uint64_t v = (g == 1) ? prev + i : i / g;
        prev = v;
        pos = i;
        if (v < cap && first[v] == A392754_NONE)
            first[v] = i;
    }
    A392754_prev = prev;
    A392754_pos = pos;
}

seq_t a(idx_t n)
{
    uint64_t nn = (uint64_t)n;
    uint64_t limit = 6 * nn * nn - 2 * nn;
    if (nn >= A392754_cap || A392754_first == NULL) {
        uint64_t cap = A392754_cap ? A392754_cap : 4096;
        while (cap <= nn) cap *= 2;
        A392754_reset(cap);
    }
    if (A392754_first[nn] != A392754_NONE) {
        if (A392754_first[nn] <= limit) return (seq_t)A392754_first[nn];
        return (seq_t)-1;
    }
    if (A392754_pos < limit)
        A392754_extend(limit);
    if (A392754_first[nn] != A392754_NONE && A392754_first[nn] <= limit)
        return (seq_t)A392754_first[nn];
    return (seq_t)-1;
}
