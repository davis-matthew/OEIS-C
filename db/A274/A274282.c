/*
 * A274282  Numbers that are a product of distinct numbers in A000285.
 * https://oeis.org/A274282
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th number that is a product of distinct terms of
 *            A000285 (1,4,5,9,14,23,...); computed by a subset-product sieve
 *            with a doubling limit
 * Range:     u8 n <= 24, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    uint64_t L = 1024;
    for (;;) {
        unsigned char *mark = (unsigned char *)calloc((size_t)L + 1, 1);
        uint64_t x = 1, y = 4, t, m, count, i;
        if (!mark) return 0;
        mark[1] = 1;
        /* factors of A000285 greater than 1: 4,5,9,14,... */
        while (y <= L) {
            for (m = L / y; m >= 1; m--) {
                if (mark[m]) mark[m * y] = 1;
            }
            t = x + y;
            x = y;
            y = t;
        }
        count = 0;
        for (i = 1; i <= L; i++) {
            if (mark[i]) {
                count++;
                if ((idx_t)count == n) {
                    free(mark);
                    return (seq_t)i;
                }
            }
        }
        free(mark);
        L *= 2;
    }
}
