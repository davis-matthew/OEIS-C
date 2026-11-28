/*
 * A398493  Number of increasing 3-term arithmetic progressions in an n^5
 *          hypercube.
 * https://oeis.org/A398493
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   even n: 16((n/2)^10 - (n/2)^5); odd n: with r = (n^2+1)/2, (r^5 - n^5)/2 =
 *            ((n-1)/2)^2 * Sum_{i=0..4} r^i n^(4-i) (exact mod 2^w)
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 13, u64 n <= 128,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N % 2 == 0) {
        seq_t m = (seq_t)(N / 2), m5 = m * m * m * m * m;
        return (seq_t)16 * (m5 * m5 - m5);
    }
    seq_t r = (seq_t)((N * N + 1) / 2), nn = (seq_t)N, h = (seq_t)((N - 1) / 2);
    seq_t s = 0, rp = 1;
    for (int i = 0; i <= 4; i++) {
        seq_t t = rp;
        for (int j = 0; j < 4 - i; j++) t *= nn;
        s += t;
        rp *= r;
    }
    return h * h * s;
}
