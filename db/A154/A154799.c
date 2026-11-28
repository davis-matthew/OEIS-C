/*
 * A154799  Records in A154804.
 * https://oeis.org/A154799
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th record value of A154804(m), m = 1, 2, 3, ...
 *            Computed by a search: A154804(m) for every m <= M comes from one
 *            self-convolution of the indicator of {1} and the odd primes,
 *            done with an exact number-theoretic transform (NTT) mod
 *            998244353. M doubles until there are n records
 * Range:     u8 n <= 47, u16 n <= 207, u32 n <= 207, u64 n <= 207,
 *            u128 n <= 207, big any n
 * Validated: full, pass, 207 terms through n = 207 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#define R_P 998244353u
#define R_MAXM ((size_t)1 << 22)

static uint32_t *R_recs = NULL;
static size_t R_cnt = 0;
static size_t R_M = 0;

static uint32_t R_pw(uint64_t b, uint64_t e)
{
    uint64_t r = 1;
    b %= R_P;
    while (e) {
        if (e & 1) r = r * b % R_P;
        b = b * b % R_P;
        e >>= 1;
    }
    return (uint32_t)r;
}

static void R_ntt(uint32_t *x, size_t sz, bool inv)
{
    size_t i, j, len;
    for (i = 1, j = 0; i < sz; i++) {
        size_t bit = sz >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) { uint32_t t = x[i]; x[i] = x[j]; x[j] = t; }
    }
    for (len = 2; len <= sz; len <<= 1) {
        uint64_t wl = R_pw(3, (R_P - 1) / len);
        if (inv) wl = R_pw(wl, R_P - 2);
        size_t half = len >> 1;
        for (i = 0; i < sz; i += len) {
            uint64_t w = 1;
            for (j = 0; j < half; j++) {
                uint32_t u = x[i + j];
                uint32_t v = (uint32_t)((uint64_t)x[i + j + half] * w % R_P);
                uint32_t s = u + v; if (s >= R_P) s -= R_P;
                uint32_t d = (u >= v) ? u - v : u + R_P - v;
                x[i + j] = s;
                x[i + j + half] = d;
                w = w * wl % R_P;
            }
        }
    }
    if (inv) {
        uint64_t ni = R_pw(sz, R_P - 2);
        for (i = 0; i < sz; i++) x[i] = (uint32_t)((uint64_t)x[i] * ni % R_P);
    }
}

/* compute records of A154804(m) for m = 1..M */
static bool R_build(size_t M)
{
    size_t lim = 2 * M + 2, i, j;
    unsigned char *comp = (unsigned char *)malloc(lim + 1);
    if (!comp) return false;
    for (i = 0; i <= lim; i++) comp[i] = 0;
    for (i = 2; i * i <= lim; i++)
        if (!comp[i])
            for (j = i * i; j <= lim; j += i) comp[j] = 1;

    size_t sz = 1;
    while (sz < 2 * M) sz <<= 1;
    uint32_t *g = (uint32_t *)malloc(sz * sizeof(uint32_t));
    unsigned char *ind = (unsigned char *)malloc(M);
    if (!g || !ind) { free(comp); free(g); free(ind); return false; }
    for (i = 0; i < sz; i++) g[i] = 0;
    for (i = 0; i < M; i++) {
        size_t v = 2 * i + 1;               /* odd number 2i+1 */
        ind[i] = (unsigned char)((v == 1 || !comp[v]) ? 1 : 0);
        g[i] = ind[i];
    }
    free(comp);

    R_ntt(g, sz, false);
    for (i = 0; i < sz; i++) g[i] = (uint32_t)((uint64_t)g[i] * g[i] % R_P);
    R_ntt(g, sz, true);

    uint32_t *recs = (uint32_t *)malloc(M * sizeof(uint32_t) + 4);
    if (!recs) { free(g); free(ind); return false; }
    size_t cnt = 0;
    long long mx = -1;
    for (size_t m = 1; m <= M; m++) {
        long long c = (long long)g[m - 1];
        if ((m & 1) && ind[(m - 1) / 2]) c -= 1;
        c /= 2;
        if (c > mx) { mx = c; recs[cnt++] = (uint32_t)c; }
    }
    free(g);
    free(ind);
    free(R_recs);
    R_recs = recs;
    R_cnt = cnt;
    R_M = M;
    return true;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (R_cnt < (size_t)n) {
        size_t M = R_M ? R_M * 2 : 4096;
        if (M > R_MAXM) return 0;
        if (!R_build(M)) return 0;
    }
    return (seq_t)R_recs[n - 1];
}
