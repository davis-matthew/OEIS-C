/*
 * A224326  Number of partitions of n into 3 distinct triangular numbers.
 * https://oeis.org/A224326
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of partitions of n into 3 distinct triangular
 *            numbers
 * Range:     u8 n <= 139, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big n <= 8135
 * Validated: full, timeout, 8136 terms through n = 8135 (2026-11-20)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    /* allocate result array */
    seq_t *res = mem_new(seq_t, (size_t)(n + 1));
    if (!res) return 0; /* allocation failure, return 0 as safe fallback */

    for (idx_t i = 0; ; ++i) {
        seq_t Ti = (seq_t)i * (i + 1) / 2;
        if (Ti > n) break;           /* further i only increase Ti */

        for (idx_t j = i + 1; ; ++j) {
            seq_t Tj = (seq_t)j * (j + 1) / 2;
            if (Ti + Tj > n) break;   /* further j only increase Tj */

            for (idx_t k = j + 1; ; ++k) {
                seq_t Tk = (seq_t)k * (k + 1) / 2;
                seq_t sum = Ti + Tj + Tk;
                if (sum > n) break;    /* further k only increase Tk */
                res[(size_t)sum] += 1; /* count this partition */
            }
        }
    }

    seq_t result = res[(size_t)n];
    mem_free(res);
    return result;
}
