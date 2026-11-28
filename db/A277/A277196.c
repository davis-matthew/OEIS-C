/*
 * A277196  Permutation of natural numbers: a(n) = A107079(A277006(n)).
 * https://oeis.org/A277196
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A107079(A277006(n)) = 1 + #{squarefree k in [1, m-1]}, m
 *            = A277006(n) = A005940(1+A003714(n)); the count is Q(x) =
 *            Sum_{d>=1} mu(d)*floor(x/d^2)
 * Range:     u8 n <= 0, u16 n <= 0, u32 n <= 0, u64 n <= 353, u128 n <= 353,
 *            big any n
 * Validated: full, pass, 354 terms through n = 353 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static unsigned __int128 fibbin_z(idx_t n) {
    uint64_t f[92];
    int k, i;
    uint64_t rem = (uint64_t)n;
    unsigned __int128 result = 0;
    f[0] = 1;
    f[1] = 2;
    k = 2;
    while (k < 92 && f[k - 1] <= rem) {
        f[k] = f[k - 1] + f[k - 2];
        k++;
    }
    for (i = k - 1; i >= 0; i--) {
        result = result * 2;
        if (f[i] <= rem) {
            rem -= f[i];
            result = result + 1;
        }
    }
    return result;
}

static signed char *mu_tab = NULL;
static uint64_t mu_len = 0;

static void mu_build(uint64_t N) {
    signed char *mu = (signed char *)malloc((size_t)N + 1);
    unsigned char *comp = (unsigned char *)calloc((size_t)N + 1, 1);
    uint32_t *pr = (uint32_t *)malloc(sizeof(uint32_t) * ((size_t)N / 2 + 16));
    size_t np = 0;
    uint64_t i;
    if (!mu || !comp || !pr) abort();
    mu[0] = 0;
    if (N >= 1) mu[1] = 1;
    for (i = 2; i <= N; i++) {
        size_t j;
        if (!comp[i]) { pr[np++] = (uint32_t)i; mu[i] = -1; }
        for (j = 0; j < np; j++) {
            uint64_t v = i * pr[j];
            if (v > N) break;
            comp[v] = 1;
            if (i % pr[j] == 0) { mu[v] = 0; break; }
            mu[v] = (signed char)(-mu[i]);
        }
    }
    free(comp);
    free(pr);
    free(mu_tab);
    mu_tab = mu;
    mu_len = N + 1;
}

seq_t a(idx_t n) {
    static uint64_t primes[130];
    static int np = 0;
    if (np == 0) {
        uint64_t c = 2;
        while (np < 130) {
            int ok = 1;
            uint64_t d;
            for (d = 2; d * d <= c; d++) {
                if (c % d == 0) { ok = 0; break; }
            }
            if (ok) primes[np++] = c;
            c++;
        }
    }
    unsigned __int128 z = fibbin_z(n);
    seq_t m = 1;
    int pi = 1;
    while (z > 0) {
        if (z & 1) m *= (seq_t)primes[pi - 1];
        else pi++;
        z >>= 1;
    }
    seq_t x = m - 1;
    if (x < 1) return (seq_t)1;
    /* r = floor(sqrt(x)) by binary search */
    uint64_t lo = 1, hi = ((uint64_t)1) << 40;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if ((seq_t)mid * (seq_t)mid <= x) lo = mid; else hi = mid - 1;
    }
    uint64_t r = lo;
    if (r + 1 > mu_len) {
        uint64_t N = mu_len > 1 ? 2 * (mu_len - 1) : 1024;
        if (N < r) N = r;
        mu_build(N);
    }
    seq_t pos = 0, neg = 0;
    uint64_t d;
    for (d = 1; d <= r; d++) {
        signed char s = mu_tab[d];
        if (s == 0) continue;
        seq_t t = x / ((seq_t)d * (seq_t)d);
        if (s > 0) pos += t; else neg += t;
    }
    return (seq_t)1 + (pos - neg);
}
