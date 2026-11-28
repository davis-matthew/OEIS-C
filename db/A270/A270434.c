/*
 * A270434  a(n) = A270432(n) - A270433(n).
 * https://oeis.org/A270434
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A270432(n) - A270433(n) = n - 2*Sum_{k=2..n} d(k), where
 *            d(k) = (A048673(k) - A064216(k)) mod 2. Computed with a sieve
 *            and prefix sums
 * Range:     i8 n <= 9857, i16 n <= 35000, i32 n <= 35000, i64 n <= 35000,
 *            i128 n <= 35000, big any n
 * Validated: full, pass, 35000 terms through n = 35000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint32_t *A270434_pre = NULL;
static uint64_t A270434_cap = 0;

static bool A270434_isp(uint64_t x)
{
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint64_t d = 3; d <= x / d; d += 2)
        if (x % d == 0) return false;
    return true;
}

static void A270434_build(uint64_t N)
{
    uint32_t *lp = (uint32_t *)calloc(N + 1, sizeof(uint32_t));
    uint8_t *g = (uint8_t *)calloc(N + 1, 1);
    uint32_t *pre = (uint32_t *)calloc(N + 1, sizeof(uint32_t));
    uint32_t *pr = (uint32_t *)malloc((N / 2 + 16) * sizeof(uint32_t));
    uint64_t np = 0, i, j;
    if (!lp || !g || !pre || !pr) { free(lp); free(g); free(pre); free(pr); return; }
    for (i = 2; i <= N; i++) {
        if (lp[i] == 0) { lp[i] = (uint32_t)i; pr[np++] = (uint32_t)i; }
        for (j = 0; j < np && pr[j] <= lp[i] && i * pr[j] <= N; j++)
            lp[i * pr[j]] = pr[j];
    }
    for (j = 0; j < np; j++) {
        uint64_t q;
        if (j + 1 < np) q = pr[j + 1];
        else { q = pr[j] + 1; while (!A270434_isp(q)) q++; }
        g[pr[j]] = (uint8_t)(q % 4);
    }
    g[1] = 1;
    uint32_t s = 0;
    for (i = 2; i <= N; i++) {
        if (lp[i] != i) g[i] = (uint8_t)((g[i / lp[i]] * g[lp[i]]) % 4);
        unsigned pa = (g[i] == 1) ? 1u : 0u;
        unsigned pb = (i % 3 != 2) ? 1u : 0u;
        s += pa ^ pb;
        pre[i] = s;
    }
    free(lp); free(g); free(pr);
    free(A270434_pre);
    A270434_pre = pre;
    A270434_cap = N;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if ((uint64_t)n > A270434_cap) {
        uint64_t N = (uint64_t)n;
        if (N < 2 * A270434_cap) N = 2 * A270434_cap;
        if (N < 4096) N = 4096;
        A270434_build(N);
        if ((uint64_t)n > A270434_cap) A270434_build((uint64_t)n);
        if ((uint64_t)n > A270434_cap) return (seq_t)0;
    }
    return (seq_t)n - (seq_t)2 * (seq_t)A270434_pre[n];
}
