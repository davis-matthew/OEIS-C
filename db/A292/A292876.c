/*
 * A292876  Irregular table whose n-th row lists all k such that A039654(k) =
 *          prime(n).
 * https://oeis.org/A292876
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   irregular table; row n lists, in increasing order, all k >= 2
 *            with A039654(k) = prime(n), where A039654(k) is the prime
 *            reached by iterating x -> sigma(x)-1. Computed by a sieve up to
 *            a doubling limit L, which finds the reached prime of every k <=
 *            L
 * Range:     u8 n <= 56, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"

static uint64_t A292876_sigma_td(uint64_t m)
{
    uint64_t s = 0;
    for (uint64_t d = 1; d * d <= m; ++d) {
        if (m % d == 0) {
            s += d;
            uint64_t e = m / d;
            if (e != d) s += e;
        }
    }
    return s;
}

seq_t a(idx_t n)
{
    uint64_t L = 256;
    for (;;) {
        uint64_t *sg = (uint64_t *)malloc((L + 1) * sizeof(uint64_t));
        uint64_t *r = (uint64_t *)malloc((L + 1) * sizeof(uint64_t));
        uint64_t *cnt = (uint64_t *)malloc((L + 1) * sizeof(uint64_t));
        if (!sg || !r || !cnt) { free(sg); free(r); free(cnt); return (seq_t)0; }
        for (uint64_t i = 0; i <= L; ++i) { sg[i] = 0; r[i] = 0; cnt[i] = 0; }
        for (uint64_t d = 1; d <= L; ++d)
            for (uint64_t m = d; m <= L; m += d) sg[m] += d;

        for (uint64_t k = L; k >= 2; --k) {
            if (sg[k] == k + 1) { r[k] = k; continue; }   /* prime */
            uint64_t x = sg[k] - 1;
            int it = 0;
            uint64_t res = 0;
            while (it < 1000) {
                if (x <= L) { res = r[x]; break; }
                if (is_prime_u64(x)) { res = x; break; }
                uint64_t nx = A292876_sigma_td(x) - 1;
                if (nx == x) break;
                x = nx;
                ++it;
            }
            r[k] = res;
        }
        for (uint64_t k = 2; k <= L; ++k)
            if (r[k] >= 2 && r[k] <= L) cnt[r[k]]++;

        uint64_t cum = 0;
        uint64_t target = (uint64_t)n;
        for (uint64_t p = 2; p <= L; ++p) {
            if (cnt[p] == 0) continue;
            if (cum + cnt[p] >= target) {
                uint64_t j = target - cum;
                uint64_t c = 0;
                for (uint64_t k = 2; k <= p; ++k) {
                    if (r[k] == p) {
                        if (++c == j) {
                            free(sg); free(r); free(cnt);
                            return (seq_t)k;
                        }
                    }
                }
            }
            cum += cnt[p];
        }
        free(sg); free(r); free(cnt);
        L *= 2;
    }
}
