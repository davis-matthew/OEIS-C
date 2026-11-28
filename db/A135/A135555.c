/*
 * A135555  Prime sums of digits of the terms in A135554.
 * https://oeis.org/A135555
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn, base
 * Formula:   a(n) = A007953(A135554(n)); search over m^4 with prime digit
 *            sum, output the digit sum of the n-th such m^4
 * Range:     u8 n <= 1, u16 n <= 5, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 67 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static bool A135555_small_prime(long long s) {
    if (s < 2) return false;
    for (long long d = 2; d * d <= s; ++d)
        if (s % d == 0) return false;
    return true;
}

static seq_t A135555_digsum(seq_t v) {
    seq_t s = 0;
    while (v > 0) {
        s += v % 10;
        v /= 10;
    }
    return s;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t m = 0;
    if (n == 0) return 0;
    for (;;) {
        ++m;
        seq_t k = m * m * m * m;
        seq_t s = A135555_digsum(k);
        if (A135555_small_prime((long long)s)) {
            ++count;
            if (count == n) return s;
        }
    }
}
