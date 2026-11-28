/*
 * A217861  Number of functions on n unlabeled nodes in which all the
 *          components are distinct.
 * https://oeis.org/A217861
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   O.g.f. Product_{n>=1} (1+x^n)^A002861(n); computed via n*a(n) =
 *            Sum_{k=1..n} b(k)*a(n-k), b(k) = Sum_{d|k}
 *            (-1)^(k/d+1)*d*A002861(d), a(0)=1
 * Range:     u8 n <= 6, u16 n <= 12, u32 n <= 22, u64 n <= 43, u128 n <= 83,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem, totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/totient_u64.h"
#include "../utils/mem.h"

typedef unsigned __int128 a217861_u128;

static int a217861_is_fixed(void)
{
    seq_t x = 1;
    int i;
    for (i = 0; i < 300; i++) {
        x = x + x;
        if (x == 0) return 1;
    }
    return 0;
}

/* exact division S/n modulo 2^128 */
static a217861_u128 a217861_exdiv(a217861_u128 S, idx_t n)
{
    int v = 0, i;
    idx_t o = n;
    a217861_u128 inv, q;
    while ((o & 1) == 0) { o >>= 1; v++; }
    inv = (a217861_u128)o;
    for (i = 0; i < 8; i++) inv *= (a217861_u128)2 - (a217861_u128)o * inv;
    q = (S >> v) * inv;
    if (v > 0) q &= (((a217861_u128)1) << (128 - v)) - 1;
    return q;
}

#define A217861_GEN(NAME, T, ALLOC, FREE, DIV)                                   \
static T NAME(idx_t n)                                                           \
{                                                                                \
    idx_t m, k, d;                                                               \
    T *r = ALLOC(n + 1), *s = ALLOC(n + 1), *fc = ALLOC(n + 1);                  \
    T *c = ALLOC(n + 1), *b = ALLOC(n + 1), *av = ALLOC(n + 1);                  \
    T res, S, t, pos, neg;                                                       \
    for (m = 1; m <= n; m++) {                                                   \
        if (m == 1) r[1] = 1;                                                    \
        else {                                                                   \
            S = 0;                                                               \
            for (k = 1; k < m; k++) S += s[k] * r[m - k];                        \
            r[m] = DIV(S, m - 1);                                                \
        }                                                                        \
        t = 0;                                                                   \
        for (d = 1; d <= m; d++)                                                 \
            if (m % d == 0) t += (T)d * r[d];                                    \
        s[m] = t;                                                                \
        S = (T)m * r[m];                                                         \
        for (k = 1; k < m; k++) S += r[k] * fc[m - k];                           \
        fc[m] = S;                                                               \
    }                                                                            \
    for (m = 1; m <= n; m++) {                                                   \
        S = 0;                                                                   \
        for (d = 1; d <= m; d++)                                                 \
            if (m % d == 0) S += (T)totient_u64(m / d) * fc[d];                  \
        c[m] = DIV(S, m);                                                        \
    }                                                                            \
    for (k = 1; k <= n; k++) {                                                   \
        pos = 0; neg = 0;                                                        \
        for (d = 1; d <= k; d++)                                                 \
            if (k % d == 0) {                                                    \
                if ((k / d) % 2 == 1) pos += (T)d * c[d];                        \
                else neg += (T)d * c[d];                                         \
            }                                                                    \
        b[k] = pos - neg;                                                        \
    }                                                                            \
    av[0] = 1;                                                                   \
    for (m = 1; m <= n; m++) {                                                   \
        S = 0;                                                                   \
        for (k = 1; k <= m; k++) S += b[k] * av[m - k];                          \
        av[m] = DIV(S, m);                                                       \
    }                                                                            \
    res = av[n];                                                                 \
    FREE(r); FREE(s); FREE(fc); FREE(c); FREE(b); FREE(av);                      \
    return res;                                                                  \
}

#define A217861_FALLOC(cnt) ((a217861_u128 *)calloc((size_t)(cnt), sizeof(a217861_u128)))
#define A217861_FFREE(p) free(p)
#define A217861_FDIV(S, q) a217861_exdiv((S), (q))
#define A217861_BALLOC(cnt) mem_new(seq_t, (size_t)(cnt))
#define A217861_BFREE(p) mem_free(p)
#define A217861_BDIV(S, q) ((S) / (seq_t)(q))

A217861_GEN(a217861_fixed, a217861_u128, A217861_FALLOC, A217861_FFREE, A217861_FDIV)
A217861_GEN(a217861_big, seq_t, A217861_BALLOC, A217861_BFREE, A217861_BDIV)

seq_t a(idx_t n)
{
    if (n == 0) return 1;
    if (a217861_is_fixed()) return (seq_t)a217861_fixed(n);
    return a217861_big(n);
}
