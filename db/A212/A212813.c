/*
 * A212813  Number of steps for n to reach 8 under iteration of the map i ->
 *          A036288(i), or -1 if 8 is never reached.
 * https://oeis.org/A212813
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = number of iterations of i -> A036288(i) = 1 + sum_{p^k ||
 *            i} p*k needed to go from n to 8; a(n) = -1 for n <= 6 (iteration
 *            stalls at 1 or 6). Computed by direct iteration
 * Range:     i8 n <= 10000, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A036288_f(uint64_t n)
{
    uint64_t s = 1;
    uint64_t p;
    for (p = 2; p * p <= n; p += (p == 2 ? 1 : 2)) {
        while (n % p == 0) {
            s += p;
            n /= p;
        }
    }
    if (n > 1) s += n;
    return s;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    long long count = 0;
    long long guard = 0;
    while (m != 8) {
        if (m <= 6) return (seq_t)(-1);
        m = A036288_f(m);
        count++;
        if (++guard > 100000000LL) return (seq_t)(-1);
    }
    return (seq_t)count;
}
