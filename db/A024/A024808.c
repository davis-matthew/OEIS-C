/*
 * A024808  a(n) = position of 5 + n^2 in A004432.
 * https://oeis.org/A024808
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of terms of A004432 that are <= n^2 + 5 (sieve of
 *            sums of 3 distinct nonzero squares)
 * Range:     u8 n <= 19, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n * (uint64_t)n + 5;
    unsigned char *mark = (unsigned char *)calloc((size_t)(N + 1), 1);
    uint64_t x, y, z, v, cnt = 0;
    if (!mark) return 0;
    for (x = 1; x * x + (x + 1) * (x + 1) + (x + 2) * (x + 2) <= N; x++) {
        for (y = x + 1; x * x + y * y + (y + 1) * (y + 1) <= N; y++) {
            uint64_t base = x * x + y * y;
            for (z = y + 1; base + z * z <= N; z++) {
                mark[base + z * z] = 1;
            }
        }
    }
    for (v = 0; v <= N; v++) if (mark[v]) cnt++;
    free(mark);
    return (seq_t)cnt;
}
