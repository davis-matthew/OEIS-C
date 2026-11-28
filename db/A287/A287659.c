/*
 * A287659  Positions of 1 in A287657; complement of A287658.
 * https://oeis.org/A287659
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 2n - A003849(n-1) for n >= 1, where A003849 is the
 *            infinite Fibonacci word 0,1,0,0,1,0,1,0,0,1,
 * Range:     u8 n <= 128, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A287659_fibword(uint64_t p)
{
    uint64_t L[92];
    int cnt = 0;
    uint64_t x = 1, y = 2;
    L[cnt++] = x;
    L[cnt++] = y;
    while (cnt < 91) {
        uint64_t z = x + y;
        x = y;
        y = z;
        L[cnt++] = y;
    }
    while (p >= 2) {
        int k = cnt - 1;
        while (L[k] > p) k--;
        p -= L[k];
    }
    return (unsigned)p;
}

seq_t a(idx_t n)
{
    unsigned b = A287659_fibword((uint64_t)(n - 1));
    return (seq_t)2 * (seq_t)n - (seq_t)b;
}
