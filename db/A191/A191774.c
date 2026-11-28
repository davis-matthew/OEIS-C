/*
 * A191774  Lim f(f(...f(n)...)) where f(n) is the Farey fractal sequence,
 *          A131967.
 * https://oeis.org/A191774
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = limit of iterating f(n) = A131967(n) until a fixed point
 *            (1 or 2). * A131967 is built by generating the Farey series F_1,
 *            F_2, ... in order: * each fraction p/q gets a label at first
 *            appearance (0/1 -> 1, 1/1 -> 2, * then the fractions with
 *            denominator q in increasing order), and the * seq...
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static idx_t  *A191774_fs   = NULL;   /* f values, 1-based (fs[0] unused) */
static size_t  A191774_len  = 0;      /* number of f values stored */
static size_t  A191774_cap  = 0;
static idx_t   A191774_lvl  = 0;      /* Farey order generated so far */
static idx_t  *A191774_base = NULL;   /* base[q] = 2 + sum_{j=2}^{q-1} phi(j) */
static size_t  A191774_bcap = 0;

static idx_t A191774_gcd(idx_t a, idx_t b)
{
    while (b) { idx_t t = a % b; a = b; b = t; }
    return a;
}

static void A191774_push(idx_t v)
{
    if (A191774_len + 1 >= A191774_cap) {
        size_t nc = A191774_cap ? A191774_cap * 2 : 1024;
        A191774_fs = (idx_t *)realloc(A191774_fs, nc * sizeof(idx_t));
        A191774_cap = nc;
    }
    A191774_fs[++A191774_len] = v;
}

static void A191774_ensure_base(idx_t q)
{
    if ((size_t)q + 2 > A191774_bcap) {
        size_t nc = A191774_bcap ? A191774_bcap : 64;
        while (nc < (size_t)q + 2) nc *= 2;
        A191774_base = (idx_t *)realloc(A191774_base, nc * sizeof(idx_t));
        A191774_bcap = nc;
    }
}

static idx_t A191774_label(idx_t p, idx_t q)
{
    if (q == 1) return p == 0 ? 1 : 2;
    idx_t r = 0;
    for (idx_t i = 1; i <= p; i++)
        if (A191774_gcd(i, q) == 1) r++;
    return A191774_base[q] + r;
}

static void A191774_gen_level(idx_t k)
{
    A191774_ensure_base(k);
    if (k == 1) {
        A191774_base[1] = 0;
        A191774_base[2] = 2;
    } else {
        /* base[k+1] = base[k] + phi(k) */
        idx_t ph = 0;
        for (idx_t i = 1; i <= k; i++)
            if (A191774_gcd(i, k) == 1) ph++;
        A191774_ensure_base(k + 1);
        A191774_base[k + 1] = A191774_base[k] + ph;
    }
    /* Farey series of order k */
    idx_t a = 0, b = 1, c = 1, d = k;
    A191774_push(A191774_label(0, 1));
    while (c <= k) {
        A191774_push(A191774_label(c, d));
        if (c == 1 && d == 1) break;
        idx_t m = (k + b) / d;
        idx_t e = m * c - a, f = m * d - b;
        a = c; b = d; c = e; d = f;
    }
}

static void A191774_ensure(idx_t n)
{
    while (A191774_len < (size_t)n) {
        A191774_lvl++;
        A191774_gen_level(A191774_lvl);
    }
}

seq_t a(idx_t n)
{
    if (n <= 2)
        return (seq_t)n;
    A191774_ensure(n);
    idx_t cur = n;
    while (cur > 2) {
        idx_t nx = A191774_fs[cur];
        if (nx == cur) break;
        cur = nx;
    }
    return (seq_t)cur;
}
