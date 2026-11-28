/*
 * A280730  Partial sums of A278742.
 * https://oeis.org/A280730
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = Sum_{k=1..n} A278742(k); with m = floor(n/17), r = n mod
 *            17: a(n) = 10^(4m) - 1 + 10^(4m)*P(r), P(r) = sum of the first r
 *            terms of the 17-term base block
 *            1,2,3,10,11,12,20,30,100,110,200,300,1000,1100,2000,2100,3000
 * Range:     u8 n <= 9, u16 n <= 19, u32 n <= 37, u64 n <= 37, u128 n <= 37,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 37 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A280730_p10(idx_t e) {
    seq_t r = 1;
    while (e) {
        r *= 10;
        e--;
    }
    return r;
}

seq_t a(idx_t n) {
    static const unsigned P[17] = {0, 1, 3, 6, 16, 27, 39, 59, 89, 189, 299, 499, 799, 1799, 2899, 4899, 6999};
    idx_t m = n / 17;
    idx_t r = n % 17;
    seq_t p = A280730_p10(4 * m);
    return p - 1 + p * (seq_t)P[r];
}
