/*
 * A064928  Inverse of A034175 considered as a permutation of the nonnegative
 *          integers (which it is conjectured to be).
 * https://oeis.org/A064928
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = k such that A034175(k) = n; computed by generating
 *            A034175 (a(0)=0, a(k) = least unused value with a(k)+a(k-1) a
 *            square) until n appears
 * Range:     u8 n <= 152, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

static uint64_t *pos_tab = NULL;   /* pos_tab[v] = index where value v appears, or UNSET */
static size_t pos_cap = 0;
static uint64_t gen_len = 0;       /* number of terms generated */
static uint64_t gen_prev = 0;      /* last generated value */
#define POS_UNSET (~(uint64_t)0)

static void pos_ensure(uint64_t v)
{
    if ((size_t)v < pos_cap) return;
    size_t nc = pos_cap ? pos_cap : 1024;
    while ((size_t)v >= nc) nc <<= 1;
    uint64_t *t = (uint64_t *)realloc(pos_tab, nc * sizeof(uint64_t));
    if (!t) exit(1);
    for (size_t i = pos_cap; i < nc; i++) t[i] = POS_UNSET;
    pos_tab = t;
    pos_cap = nc;
}

static uint64_t ceil_sqrt_u64(uint64_t x)
{
    uint64_t m = (uint64_t)sqrt((double)x);
    while (m * m < x) m++;
    while (m > 0 && (m - 1) * (m - 1) >= x) m--;
    return m;
}

static void gen_next(void)
{
    if (gen_len == 0) {
        pos_ensure(0);
        pos_tab[0] = 0;
        gen_prev = 0;
        gen_len = 1;
        return;
    }
    uint64_t m = ceil_sqrt_u64(gen_prev);
    uint64_t cand;
    for (;;) {
        cand = m * m - gen_prev;
        pos_ensure(cand);
        if (pos_tab[cand] == POS_UNSET) break;
        m++;
    }
    pos_tab[cand] = gen_len;
    gen_prev = cand;
    gen_len++;
}

seq_t a(idx_t n)
{
    uint64_t v = (uint64_t)n;
    if (gen_len == 0) gen_next();
    for (;;) {
        if ((size_t)v < pos_cap && pos_tab[v] != POS_UNSET)
            return (seq_t)pos_tab[v];
        gen_next();
    }
}
