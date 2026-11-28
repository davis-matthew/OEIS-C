/*
 * A051140  a(n) = (A000110(n) - A000994(n+2))/2.
 * https://oeis.org/A051140
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A000110(n) - A000994(n+2))/2, with A000110 the Bell
 *            numbers and A000994(m) = Sum_{k=0..m-2}
 *            binomial(m-2,k)*A000994(k), A000994(0)=1, A000994(1)=0
 * Range:     u8 n <= 6, u16 n <= 9, u32 n <= 15, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *bell_alloc_series(size_t sz)
{
    seq_t *p = mem_new(seq_t, sz);
    size_t i;
    for (i = 0; i < sz; i++) p[i] = 0;
    return p;
}

static seq_t *bell_row = 0;
static seq_t *bell_val = 0;
static size_t bell_cap = 0;
static idx_t bell_top = 0;
static int bell_init = 0;

static void bell_grow(size_t need)
{
    size_t cap = bell_cap ? bell_cap : 64;
    size_t i;
    seq_t *nr, *nv;
    while (cap < need) cap *= 2;
    nr = bell_alloc_series(cap);
    nv = bell_alloc_series(cap);
    for (i = 0; i < bell_cap; i++) {
        nr[i] = bell_row[i];
        nv[i] = bell_val[i];
    }
    if (bell_row) mem_free(bell_row);
    if (bell_val) mem_free(bell_val);
    bell_row = nr;
    bell_val = nv;
    bell_cap = cap;
}

static seq_t A000110_a(idx_t n)
{
    if (!bell_init) {
        bell_grow(64);
        bell_row[0] = 1;
        bell_val[0] = 1;
        bell_top = 0;
        bell_init = 1;
    }
    if (n > bell_top && (size_t)n + 2 > bell_cap)
        bell_grow((size_t)n + 2);
    while (bell_top < n) {
        size_t len = (size_t)bell_top + 1;
        size_t j;
        seq_t above = bell_row[0];
        seq_t tmp = 0;
        bell_row[0] = bell_row[len - 1];
        for (j = 1; j <= len; j++) {
            if (j < len) tmp = bell_row[j];
            bell_row[j] = bell_row[j - 1] + above;
            if (j < len) above = tmp;
        }
        bell_top++;
        bell_val[bell_top] = bell_row[0];
    }
    return bell_val[n];
}

static seq_t *s_alloc0(idx_t len)
{
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static seq_t *s_grow(seq_t *old, idx_t oldlen, idx_t newlen)
{
    seq_t *p = s_alloc0(newlen);
    for (idx_t i = 0; i < oldlen; i++) p[i] = old[i];
    if (old) mem_free(old);
    return p;
}

static seq_t *s_A = 0;
static seq_t *s_R = 0;
static idx_t s_have = 0;
static idx_t s_rowm = 0;
static idx_t s_cap = 0;

static seq_t A000994_a(idx_t n)
{
    idx_t j;
    if (s_cap == 0) {
        s_cap = 64;
        s_A = s_alloc0(s_cap);
        s_R = s_alloc0(s_cap);
        s_A[0] = 1;
        s_A[1] = 0;
        s_have = 2;
        s_R[0] = 1;
        s_rowm = 0;
    }
    if (n < s_have) return s_A[n];
    if (n + 2 > s_cap) {
        idx_t nc = s_cap;
        while (nc < n + 2) nc *= 2;
        s_A = s_grow(s_A, s_cap, nc);
        s_R = s_grow(s_R, s_cap, nc);
        s_cap = nc;
    }
    while (s_have <= n) {
        s_A[s_have] = s_R[s_rowm];
        s_have++;
        {
            seq_t carry = s_R[0];
            s_R[0] = s_A[s_rowm + 1];
            for (j = 1; j <= s_rowm + 1; j++) {
                seq_t t = (j <= s_rowm) ? s_R[j] : (seq_t)0;
                s_R[j] = s_R[j - 1] + carry;
                carry = t;
            }
            s_rowm++;
        }
    }
    return s_A[n];
}

seq_t a(idx_t n)
{
    seq_t b = A000110_a(n);
    seq_t c = A000994_a(n + 2);
    return (b - c) / 2;
}
