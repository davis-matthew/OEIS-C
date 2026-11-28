/*
 * A180336  Positive numbers l of the form l = A007913(4*k*m^3 - k^4), where 1
 *          <= k <= 5*l, 1 <= m <= 5*l.
 * https://oeis.org/A180336
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th smallest l = A007913(4*k*m^3 - k^4) with
 *            1<=k,m<=5*l; found by search over coprime (k,m) with limit
 *            doubling (gcd(k,m)=g only scales the value by g^4, so g=1
 *            suffices)
 * Range:     u8 n <= 28, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *g_terms = 0;
static uint64_t g_cnt = 0;
static uint64_t g_L = 0;

static uint64_t a180336_isqrt(uint64_t x) {
    uint64_t r = 0, bit = (uint64_t)1 << 62;
    while (bit > x) bit >>= 2;
    while (bit) {
        if (x >= r + bit) { x -= r + bit; r = (r >> 1) + bit; }
        else r >>= 1;
        bit >>= 2;
    }
    return r;
}

static uint64_t a180336_gcd(uint64_t a, uint64_t b) {
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static void a180336_compute(uint64_t L) {
    uint64_t B = 5 * L, i, j, k, m, np = 0;
    unsigned char *mark = (unsigned char *)calloc(L + 1, 1);
    unsigned char *comp = (unsigned char *)calloc(L + 2, 1);
    uint64_t *pr = (uint64_t *)malloc((L + 2) * sizeof(uint64_t));
    for (i = 2; i <= L; i++) {
        if (!comp[i]) {
            pr[np++] = i;
            for (j = i * i; j <= L; j += i) comp[j] = 1;
        }
    }
    for (k = 1; k <= B; k++) {
        uint64_t k3 = k * k * k;
        for (m = 1; m <= B; m++) {
            uint64_t m3 = m * m * m;
            if (4 * m3 <= k3) continue;
            if (a180336_gcd(k, m) != 1) continue;
            uint64_t r = k * (4 * m3 - k3);
            uint64_t s = 1;
            int ok = 1;
            for (i = 0; i < np; i++) {
                uint64_t p = pr[i];
                if (p * p > r) break;
                if (r % p == 0) {
                    int e = 0;
                    while (r % p == 0) { r /= p; e++; }
                    if (e & 1) {
                        s *= p;
                        if (s > L) { ok = 0; break; }
                    }
                }
            }
            if (!ok) continue;
            if (r > 1) {
                if (i < np || r <= L) {
                    /* loop broke because p*p > r: r is prime (or 1) */
                    s *= r;
                    if (s > L) continue;
                } else {
                    /* all primes <= L removed: r is square or has sqf part > L */
                    uint64_t q = a180336_isqrt(r);
                    if (q * q != r) continue;
                }
            }
            {
                uint64_t mx = k > m ? k : m;
                if (5 * s >= mx) mark[s] = 1;
            }
        }
    }
    free(g_terms);
    g_terms = (uint64_t *)malloc((L + 1) * sizeof(uint64_t));
    g_cnt = 0;
    for (i = 1; i <= L; i++) if (mark[i]) g_terms[g_cnt++] = i;
    g_L = L;
    free(mark); free(comp); free(pr);
}

seq_t a(idx_t n) {
    if (g_L == 0) a180336_compute(64);
    while (g_cnt < (uint64_t)n) a180336_compute(g_L * 2);
    return (seq_t)g_terms[n - 1];
}
