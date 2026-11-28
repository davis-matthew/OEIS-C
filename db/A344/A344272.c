/*
 * A344272  a(n) is the least k such that the average number of nonunitary
 *          divisors of {1..k} is >= n.
 * https://oeis.org/A344272
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = least k with Sum_{m=1..k} A048105(m) >= n*k, where
 *            A048105(m) = d(m) - 2^omega(m) is the number of nonunitary
 *            divisors of m. Method: estimate k from the asymptotic average,
 *            check the estimate exactly with Sum_{m<=x} (d(m) - 2^omega(m)) =
 *            D(x) - Sum_{j<=sqrt(x)} mu(j) D(x/j^2), where D is t...
 * Range:     u8 n <= 1, u16 n <= 3, u32 n <= 8, u64 n <= 11, u128 n <= 11,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 11 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

static uint64_t nu_isqrt(uint64_t n)
{
    uint64_t r = (uint64_t)sqrt((double)n);
    while (r > 0 && r * r > n) --r;
    while ((r + 1) * (r + 1) <= n) ++r;
    return r;
}

static int8_t *nu_mu = NULL;
static uint64_t nu_mu_lim = 0;

static void nu_ensure_mu(uint64_t lim)
{
    if (lim <= nu_mu_lim) return;
    if (nu_mu) free(nu_mu);
    nu_mu = (int8_t *)malloc((size_t)lim + 1);
    if (!nu_mu) exit(1);
    uint8_t *comp = (uint8_t *)calloc((size_t)lim + 1, 1);
    uint64_t *pr = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)lim / 2 + 10));
    if (!comp || !pr) exit(1);
    size_t pc = 0;
    nu_mu[0] = 0;
    if (lim >= 1) nu_mu[1] = 1;
    for (uint64_t i = 2; i <= lim; ++i) {
        if (!comp[i]) { pr[pc++] = i; nu_mu[i] = -1; }
        for (size_t j = 0; j < pc; ++j) {
            uint64_t v = i * pr[j];
            if (v > lim) break;
            comp[v] = 1;
            if (i % pr[j] == 0) { nu_mu[v] = 0; break; }
            nu_mu[v] = (int8_t)(-nu_mu[i]);
        }
    }
    free(comp);
    free(pr);
    nu_mu_lim = lim;
}

/* divisor summatory function D(y) = sum_{m<=y} d(m) */
static int64_t nu_D(uint64_t y)
{
    if (y == 0) return 0;
    uint64_t r = nu_isqrt(y);
    uint64_t s = 0;
    for (uint64_t i = 1; i <= r; ++i) s += y / i;
    return (int64_t)(2 * s - r * r);
}

/* T(x) = sum_{m<=x} (d(m) - 2^omega(m)) */
static int64_t nu_T(uint64_t x)
{
    if (x == 0) return 0;
    uint64_t K = nu_isqrt(x);
    nu_ensure_mu(K);
    int64_t S = 0;
    int64_t d = nu_D(x);
    for (uint64_t k = 1; k <= K; ++k) {
        int8_t m = nu_mu[k];
        if (m == 0) continue;
        S += (int64_t)m * nu_D(x / (k * k));
    }
    return d - S;
}

static int64_t nu_g(uint64_t x, int64_t n)
{
    return nu_T(x) - n * (int64_t)x;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    static uint64_t cache_v[64];
    static bool cache_ok[64];
    if (n < 64 && cache_ok[n]) return (seq_t)cache_v[n];

    int64_t nn = (int64_t)n;
    const double PI_ = 3.14159265358979323846;
    const double c = 1.0 - 6.0 / (PI_ * PI_);
    double x = 4.2 * exp((double)n / c);
    if (x < 2.0) x = 2.0;
    for (int it = 0; it < 5; ++it) {
        uint64_t xi = (uint64_t)x;
        if (xi < 2) xi = 2;
        double avg = (double)nu_T(xi) / (double)xi;
        double nx = (double)xi * exp(((double)n - avg) / c);
        if (nx < 2.0) nx = 2.0;
        double diff = fabs(nx - (double)xi);
        x = nx;
        if (diff < (double)xi * 1e-8 + 1.0) break;
    }
    uint64_t xc = (uint64_t)x;
    const uint64_t W = 8000000ULL;
    uint64_t lo = xc > W ? xc - W : 0;
    while (lo > 0 && nu_g(lo, nn) >= 0) lo = lo > W ? lo - W : 0;
    int64_t cur = (lo == 0) ? 0 : nu_g(lo, nn);

    uint64_t plimit = nu_isqrt(2 * xc + 2 * W + (1ULL << 30)) + 2;
    uint8_t *comp = (uint8_t *)calloc((size_t)plimit + 1, 1);
    uint64_t *pr = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)plimit / 2 + 10));
    if (!comp || !pr) exit(1);
    size_t pc = 0;
    for (uint64_t i = 2; i <= plimit; ++i) {
        if (!comp[i]) {
            pr[pc++] = i;
            for (uint64_t j = i * i; j <= plimit; j += i) comp[j] = 1;
        }
    }
    free(comp);

    const size_t SEG = 1u << 18;
    uint64_t *rem = (uint64_t *)malloc(sizeof(uint64_t) * SEG);
    uint32_t *dd = (uint32_t *)malloc(sizeof(uint32_t) * SEG);
    uint32_t *ww = (uint32_t *)malloc(sizeof(uint32_t) * SEG);
    if (!rem || !dd || !ww) exit(1);

    uint64_t s = lo + 1;
    uint64_t result = 0;
    while (!result) {
        for (size_t i = 0; i < SEG; ++i) { rem[i] = s + i; dd[i] = 1; ww[i] = 1; }
        uint64_t e = s + SEG - 1;
        for (size_t pi = 0; pi < pc; ++pi) {
            uint64_t p = pr[pi];
            if (p * p > e) break;
            uint64_t st = ((s + p - 1) / p) * p;
            for (uint64_t m = st; m <= e; m += p) {
                size_t i = (size_t)(m - s);
                uint32_t ex = 0;
                while (rem[i] % p == 0) { rem[i] /= p; ++ex; }
                dd[i] *= ex + 1;
                ww[i] *= 2;
            }
        }
        for (size_t i = 0; i < SEG; ++i) {
            if (rem[i] > 1) { dd[i] *= 2; ww[i] *= 2; }
            cur += (int64_t)dd[i] - (int64_t)ww[i] - nn;
            if (cur >= 0) { result = s + i; break; }
        }
        s += SEG;
    }
    free(pr); free(rem); free(dd); free(ww);

    if (n < 64) { cache_ok[n] = true; cache_v[n] = result; }
    return (seq_t)result;
}
