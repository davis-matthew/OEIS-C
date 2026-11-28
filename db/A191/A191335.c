/*
 * A191335  Decimal expansion of sum{(1/3)^A005652(k): k>=1}.
 * https://oeis.org/A191335
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, cons
 * Formula:   decimal expansion of Sum_{m in A005652, m <= 199} (1/3)^m, with
 *            m in A005652 iff m + floor(sqrt(5*m^2)) is odd. The sum stops at
 *            199 because the OEIS digits come from a truncated sum. Digits
 *            are found by multi-precision long division in base 10^9, with
 *            guard limbs
 * Range:     u8 n <= 100, u16 n <= 100, u32 n <= 100, u64 n <= 100,
 *            u128 n <= 100, big any n
 * Validated: partial, pass, 100 terms through n = 100 (2026-11-21)
 * Helpers:   isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/isqrt_u64.h"

static bool a191335_in_seq(uint64_t m) {
    return ((m + isqrt_u64(5 * m * m)) & 1) == 1;
}

seq_t a(idx_t n) {
    const uint32_t B = 1000000000u;
    const uint64_t MMAX = 199;
    size_t L = (size_t)((n + 8) / 9) + 8;
    uint32_t *x = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *s = (uint32_t *)calloc(L, sizeof(uint32_t));
    size_t j;
    uint64_t m;

    /* x = 1/3 */
    {
        uint64_t rem = 1;
        for (j = 0; j < L; j++) {
            uint64_t cur = rem * B;
            x[j] = (uint32_t)(cur / 3);
            rem = cur % 3;
        }
    }
    for (m = 1; m <= MMAX; m++) {
        if (a191335_in_seq(m)) {
            uint32_t carry = 0;
            for (j = L; j-- > 0;) {
                uint64_t v = (uint64_t)s[j] + x[j] + carry;
                if (v >= B) { v -= B; carry = 1; } else carry = 0;
                s[j] = (uint32_t)v;
            }
        }
        /* x /= 3 */
        {
            uint64_t rem = 0;
            for (j = 0; j < L; j++) {
                uint64_t cur = rem * B + x[j];
                x[j] = (uint32_t)(cur / 3);
                rem = cur % 3;
            }
        }
    }
    {
        size_t li = (size_t)((n - 1) / 9);
        unsigned pos = (unsigned)((n - 1) % 9);
        uint32_t div = 1;
        unsigned t;
        unsigned d;
        for (t = 0; t < 8 - pos; t++) div *= 10;
        d = (unsigned)((s[li] / div) % 10);
        free(x);
        free(s);
        return (seq_t)d;
    }
}
