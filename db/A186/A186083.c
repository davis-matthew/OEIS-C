/*
 * A186083  Values taken by A161903, sorted and duplicates removed.
 * https://oeis.org/A186083
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th smallest distinct value of A161903(i), i>=0 (rule
 *            110 step on binary expansion of i with a leading 0); computed by
 *            enumeration: m-bit values come exactly from (m-1)-bit i,
 *            deduplicated with a bitmap
 * Range:     u8 n <= 101, u16 n <= 1309, u32 n <= 1309, u64 n <= 1309,
 *            u128 n <= 1309, big any n
 * Validated: full, pass, 1309 terms through n = 1309 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)0;
    idx_t remaining = n - 1; /* terms after the initial 0 */
    for (int m = 2; m < 62; m++) {
        uint64_t half = (uint64_t)1 << (m - 1);
        uint64_t lo = (uint64_t)1 << (m - 2);
        uint64_t mask = (((uint64_t)1) << m) - 1;
        unsigned char *bm = (unsigned char *)calloc((size_t)half, 1);
        if (!bm) return (seq_t)0;
        for (uint64_t i = lo; i < half; i++) {
            uint64_t Lf = i >> 1;
            uint64_t R = i << 1;
            uint64_t v = ((i | R) & ~(Lf & i & R)) & mask;
            bm[v - half] = 1;
        }
        for (uint64_t k = 0; k < half; k++) {
            if (bm[k]) {
                if (--remaining == 0) {
                    free(bm);
                    return (seq_t)(half + k);
                }
            }
        }
        free(bm);
    }
    return (seq_t)0;
}
