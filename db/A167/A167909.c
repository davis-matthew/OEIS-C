/*
 * A167909  Differences between consecutive single (or isolated) numbers
 *          A167706.
 * https://oeis.org/A167909
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A167706(n+1) - A167706(n), where A167706 = isolated
 *            primes union averages of twin prime pairs (computed by sieve)
 * Range:     u8 n <= 96, u16 n <= 96, u32 n <= 96, u64 n <= 96, u128 n <= 96,
 *            big any n
 * Validated: partial, pass, 96 terms through n = 96 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t bound = 200 + 40 * n;
    for (;;) {
        uint8_t *comp = (uint8_t *)calloc((size_t)bound + 3, 1);
        if (!comp) return (seq_t)0;
        comp[0] = 1; comp[1] = 1;
        for (idx_t i = 2; i * i <= bound + 2; ++i) {
            if (!comp[i]) {
                for (idx_t j = i * i; j <= bound + 2; j += i) comp[j] = 1;
            }
        }
        idx_t count = 0;
        idx_t prev = 0;
        for (idx_t m = 2; m <= bound; ++m) {
            bool single = false;
            if (!comp[m]) {
                bool tw = (m >= 3 && !comp[m - 2]) || !comp[m + 2];
                if (!tw) single = true;
            }
            if (!single && m >= 4 && !comp[m - 1] && !comp[m + 1]) single = true;
            if (single) {
                ++count;
                if (count == n) {
                    prev = m;
                } else if (count == n + 1) {
                    free(comp);
                    return (seq_t)(m - prev);
                }
            }
        }
        free(comp);
        bound <<= 1;
    }
}
