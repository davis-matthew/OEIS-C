/*
 * A217213  2*A002740(n).
 * https://oeis.org/A217213
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*A002740(n) = (n-2)*binomial(2n-2, n-2) for n >= 3;
 *            a(0)=a(1)=a(2)=0
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 16, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 27 (2026-11-21)
 * Helpers:   gcd_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd_u64.h"

seq_t a(idx_t n) {
    if (n < 3) return 0;
    uint64_t N = 2 * (uint64_t)n - 2;
    uint64_t k = (uint64_t)n - 2;
    seq_t r = 1;
    uint64_t i;
    for (i = 1; i <= k; i++) {
        uint64_t num = N - k + i;
        uint64_t den = i;
        uint64_t rm = (uint64_t)(long long)(r % (seq_t)den);
        uint64_t g = gcd_u64(den, rm);
        r /= (seq_t)g;
        den /= g;
        r *= (seq_t)(num / den);
    }
    return r * (seq_t)k;
}
