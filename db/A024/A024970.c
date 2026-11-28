/*
 * A024970  a(n) = position of 3*n^3 in A003072.
 * https://oeis.org/A024970
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of integers m <= 3*n^3 that are sums of 3 positive
 *            cubes (A003072); computed by a sieve
 * Range:     u8 n <= 8, u16 n <= 44, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 44 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n) {
    if (n < 1) return 0;
    uint64_t lim = 3 * (uint64_t)n * (uint64_t)n * (uint64_t)n;
    unsigned char *mark = (unsigned char *)calloc((size_t)lim + 1, 1);
    uint64_t x, y, z, cnt = 0, i;
    if (!mark) return 0;
    for (x = 1; 3 * x * x * x <= lim; x++) {
        uint64_t x3 = x * x * x;
        for (y = x; x3 + 2 * y * y * y <= lim; y++) {
            uint64_t s2 = x3 + y * y * y;
            for (z = y; ; z++) {
                uint64_t s = s2 + z * z * z;
                if (s > lim) break;
                mark[s] = 1;
            }
        }
    }
    for (i = 0; i <= lim; i++) if (mark[i]) cnt++;
    free(mark);
    return (seq_t)cnt;
}
