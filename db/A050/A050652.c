/*
 * A050652  Numbers n such that number of primes produced according to rules
 *          stipulated in Honaker's A048853 is 1.
 * https://oeis.org/A050652
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th number m such that A048853(m) = 1 (exactly one prime
 *            obtained by altering one digit of m); found by a linear search
 * Range:     u8 n <= 42, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static unsigned A050652_count(uint64_t m)
{
    uint64_t p10 = 1;
    unsigned cnt = 0;
    uint64_t t = m;
    /* highest power of 10 <= m */
    while (t >= 10) { t /= 10; p10 *= 10; }
    for (uint64_t p = p10; p >= 1; p /= 10) {
        unsigned orig = (unsigned)((m / p) % 10);
        uint64_t base = m - (uint64_t)orig * p;
        for (unsigned nd = 0; nd <= 9; ++nd) {
            if (nd == orig) continue;
            if (p == p10 && nd == 0) continue;
            if (is_prime_u64(base + (uint64_t)nd * p)) {
                ++cnt;
                if (cnt > 1) return cnt;
            }
        }
        if (p == 1) break;
    }
    return cnt;
}

seq_t a(idx_t n)
{
    uint64_t m = 0;
    idx_t found = 0;
    while (found < n) {
        ++m;
        if (A050652_count(m) == 1) ++found;
    }
    return (seq_t)m;
}
