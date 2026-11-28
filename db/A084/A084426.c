/*
 * A084426  Twice A082082.
 * https://oeis.org/A084426
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*A082082(n); A082082 computed by simulating the
 *            interval-expansion process (search)
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline uint64_t A084426_gcd64(uint64_t a, uint64_t b)
{
    while (b != 0) {
        uint64_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static seq_t A082082_a(idx_t n)
{
    uint64_t i1 = (uint64_t)n;
    uint64_t i2 = (uint64_t)n;
    uint64_t steps = 0;

    while (i1 > 1) {
        ++i2;
        while (A084426_gcd64(i1, i2) != 1) {
            ++i2;
        }
        uint64_t new_i1 = i1 - 1;
        while (new_i1 > 0 && A084426_gcd64(new_i1, i2) != 1) {
            --new_i1;
        }
        i1 = new_i1;
        ++steps;
    }
    return (seq_t)steps;
}

seq_t a(idx_t n)
{
    return (seq_t)2 * A082082_a(n);
}
