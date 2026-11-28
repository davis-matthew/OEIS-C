/*
 * A367113  G.f. satisfies A(x) = 1 + 2*x*A(x) + 2*x^3*A(x)^3.
 * https://oeis.org/A367113
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{k=0..floor(n/3)} 2^(n-2*k) * binomial(n,3*k) *
 *            A001764(k)
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 17, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 26 (2026-11-21)
 * Helpers:   binomial, gcd_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd_u64.h"
#include "../utils/binomial.h"

seq_t a(idx_t n)
{
    seq_t sum = 0;
    seq_t t = 1; /* A001764(k) */
    idx_t k, i;
    for (k = 0; 3 * k <= n; k++) {
        if (k > 0) {
            uint64_t num = (uint64_t)3 * (3 * k - 1) * (3 * k - 2);
            uint64_t den = (uint64_t)2 * k * (2 * k + 1);
            uint64_t g = gcd_u64(num, den);
            num /= g;
            den /= g;
            t /= (seq_t)den;
            t *= (seq_t)num;
        }
        seq_t p = 1;
        for (i = 0; i < n - 2 * k; i++) p *= 2;
        sum += p * binomial(n, 3 * k) * t;
    }
    return sum;
}
