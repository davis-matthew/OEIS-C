/*
 * A085629  Let b(n) equal the product of the exponents in the prime
 *          factorization of n. Then a(n) gives the least k such that b(k) =
 *          n.
 * https://oeis.org/A085629
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min Prod prime(i)^f_i over multiplicative partitions
 *            n = f_1*f_2*... with f_1 >= f_2 >= ... >= 2; a(1) = 1
 * Range:     u8 n <= 9, u16 n <= 16, u32 n <= 36, u64 n <= 66, u128 n <= 130,
 *            big any n
 * Validated: full, pass, 9998 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>

/* minimal unsigned bignum: little-endian 32-bit limbs, growable */
typedef struct { uint32_t *d; int n, cap; } bn;

static void bn_reserve(bn *x, int c)
{
    if (c <= x->cap) return;
    int nc = x->cap ? x->cap : 8;
    while (nc < c) nc *= 2;
    x->d = (uint32_t *)realloc(x->d, (size_t)nc * sizeof(uint32_t));
    x->cap = nc;
}
static void bn_free(bn *x) { free(x->d); x->d = NULL; x->n = x->cap = 0; }
static void bn_set(bn *x, uint64_t v)
{
    bn_reserve(x, 2);
    x->n = 0;
    while (v) { x->d[x->n++] = (uint32_t)v; v >>= 32; }
}
static void bn_copy(bn *x, const bn *y)
{
    bn_reserve(x, y->n);
    for (int i = 0; i < y->n; i++) x->d[i] = y->d[i];
    x->n = y->n;
}
static void bn_mulsmall(bn *x, uint32_t m)
{
    uint64_t c = 0;
    if (m == 0) { x->n = 0; return; }
    for (int i = 0; i < x->n; i++) { c += (uint64_t)x->d[i] * m; x->d[i] = (uint32_t)c; c >>= 32; }
    if (c) { bn_reserve(x, x->n + 1); x->d[x->n++] = (uint32_t)c; }
}
static void bn_add(bn *x, const bn *y)
{
    uint64_t c = 0;
    int n = x->n > y->n ? x->n : y->n;
    bn_reserve(x, n + 1);
    for (int i = 0; i < n; i++) {
        c += (uint64_t)(i < x->n ? x->d[i] : 0) + (i < y->n ? y->d[i] : 0);
        x->d[i] = (uint32_t)c; c >>= 32;
    }
    x->n = n;
    if (c) x->d[x->n++] = (uint32_t)c;
}
static void bn_sub(bn *x, const bn *y)   /* x -= y, requires x >= y */
{
    int64_t b = 0;
    for (int i = 0; i < x->n; i++) {
        int64_t t = (int64_t)x->d[i] - (i < y->n ? (int64_t)y->d[i] : 0) - b;
        b = t < 0;
        if (t < 0) t += (int64_t)1 << 32;
        x->d[i] = (uint32_t)t;
    }
    while (x->n && !x->d[x->n - 1]) x->n--;
}
static uint32_t bn_divsmall(bn *x, uint32_t m)  /* x /= m, returns remainder */
{
    uint64_t r = 0;
    for (int i = x->n - 1; i >= 0; i--) { r = (r << 32) | x->d[i]; x->d[i] = (uint32_t)(r / m); r %= m; }
    while (x->n && !x->d[x->n - 1]) x->n--;
    return (uint32_t)r;
}
static seq_t bn_to_seq(const bn *x)   /* exact in the big build, mod 2^w otherwise */
{
#ifdef __cplusplus
    seq_t v = 0;
    for (int i = x->n - 1; i >= 0; i--) v = (v << 32) + (seq_t)x->d[i];
    return v;
#else
    unsigned __int128 v = 0;
    for (int i = x->n - 1; i >= 0; i--) v = (v << 32) | x->d[i];
    return (seq_t)v;
#endif
}

/* The least k with exponent product n puts non-increasing exponents on
   2, 3, 5, ...  Candidates are compared by log (pruning); candidates whose
   logs are within 1e-6 of the best are compared exactly on multi-limb values,
   and the winner is built exactly, so every width gets the exact value
   (mod 2^w where it does not fit). */
static uint32_t P[64];
static double LP[64];
static uint32_t ex[64], bex[64];
static int bdepth;
static double blog;

static void build_bn(bn *x, const uint32_t *e, int d)
{
    bn_set(x, 1);
    for (int i = 0; i < d; i++)
        for (uint32_t j = 0; j < e[i]; j++) bn_mulsmall(x, P[i]);
}

static int bn_cmp(const bn *x, const bn *y)
{
    if (x->n != y->n) return x->n < y->n ? -1 : 1;
    for (int i = x->n - 1; i >= 0; i--) if (x->d[i] != y->d[i]) return x->d[i] < y->d[i] ? -1 : 1;
    return 0;
}

static void rec(uint64_t rem, uint64_t maxf, int depth, double lg)
{
    if (rem == 1) {
        int better;
        if (bdepth < 0 || lg < blog - 1e-6) better = 1;
        else if (lg > blog + 1e-6) better = 0;
        else {
            bn x = {0}, y = {0};
            build_bn(&x, ex, depth); build_bn(&y, bex, bdepth);
            better = bn_cmp(&x, &y) < 0;
            bn_free(&x); bn_free(&y);
        }
        if (better) { blog = lg; bdepth = depth; for (int i = 0; i < depth; i++) bex[i] = ex[i]; }
        return;
    }
    for (uint64_t f = rem < maxf ? rem : maxf; f >= 2; f--) {
        if (rem % f) continue;
        double nl = lg + (double)f * LP[depth];
        if (bdepth >= 0 && nl > blog + 1e-6) continue;
        ex[depth] = (uint32_t)f;
        rec(rem / f, f, depth + 1, nl);
    }
}

seq_t a(idx_t n)
{
    if (!P[0]) {
        int c = 0;
        for (uint32_t p = 2; c < 64; p++) {
            int pr = 1;
            for (uint32_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
            if (pr) { P[c] = p; LP[c] = log((double)p); c++; }
        }
    }
    if (n == 1) return 1;
    bdepth = -1;
    rec((uint64_t)n, (uint64_t)n, 0, 0.0);   /* at most 63 factors >= 2 for n < 2^63 */
    bn x = {0};
    build_bn(&x, bex, bdepth);
    seq_t r = bn_to_seq(&x);
    bn_free(&x);
    return r;
}
