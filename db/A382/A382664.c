/*
 * A382664  Partial sums of the exponentially odd numbers (A268335).
 * https://oeis.org/A382664
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{k=1..n} A268335(k); computed by sieving smallest
 *            prime factors and testing for all-odd exponents
 * Range:     u8 n <= 19, u16 n <= 305, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static bool A382664_only_odd_exp(idx_t x, const idx_t *spf)
{
    while (x > 1) {
        idx_t p = spf[x];
        idx_t e = 0;
        do {
            x /= p;
            ++e;
        } while (x % p == 0);
        if ((e & 1u) == 0) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    idx_t bound = n * 2 + 100;
    while (1) {
        idx_t *spf = (idx_t *)malloc((size_t)(bound + 1) * sizeof(idx_t));
        if (!spf) return 0;
        for (idx_t i = 0; i <= bound; ++i) spf[i] = i;
        for (idx_t i = 2; i * i <= bound; ++i) {
            if (spf[i] != i) continue;
            for (idx_t j = i * i; j <= bound; j += i)
                if (spf[j] == j) spf[j] = i;
        }
        seq_t sum = 0;
        idx_t count = 0;
        for (idx_t i = 1; i <= bound && count < n; ++i) {
            if (A382664_only_odd_exp(i, spf)) {
                sum += (seq_t)i;
                ++count;
            }
        }
        free(spf);
        if (count >= n) return sum;
        bound = bound * 2 + 100;
    }
}
