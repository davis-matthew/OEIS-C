/*
 * A325497  Difference sequence of A325422.
 * https://oeis.org/A325497
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A325422(n+1) - A325422(n); A325422 is the sorted set of
 *            2x+1 and 3x+1 over x not in A325422 (x>=1). Computed by a sieve
 *            with a doubling limit
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    size_t L = 256;
    for (;;) {
        unsigned char *cov = (unsigned char *)calloc(L + 1, 1);
        if (!cov) exit(EXIT_FAILURE);
        for (size_t x = 1; x <= L; ++x) {
            if (!cov[x]) {
                if (2 * x + 1 <= L) cov[2 * x + 1] = 1;
                if (3 * x + 1 <= L) cov[3 * x + 1] = 1;
            }
        }
        uint64_t cnt = 0;
        size_t prev = 0;
        for (size_t v = 1; v <= L; ++v) {
            if (cov[v]) {
                ++cnt;
                if (cnt == (uint64_t)n) prev = v;
                else if (cnt == (uint64_t)n + 1) {
                    free(cov);
                    return (seq_t)(v - prev);
                }
            }
        }
        free(cov);
        L *= 2;
    }
}
