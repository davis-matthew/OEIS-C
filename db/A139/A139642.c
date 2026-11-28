/*
 * A139642  Irregular triangle where row n gives the congruence (mod 4N) for
 *          the primes represented by the quadratic form x^2+Ny^2, where
 *          N=A000926(n) is a convenient number.
 * https://oeis.org/A139642
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  fini, nonn, tabf
 * Formula:   search. For the n-th idoneal number N (A000926), row N lists, in
 *            increasing order, the residues r mod 4N for which primes p == r
 *            (mod 4N) are represented by x^2+N*y^2; the code finds them as
 *            the values of x^2+N*y^2 mod 4N. Rows are concatenated
 * Range:     u8 n <= 227, u16 n <= 1126, u32 n <= 1126, u64 n <= 1126,
 *            u128 n <= 1126, big any n
 * Validated: full, pass, 1126 terms through n = 1126 (2026-11-26)
 * Helpers:   gcd_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/gcd_u64.h"

static bool A139642_idoneal(uint64_t n)
{
    uint64_t k;
    for (k = 1; 3 * k * k <= n; k++) {
        uint64_t m = n + k * k;
        uint64_t a;
        for (a = 2 * k + 1; a * a < m; a++) {
            if (m % a) continue;
            {
                uint64_t c = m / a;
                if (gcd_u64(gcd_u64(a, 2 * k), c) == 1) return false;
            }
        }
    }
    return true;
}

static bool A139642_isprime(uint64_t r)
{
    uint64_t d;
    if (r < 2) return false;
    for (d = 2; d * d <= r; d++) if (r % d == 0) return false;
    return true;
}

static bool A139642_issq(uint64_t v)
{
    uint64_t s = 0;
    while (s * s < v) s++;
    return s * s == v;
}

#define A139642_MAXT 60000

seq_t a(idx_t n)
{
    static uint16_t terms[A139642_MAXT];
    static size_t count = 0;
    static bool built = false;
    if (n == 0) return (seq_t)0;
    if (!built) {
        uint64_t N;
        built = true;
        for (N = 1; N <= 2000; N++) {
            uint64_t M, x, y, i, j;
            static unsigned char mark[8200];
            static uint32_t sq[8200], tq[8200];
            static unsigned char seen1[8200], seen2[8200];
            size_t ns = 0, nt = 0;
            if (!A139642_idoneal(N)) continue;
            M = 4 * N;
            for (i = 0; i < M; i++) { mark[i] = 0; seen1[i] = 0; seen2[i] = 0; }
            for (x = 0; x < M; x++) {
                uint64_t s = (x * x) % M;
                if (!seen1[s]) { seen1[s] = 1; sq[ns++] = (uint32_t)s; }
                s = (N * x % M) * x % M;
                if (!seen2[s]) { seen2[s] = 1; tq[nt++] = (uint32_t)s; }
            }
            for (i = 0; i < ns; i++)
                for (j = 0; j < nt; j++)
                    mark[(sq[i] + tq[j]) % M] = 1;
            for (i = 1; i < M; i++) {
                bool ok = false;
                if (gcd_u64(i, M) == 1) {
                    ok = mark[i] != 0;
                } else if (A139642_isprime(i)) {
                    for (y = 0; N * y * y <= i; y++) {
                        if (A139642_issq(i - N * y * y)) { ok = true; break; }
                    }
                }
                if (ok && count < A139642_MAXT) terms[count++] = (uint16_t)i;
            }
        }
    }
    if ((size_t)n > count) return (seq_t)0;
    return (seq_t)terms[(size_t)(n - 1)];
}
