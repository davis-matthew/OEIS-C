/*
 * A347956  Dirichlet convolution of A003602 with A069359.
 * https://oeis.org/A347956
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} A003602(d) * A069359(n/d)
 * Range:     u8 n <= 83, u16 n <= 5459, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A003602_a(idx_t n) {
    while ((n & 1) == 0) {
        n >>= 1;
    }
    return (seq_t)((n + 1) >> 1);
}

static seq_t A069359_a(idx_t n)
{
    if (n <= 1)
        return 0;

    seq_t result = 0;
    idx_t m = n;

    if ((m & 1) == 0) {
        result += (seq_t)n / 2;
        while ((m & 1) == 0) m >>= 1;
    }

    for (idx_t p = 3; p <= m / p; p += 2) {
        if (m % p == 0) {
            result += (seq_t)n / p;
            while (m % p == 0) m /= p;
        }
    }

    if (m > 1)
        result += (seq_t)n / m;

    return result;
}

seq_t a(idx_t n) {
    seq_t sum = 0;
    for (idx_t d = 1; d <= n / d; d++) {
        if (n % d == 0) {
            idx_t e = n / d;
            sum += A003602_a(d) * A069359_a(e);
            if (e != d)
                sum += A003602_a(e) * A069359_a(d);
        }
    }
    return sum;
}
