/*
 * A024971  a(n) = position of n^3 + 9 in A003072.
 * https://oeis.org/A024971
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of integers m <= n^3+9 that are a sum of 3
 *            positive cubes (A003072); n^3+9 = n^3+1^3+2^3 is itself in
 *            A003072. Computed by a sieve
 * Range:     u8 n <= 12, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

seq_t a(idx_t n) {
    if (n < 1) return 0;
    uint64_t N = (uint64_t)n;
    uint64_t lim = N * N * N + 9;
    unsigned char *mark = (unsigned char *)calloc((size_t)lim + 1, 1);
    uint64_t x, y, z, cnt = 0;
    if (!mark) return 0;
    for (x = 1; 3 * x * x * x <= lim; x++) {
        uint64_t x3 = x * x * x;
        for (y = x; x3 + 2 * y * y * y <= lim; y++) {
            uint64_t s2 = x3 + y * y * y;
            for (z = y; ; z++) {
                uint64_t s = s2 + z * z * z;
                if (s > lim) break;
                if (!mark[s]) { mark[s] = 1; cnt++; }
            }
        }
    }
    free(mark);
    return (seq_t)cnt;
}
