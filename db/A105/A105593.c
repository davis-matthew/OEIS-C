/*
 * A105593  Number of steps for n to join the main line of A003508.
 * https://oeis.org/A105593
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. Let f(m) = m + 1 + (sum of distinct primes p | m with p
 *            < m); A003508 is the orbit of 1 under f. a(n) = least k >= 0
 *            such that f^k(n) is in A003508. Both orbits increase strictly,
 *            so we advance whichever value is smaller until they meet
 * Range:     u8 n <= 99, u16 n <= 99, u32 n <= 99, u64 n <= 99, u128 n <= 99,
 *            big any n
 * Validated: partial, pass, 99 terms through n = 99 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t f_step(uint64_t m)
{
    uint64_t s = 0, x = m, p;
    for (p = 2; p * p <= x; p++) {
        if (x % p == 0) {
            s += p;
            while (x % p == 0) x /= p;
        }
    }
    if (x > 1 && x < m) s += x;
    return m + 1 + s;
}

seq_t a(idx_t n)
{
    uint64_t x = (uint64_t)n;
    uint64_t m = 1;
    uint64_t steps = 0;
    uint64_t guard = 0;
    while (x != m) {
        if (x < m) {
            x = f_step(x);
            steps++;
        } else {
            m = f_step(m);
        }
        if (++guard > 50000000ULL) break;
    }
    return (seq_t)steps;
}
