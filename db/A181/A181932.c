/*
 * A181932  A003136(n) mod 2.
 * https://oeis.org/A181932
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A003136(n) mod 2, where A003136 lists the numbers
 *            x^2+x*y+y^2 (x,y >= 0), starting at 0. Computed by a sieve over
 *            (x,y) with a doubling limit
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n) {
    uint64_t L = 1024;
    for (;;) {
        unsigned char *mark = (unsigned char *)calloc((size_t)(L + 1), 1);
        if (!mark) return 0;
        for (uint64_t x = 0; x * x <= L; x++) {
            for (uint64_t y = x; ; y++) {
                uint64_t v = x * x + x * y + y * y;
                if (v > L) break;
                mark[v] = 1;
            }
        }
        uint64_t count = 0;
        for (uint64_t v = 0; v <= L; v++) {
            if (mark[v]) {
                count++;
                if (count == (uint64_t)n) {
                    free(mark);
                    return (seq_t)(v & 1);
                }
            }
        }
        free(mark);
        L *= 2;
    }
}
