/*
 * A374201  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A278222(A048679(A328845(i))) = A278222(A048679(A328845(j))),
 *          for all i, j >= 1, where A328845 is a Fibonacci-based variant of
 *          the arithmetic derivative.
 * https://oeis.org/A374201
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of
 *            A278222(A048679(A328845(n))), where A328845(n) = n * Sum_{p^e ||
 *            n} e*F(p)/p. A328845 is computed exactly in an internal bignum.
 *            Its Zeckendorf digits are compressed (0->0, 01->1), the 1-runs
 *            of the result are read as exponents (A278222 prime signatu...
 * Range:     u8 n <= 3041, u16 n <= 75025, u32 n <= 75025, u64 n <= 75025,
 *            u128 n <= 75025, big any n
 * Validated: full, pass, 75026 terms through n = 75025 (2026-11-26)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/factor_u64.h"

/* ---- Fibonacci numbers as 32-bit-limb bignums ---- */
static uint32_t **A374201_F = NULL;
static size_t *A374201_FL = NULL;
static size_t A374201_fcnt = 0, A374201_fcap = 0;

static void A374201_push(void)
{
    if (A374201_fcnt == A374201_fcap) {
        A374201_fcap = A374201_fcap ? A374201_fcap * 2 : 256;
        A374201_F = (uint32_t **)realloc(A374201_F, A374201_fcap * sizeof(uint32_t *));
        A374201_FL = (size_t *)realloc(A374201_FL, A374201_fcap * sizeof(size_t));
    }
    size_t k = A374201_fcnt;
    if (k < 2) {
        A374201_F[k] = (uint32_t *)malloc(sizeof(uint32_t));
        A374201_F[k][0] = (uint32_t)k;
        A374201_FL[k] = k; /* F0 has length 0, F1 has length 1 */
        A374201_fcnt++;
        return;
    }
    const uint32_t *x = A374201_F[k - 1], *y = A374201_F[k - 2];
    size_t la = A374201_FL[k - 1], lb = A374201_FL[k - 2];
    uint32_t *r = (uint32_t *)malloc((la + 1) * sizeof(uint32_t));
    uint64_t c = 0;
    for (size_t i = 0; i < la; i++) {
        uint64_t s = (uint64_t)x[i] + (i < lb ? y[i] : 0) + c;
        r[i] = (uint32_t)s;
        c = s >> 32;
    }
    size_t lr = la;
    if (c) r[lr++] = (uint32_t)c;
    A374201_F[k] = r;
    A374201_FL[k] = lr;
    A374201_fcnt++;
}

static int A374201_cmp(const uint32_t *a, size_t la, const uint32_t *b, size_t lb)
{
    if (la != lb) return la < lb ? -1 : 1;
    for (size_t i = la; i-- > 0;)
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    return 0;
}

static int A374201_cmp_desc(const void *x, const void *y)
{
    int a = *(const int *)x, b = *(const int *)y;
    return (a < b) - (a > b);
}

static int *A374201_cls = NULL;
static size_t A374201_ccnt = 0, A374201_ccap = 0;
static uint64_t *A374201_k1 = NULL, *A374201_k2 = NULL;
static size_t A374201_ncls = 0, A374201_ncap = 0;

static void A374201_sig(idx_t n, uint64_t *h1, uint64_t *h2)
{
    *h1 = 1469598103934665603ULL;
    *h2 = 88172645463325252ULL;
    if (n <= 1) return;

    uint64_t p[64], e[64];
    size_t cnt = 0;
    factor_u64((uint64_t)n, p, e, &cnt);

    size_t maxl = 0;
    for (size_t i = 0; i < cnt; i++) {
        while (A374201_fcnt <= (size_t)p[i] + 1) A374201_push();
        if (A374201_FL[p[i]] > maxl) maxl = A374201_FL[p[i]];
    }
    size_t cap = maxl + 4;
    uint32_t *m = (uint32_t *)calloc(cap, sizeof(uint32_t));
    for (size_t i = 0; i < cnt; i++) {
        uint64_t k = ((uint64_t)n / p[i]) * e[i];
        uint64_t klo = k & 0xFFFFFFFFULL, khi = k >> 32;
        const uint32_t *f = A374201_F[p[i]];
        size_t fl = A374201_FL[p[i]];
        /* m += f * klo */
        uint64_t c = 0;
        size_t j;
        for (j = 0; j < fl; j++) {
            uint64_t t = (uint64_t)f[j] * klo + m[j] + c;
            m[j] = (uint32_t)t;
            c = t >> 32;
        }
        for (; c && j < cap; j++) {
            uint64_t t = (uint64_t)m[j] + c;
            m[j] = (uint32_t)t;
            c = t >> 32;
        }
        if (khi) {
            c = 0;
            for (j = 0; j < fl; j++) {
                uint64_t t = (uint64_t)f[j] * khi + m[j + 1] + c;
                m[j + 1] = (uint32_t)t;
                c = t >> 32;
            }
            for (j = fl + 1; c && j < cap; j++) {
                uint64_t t = (uint64_t)m[j] + c;
                m[j] = (uint32_t)t;
                c = t >> 32;
            }
        }
    }
    size_t ml = cap;
    while (ml > 0 && m[ml - 1] == 0) ml--;
    if (ml == 0) { free(m); return; }

    while (A374201_cmp(A374201_F[A374201_fcnt - 1], A374201_FL[A374201_fcnt - 1], m, ml) <= 0)
        A374201_push();
    size_t lo = 2, hi = A374201_fcnt - 1;
    while (lo < hi) {
        size_t mid = (lo + hi + 1) / 2;
        if (A374201_cmp(A374201_F[mid], A374201_FL[mid], m, ml) <= 0) lo = mid; else hi = mid - 1;
    }
    size_t jj = lo;
    size_t L = jj - 1;
    unsigned char *s = (unsigned char *)calloc(L + 2, 1);
    unsigned char *o = (unsigned char *)calloc(L + 2, 1);
    int *ex = (int *)calloc(L + 3, sizeof(int));

    /* greedy Zeckendorf; m is used as the remainder */
    long idx = (long)jj;
    while (idx >= 2) {
        const uint32_t *f = A374201_F[idx];
        size_t fl = A374201_FL[idx];
        if (A374201_cmp(f, fl, m, ml) <= 0) {
            s[jj - (size_t)idx] = 1;
            int64_t br = 0;
            size_t i;
            for (i = 0; i < fl; i++) {
                int64_t t = (int64_t)m[i] - (int64_t)f[i] - br;
                br = t < 0;
                m[i] = (uint32_t)(t + (br ? ((int64_t)1 << 32) : 0));
            }
            for (; br && i < ml; i++) {
                int64_t t = (int64_t)m[i] - br;
                br = t < 0;
                m[i] = (uint32_t)(t + (br ? ((int64_t)1 << 32) : 0));
            }
            while (ml > 0 && m[ml - 1] == 0) ml--;
            if (ml == 0) break;
            idx -= 2;
        } else {
            idx--;
        }
    }

    /* A048679 compression: 01 -> 1, 0 -> 0 (implicit leading 0) */
    size_t R = 0, t = 0;
    while (t < L) {
        if (s[t]) { o[R++] = 1; t++; }
        else if (t + 1 < L && s[t + 1]) { o[R++] = 1; t += 2; }
        else { o[R++] = 0; t++; }
    }
    /* A278222 exponents from LSB */
    size_t d = 0;
    for (size_t r = R; r-- > 0;) {
        if (o[r]) ex[d]++; else d++;
    }
    size_t c2 = 0;
    for (size_t i = 0; i <= R; i++) if (ex[i] > 0) ex[c2++] = ex[i];
    qsort(ex, c2, sizeof(int), A374201_cmp_desc);
    for (size_t i = 0; i < c2; i++) {
        *h1 = (*h1 ^ (uint64_t)ex[i]) * 1099511628211ULL;
        *h2 = (*h2 + (uint64_t)ex[i] + 0x9E3779B97F4A7C15ULL) * 6364136223846793005ULL;
        *h2 ^= *h2 >> 29;
    }
    *h1 ^= (uint64_t)c2 * 0x100000001B3ULL;
    free(s); free(o); free(ex); free(m);
}

seq_t a(idx_t n)
{
    size_t target = (size_t)n;
    while (A374201_ccnt <= target) {
        uint64_t h1, h2;
        A374201_sig((idx_t)A374201_ccnt, &h1, &h2);
        int id = -1;
        for (size_t i = 0; i < A374201_ncls; i++)
            if (A374201_k1[i] == h1 && A374201_k2[i] == h2) { id = (int)i; break; }
        if (id < 0) {
            if (A374201_ncls == A374201_ncap) {
                A374201_ncap = A374201_ncap ? A374201_ncap * 2 : 64;
                A374201_k1 = (uint64_t *)realloc(A374201_k1, A374201_ncap * sizeof(uint64_t));
                A374201_k2 = (uint64_t *)realloc(A374201_k2, A374201_ncap * sizeof(uint64_t));
            }
            A374201_k1[A374201_ncls] = h1;
            A374201_k2[A374201_ncls] = h2;
            id = (int)A374201_ncls++;
        }
        if (A374201_ccnt == A374201_ccap) {
            A374201_ccap = A374201_ccap ? A374201_ccap * 2 : 256;
            A374201_cls = (int *)realloc(A374201_cls, A374201_ccap * sizeof(int));
        }
        A374201_cls[A374201_ccnt++] = id;
    }
    return (seq_t)(A374201_cls[target] + 1);
}
