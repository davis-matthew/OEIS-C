/*
 * A024800  a(n) = position of 3*(n^2) in A000408.
 * https://oeis.org/A024800
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of k <= 3*n^2 that are sums of three nonzero
 *            squares (A000408); computed by a sieve
 * Range:     u8 n <= 10, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n) {
    if (n < 1) return 0;
    unsigned long long M = 3ULL * (unsigned long long)n * (unsigned long long)n;
    unsigned char *mark = (unsigned char *)calloc((size_t)M + 1, 1);
    unsigned long long x, y, z, cnt = 0, k;
    if (!mark) return 0;
    for (x = 1; 3 * x * x <= M; x++) {
        for (y = x; x * x + 2 * y * y <= M; y++) {
            unsigned long long s = x * x + y * y;
            for (z = y; s + z * z <= M; z++)
                mark[s + z * z] = 1;
        }
    }
    for (k = 1; k <= M; k++) if (mark[k]) cnt++;
    free(mark);
    return (seq_t)cnt;
}
