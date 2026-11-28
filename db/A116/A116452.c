/*
 * A116452  Number of prime factors of A116451(n).
 * https://oeis.org/A116452
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001222(A116451(n)), where A116451 lists the integers
 *            that are neither 2^k nor 3*2^k, in increasing order (found by
 *            search)
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 105 terms through n = 104 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n) {
    uint64_t count = 0;
    uint64_t c = 1;
    uint64_t term = 5;
    while (1) {
        bool p2 = (c & (c - 1)) == 0;
        bool p3 = (c % 3 == 0) && (((c / 3) & ((c / 3) - 1)) == 0);
        if (!p2 && !p3) {
            if (count == (uint64_t)n) { term = c; break; }
            ++count;
        }
        ++c;
    }
    unsigned r = 0;
    uint64_t t = term;
    while (t % 2 == 0) { ++r; t /= 2; }
    for (uint64_t i = 3; i <= t / i; i += 2) {
        while (t % i == 0) { ++r; t /= i; }
    }
    if (t > 1) ++r;
    return (seq_t)r;
}
