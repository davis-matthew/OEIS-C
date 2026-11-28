/*
 * A179212  First differences of A179211.
 * https://oeis.org/A179212
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A008966(2*n+2) + A008966(2*n+1) - A008966(n)
 * Range:     i8 n <= 102, i16 n <= 102, i32 n <= 102, i64 n <= 102,
 *            i128 n <= 102, big any n
 * Validated: partial, pass, 102 terms through n = 102 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A179212_sqfree(idx_t n)
{
    if (n < 2)
        return 1;
    idx_t t = n;
    for (idx_t i = 2; i <= t / i; ++i) {
        if (t % i == 0) {
            int e = 0;
            do {
                t /= i;
                ++e;
            } while (t % i == 0);
            if (e > 1)
                return 0;
        }
    }
    return 1;
}

seq_t a(idx_t n)
{
    int r = A179212_sqfree(2 * n + 2) + A179212_sqfree(2 * n + 1) - A179212_sqfree(n);
    return (seq_t)r;
}
