/*
 * A345002  Numbers k such that A345001(k)/A342001(k) is a positive natural
 *          number and a divisor of k.
 * https://oeis.org/A345002
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th k >= 2 such that A345001(k)/A342001(k) is a positive
 *            integer dividing k, where A345001(k)=sigma(k)+k'-2k,
 *            A342001(k)=k'/(k/rad(k)); found by a cached segmented sieve
 *            search
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 8, u64 n <= 8, u128 n <= 8,
 *            big any n
 * Validated: partial, pass, 8 terms through n = 8 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define SEGSZ (1u << 18)
#define MAXT 128

static uint64_t g_terms[MAXT];
static int g_cnt = 0;
static uint64_t g_next = 2;
static uint64_t *g_pr = NULL;
static size_t g_prn = 0;
static uint64_t g_prlim = 0;

static void ensure_primes(uint64_t lim)
{
    if (lim <= g_prlim) return;
    uint64_t L = lim * 2 + 1000;
    char *comp = (char *)calloc((size_t)L + 1, 1);
    free(g_pr);
    g_pr = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)L / 2 + 10));
    g_prn = 0;
    for (uint64_t i = 2; i <= L; i++) {
        if (!comp[i]) {
            g_pr[g_prn++] = i;
            for (uint64_t j = i * i; j <= L; j += i) comp[j] = 1;
        }
    }
    free(comp);
    g_prlim = L;
}

seq_t a(idx_t n)
{
    static uint64_t *rem = NULL, *sig = NULL, *der = NULL, *rad = NULL;
    if (!rem) {
        rem = (uint64_t *)malloc(sizeof(uint64_t) * SEGSZ);
        sig = (uint64_t *)malloc(sizeof(uint64_t) * SEGSZ);
        der = (uint64_t *)malloc(sizeof(uint64_t) * SEGSZ);
        rad = (uint64_t *)malloc(sizeof(uint64_t) * SEGSZ);
    }
    while ((idx_t)g_cnt < n && g_cnt < MAXT) {
        uint64_t lo = g_next, hi = lo + SEGSZ; /* [lo, hi) */
        uint64_t s = 1;
        while (s * s < hi) s++;
        ensure_primes(s + 1);
        for (uint32_t i = 0; i < SEGSZ; i++) {
            rem[i] = lo + i; sig[i] = 1; der[i] = 0; rad[i] = 1;
        }
        for (size_t pi = 0; pi < g_prn; pi++) {
            uint64_t p = g_pr[pi];
            if (p * p >= hi) break;
            uint64_t m = ((lo + p - 1) / p) * p;
            for (; m < hi; m += p) {
                uint32_t id = (uint32_t)(m - lo);
                uint64_t t = rem[id];
                uint64_t e = 0, term = 1, pk = 1;
                while (t % p == 0) {
                    t /= p; e++;
                    pk *= p; term += pk;
                }
                rem[id] = t;
                sig[id] *= term;
                der[id] += e * (m / p);
                rad[id] *= p;
            }
        }
        for (uint32_t i = 0; i < SEGSZ; i++) {
            uint64_t k = lo + i;
            uint64_t r = rem[i];
            if (r > 1) {
                sig[i] *= (r + 1);
                der[i] += k / r;
                rad[i] *= r;
            }
            uint64_t sg = sig[i], d = der[i];
            if (sg + d <= 2 * k) continue;
            uint64_t A = sg + d - 2 * k;
            uint64_t B = d / (k / rad[i]);
            if (B == 0 || A % B != 0) continue;
            uint64_t q = A / B;
            if (q == 0 || k % q != 0) continue;
            if (g_cnt < MAXT) g_terms[g_cnt++] = k;
        }
        g_next = hi;
    }
    if (n < 1 || (idx_t)n > (idx_t)g_cnt) return (seq_t)0;
    return (seq_t)g_terms[n - 1];
}
