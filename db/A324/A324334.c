/*
 * A324334  Numbers d such that A324331(x)=d^2 not only for squarefree
 *          semiprimes x (A006881) but also for x in A324333.
 * https://oeis.org/A324334
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search/sieve: a(n) = n-th d >= 1 such that (x-1)^2 -
 *            phi(x)*sigma(x) = d^2 for some x not a squarefree semiprime
 *            (complement of A324333)
 * Range:     u8 n <= 56, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *g324334_bad = 0;
static size_t g324334_cnt = 0;
static uint64_t g324334_D = 0;

static uint64_t g324334_isqrt(uint64_t x)
{
    uint64_t r = 0, b = (uint64_t)1 << 62;
    while (b > x) b >>= 2;
    while (b) {
        if (x >= r + b) { x -= r + b; r = (r >> 1) + b; }
        else r >>= 1;
        b >>= 2;
    }
    return r;
}

static void g324334_build(uint64_t D)
{
    uint64_t L = 4 * D * (g324334_isqrt(D) + 1) + 1000;
    uint32_t *spf = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    unsigned char *bad = (unsigned char *)calloc((size_t)D + 2, 1);
    uint64_t i, j;
    for (i = 2; i <= L; i++) {
        if (spf[i] == 0) {
            spf[i] = (uint32_t)i;
            if (i * i <= L)
                for (j = i * i; j <= L; j += i)
                    if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    for (i = 2; i <= L; i++) {
        uint64_t m = i, phi = 1, sig = 1;
        int om = 0;
        bool sqf = true;
        while (m > 1) {
            uint64_t p = spf[m], pk = 1, sum = 1;
            int e = 0;
            while (m % p == 0) {
                m /= p;
                e++;
                pk *= p;
                sum += pk;
            }
            om++;
            if (e > 1) sqf = false;
            phi *= (pk / p) * (p - 1);
            sig *= sum;
        }
        if (om == 2 && sqf) continue;
        {
            uint64_t A = (i - 1) * (i - 1), B = phi * sig;
            if (A > B) {
                uint64_t v = A - B;
                uint64_t r = g324334_isqrt(v);
                if (r * r == v && r >= 1 && r <= D) bad[r] = 1;
            }
        }
    }
    free(g324334_bad);
    g324334_bad = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)(D + 1));
    g324334_cnt = 0;
    for (uint64_t d = 1; d <= D; d++)
        if (bad[d]) g324334_bad[g324334_cnt++] = d;
    g324334_D = D;
    free(spf);
    free(bad);
}

seq_t a(idx_t n)
{
    if (g324334_D == 0) g324334_build(64);
    while ((uint64_t)g324334_cnt < (uint64_t)n)
        g324334_build(g324334_D * 2);
    return (seq_t)g324334_bad[(size_t)(n - 1)];
}
