/*
 * A174965  Length of the n-th run of consecutive terms in A000961.
 * https://oeis.org/A174965
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = length of the n-th maximal run of consecutive integers
 *            all in A000961 (1 and prime powers); computed by a sieve with a
 *            doubling limit
 * Range:     u8 n <= 9987, u16 n <= 9987, u32 n <= 9987, u64 n <= 9987,
 *            u128 n <= 9987, big any n
 * Validated: full, pass, 9987 terms through n = 9987 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n) {
    uint64_t limit = (uint64_t)1 << 18;
    for (;;) {
        unsigned char *comp = (unsigned char *)calloc(limit + 2, 1);
        unsigned char *pp = (unsigned char *)calloc(limit + 2, 1);
        if (!comp || !pp) {
            free(comp);
            free(pp);
            return 0;
        }
        pp[1] = 1;
        for (uint64_t p = 2; p <= limit; p++) {
            if (!comp[p]) {
                if (p * p <= limit) {
                    for (uint64_t j = p * p; j <= limit; j += p) comp[j] = 1;
                }
                uint64_t pw = p;
                while (pw <= limit) {
                    pp[pw] = 1;
                    if (pw > limit / p) break;
                    pw *= p;
                }
            }
        }
        uint64_t count = 0;
        uint64_t i = 1;
        while (i <= limit) {
            if (pp[i]) {
                uint64_t j = i;
                while (j <= limit && pp[j]) j++;
                if (j > limit) break;
                count++;
                if (count == (uint64_t)n) {
                    free(comp);
                    free(pp);
                    return (seq_t)(j - i);
                }
                i = j;
            } else {
                i++;
            }
        }
        free(comp);
        free(pp);
        limit *= 2;
    }
}
