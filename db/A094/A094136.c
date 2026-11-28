/*
 * A094136  Values x of smallest positive pair (x,y) satisfying x^2 - 2*y^2 =
 *          -+d, where d=A058529(n).
 * https://oeis.org/A094136
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = x of the smallest positive (x,y), ordered by x+y then x,
 *            with x^2 - 2*y^2 = +-d, d = A058529(n). Computed by sieve for d,
 *            then search over sums x+y
 * Range:     u8 n <= 91, u16 n <= 91, u32 n <= 91, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static uint64_t A094136_d(idx_t n)
{
    uint64_t limit = 64;
    if ((uint64_t)n * 4 > limit) limit = (uint64_t)n * 4;
    for (;;) {
        size_t sz = (size_t)limit + 1;
        unsigned char *good = (unsigned char *)malloc(sz);
        unsigned char *comp = (unsigned char *)malloc(sz);
        if (!good || !comp) {
            if (good) free(good);
            if (comp) free(comp);
            return 1;
        }
        memset(good, 1, sz);
        memset(comp, 0, sz);
        good[0] = 0;
        for (uint64_t i = 2; i <= limit; ++i) {
            if (!comp[i]) {
                if (i * i <= limit)
                    for (uint64_t j = i * i; j <= limit; j += i) comp[j] = 1;
                if (i == 2 || i % 8 == 3 || i % 8 == 5)
                    for (uint64_t m = i; m <= limit; m += i) good[m] = 0;
            }
        }
        uint64_t cnt = 0, res = 0;
        for (uint64_t i = 1; i <= limit; ++i) {
            if (good[i]) {
                ++cnt;
                if (cnt == (uint64_t)n) { res = i; break; }
            }
        }
        free(good);
        free(comp);
        if (res) return res;
        limit *= 2;
    }
}

seq_t a(idx_t n)
{
    uint64_t d = A094136_d(n);
    for (uint64_t s = 2;; ++s) {
        for (uint64_t x = 1; x < s; ++x) {
            uint64_t y = s - x;
            long long v = (long long)(x * x) - 2LL * (long long)(y * y);
            if (v < 0) v = -v;
            if ((uint64_t)v == d) return (seq_t)x;
        }
    }
}
