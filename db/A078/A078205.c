/*
 * A078205  a(n) = A078204(n) / A007908(n).
 * https://oeis.org/A078205
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = A078204(n)/A007908(n), where A078204(n) is the smallest
 *            multiple of concat(1..n) starting with concat(n..1). Computed by
 *            a search over the number of appended digits k, using long
 *            division so that A078204(n) itself is never formed
 * Range:     u8 n <= 2, u16 n <= 5, u32 n <= 9, u64 n <= 14, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 17 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static int A078205_digits(idx_t x) {
    int c = 0;
    while (x > 0) { c++; x /= 10; }
    return c ? c : 1;
}

seq_t a(idx_t n)
{
    seq_t L = 0, R = 0;
    for (idx_t i = 1; i <= n; ++i) {
        int d = A078205_digits(i);
        seq_t m = 1;
        for (int t = 0; t < d; ++t) m *= 10;
        L = L * m + (seq_t)i;
    }
    for (idx_t j = n; j > 0; --j) {
        int d = A078205_digits(j);
        seq_t m = 1;
        for (int t = 0; t < d; ++t) m *= 10;
        R = R * m + (seq_t)j;
    }

    seq_t q = R / L;
    seq_t rem = R % L;
    seq_t p10 = 1;
    bool big = false; /* true once 10^k >= L, so r < L <= 10^k always */

    while (1) {
        seq_t r = (rem == 0) ? (seq_t)0 : (L - rem);
        if (big || r < p10) {
            return (rem == 0) ? q : (q + 1);
        }
        seq_t t = rem * 10;
        q = q * 10 + t / L;
        rem = t % L;
        if (p10 >= L) {
            big = true;
        } else {
            p10 *= 10;
            if (p10 >= L) big = true;
        }
    }
}
