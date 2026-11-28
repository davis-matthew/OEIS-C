/*
 * A144804  Decimal expansion of the constant 2.35011738402276... arising in
 *          A144780.
 * https://oeis.org/A144804
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  cons, nonn
 * Formula:   c = lim_{k->oo} A144780(k)^(1/2^k) = 2.35011738402276..., with
 *            A144780(1) = 6, A144780(k+1) = A144780(k)^2 - A144780(k) + 1;
 *            a(n) is the n-th decimal digit of c. Computed with fixed-point
 *            bignum integer square roots
 * Range:     u8 n <= 97, u16 n <= 97, u32 n <= 97, u64 n <= 97, u128 n <= 97,
 *            big any n
 * Validated: partial, pass, 97 terms through n = 97 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef uint32_t c144804_u32;
typedef uint64_t c144804_u64;

static int c144804_bitlen(const c144804_u32 *a, int W)
{
    for (int i = W - 1; i >= 0; --i) {
        if (a[i]) {
            int b = 0;
            c144804_u32 v = a[i];
            while (v) { ++b; v >>= 1; }
            return i * 32 + b;
        }
    }
    return 0;
}

static int c144804_cmp(const c144804_u32 *a, const c144804_u32 *b, int W)
{
    for (int i = W - 1; i >= 0; --i) {
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    }
    return 0;
}

static void c144804_sub(c144804_u32 *a, const c144804_u32 *b, int W)
{
    c144804_u64 borrow = 0;
    for (int i = 0; i < W; ++i) {
        c144804_u64 t = (c144804_u64)a[i] - b[i] - borrow;
        a[i] = (c144804_u32)t;
        borrow = (t >> 63) & 1;
    }
}

static void c144804_shr1(c144804_u32 *a, int W)
{
    for (int i = 0; i < W; ++i) {
        a[i] >>= 1;
        if (i + 1 < W) a[i] |= (a[i + 1] & 1u) << 31;
    }
}

static void c144804_mul(const c144804_u32 *a, const c144804_u32 *b, c144804_u32 *o, int W)
{
    for (int i = 0; i < W; ++i) o[i] = 0;
    for (int i = 0; i < W; ++i) {
        if (!a[i]) continue;
        c144804_u64 c = 0;
        for (int j = 0; j + i < W; ++j) {
            c144804_u64 t = (c144804_u64)a[i] * b[j] + o[i + j] + c;
            o[i + j] = (c144804_u32)t;
            c = t >> 32;
        }
    }
}

/* res = floor(sqrt(x)); x is destroyed */
static void c144804_isqrt(c144804_u32 *x, c144804_u32 *res, c144804_u32 *t, int W)
{
    for (int i = 0; i < W; ++i) res[i] = 0;
    int bl = c144804_bitlen(x, W);
    if (bl == 0) return;
    int p = (bl - 1) & ~1;
    for (; p >= 0; p -= 2) {
        for (int i = 0; i < W; ++i) t[i] = res[i];
        t[p >> 5] |= (c144804_u32)1 << (p & 31);
        c144804_shr1(res, W);
        if (c144804_cmp(x, t, W) >= 0) {
            c144804_sub(x, t, W);
            res[p >> 5] |= (c144804_u32)1 << (p & 31);
        }
    }
}

static unsigned char *c144804_digits = NULL;
static idx_t c144804_count = 0;

static void c144804_compute(idx_t nd)
{
    int Fl = (int)((nd * 4 + 80) / 32 + 2);
    int F = 32 * Fl;
    int W = 4 * Fl + 6;
    c144804_u32 *a = (c144804_u32 *)calloc(W, sizeof(c144804_u32));
    c144804_u32 *tmp = (c144804_u32 *)calloc(W, sizeof(c144804_u32));
    c144804_u32 *x = (c144804_u32 *)calloc(W, sizeof(c144804_u32));
    c144804_u32 *s = (c144804_u32 *)calloc(W, sizeof(c144804_u32));
    c144804_u32 *t = (c144804_u32 *)calloc(W, sizeof(c144804_u32));
    unsigned char *dig = (unsigned char *)malloc((size_t)nd + 1);
    if (!a || !tmp || !x || !s || !t || !dig) {
        free(a); free(tmp); free(x); free(s); free(t); free(dig);
        return;
    }
    a[0] = 6;
    int k = 1;
    while (c144804_bitlen(a, W) < F + 8) {
        c144804_mul(a, a, tmp, W);
        c144804_sub(tmp, a, W);
        for (int i = 0; i < W; ++i) { if (++tmp[i] != 0) break; }
        for (int i = 0; i < W; ++i) a[i] = tmp[i];
        ++k;
    }
    for (int i = 0; i < W; ++i) x[i] = 0;
    for (int i = 0; i + 2 * Fl < W; ++i) x[i + 2 * Fl] = a[i];
    c144804_isqrt(x, s, t, W);
    for (int r = 1; r < k; ++r) {
        for (int i = 0; i < W; ++i) x[i] = 0;
        for (int i = 0; i + Fl < W; ++i) x[i + Fl] = s[i];
        c144804_isqrt(x, s, t, W);
    }
    dig[0] = (unsigned char)s[Fl];
    for (idx_t d = 1; d < nd; ++d) {
        c144804_u64 carry = 0;
        for (int i = 0; i < Fl; ++i) {
            c144804_u64 v = (c144804_u64)s[i] * 10 + carry;
            s[i] = (c144804_u32)v;
            carry = v >> 32;
        }
        dig[d] = (unsigned char)carry;
    }
    free(a); free(tmp); free(x); free(s); free(t);
    free(c144804_digits);
    c144804_digits = dig;
    c144804_count = nd;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n > c144804_count) {
        idx_t nd = n < 64 ? 128 : 2 * n;
        c144804_compute(nd);
        if (n > c144804_count) return (seq_t)0;
    }
    return (seq_t)c144804_digits[n - 1];
}
