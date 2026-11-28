/*
 * A175185  Pisano period of the 6-Fibonacci numbers A005668.
 * https://oeis.org/A175185
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = period of A005668 mod n, where A005668(k) =
 *            6*A005668(k-1) + A005668(k-2), A005668(0) = 0, A005668(1) = 1;
 *            found by iterating the pair until it returns to (0,1) mod n
 * Range:     u8 n <= 120, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    uint64_t m = (uint64_t)n;
    uint64_t x = 0;
    uint64_t y = 1 % m;
    uint64_t target = 1 % m;
    uint64_t count = 0;
    do {
        uint64_t z = (6 * (y % m) + x) % m;
        x = y;
        y = z;
        count++;
    } while (!(x == 0 && y == target));
    return (seq_t)count;
}
