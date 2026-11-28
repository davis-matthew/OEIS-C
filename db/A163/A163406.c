/*
 * A163406  Numbers n which are not in A163405.
 * https://oeis.org/A163406
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = n-th positive integer not of the form k + (bits
 *            of k) for nonprime k (A018252 with 0 included, as in A163405)
 * Range:     u8 n <= 60, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A163406_isprime(uint64_t m) {
    if (m < 2) return false;
    if (m < 4) return true;
    if (m % 2 == 0) return false;
    for (uint64_t d = 3; d * d <= m; d += 2)
        if (m % d == 0) return false;
    return true;
}

static uint64_t A163406_bits(uint64_t x) {
    uint64_t l = 0;
    if (x == 0) return 1;
    while (x) { l++; x >>= 1; }
    return l;
}

seq_t a(idx_t n) {
    /* A163405 enumerates nonprimes starting at 0: 0,1,4,6,8,... */
    uint64_t m = 0;
    uint64_t v = m + A163406_bits(m);
    uint64_t cnt = 0;
    uint64_t x = 0;
    while (1) {
        x++;
        while (v < x) {
            do { m++; } while (A163406_isprime(m));
            v = m + A163406_bits(m);
        }
        if (x == v) {
            do { m++; } while (A163406_isprime(m));
            v = m + A163406_bits(m);
        } else {
            cnt++;
            if (cnt == (uint64_t)n) return (seq_t)x;
        }
    }
}
