/*
 * A349042  Triangle read by rows in which row n >= 1 lists the count of 0's,
 *          ..., k's in all previous terms in the triangle. T(0,0) = 0, k is
 *          from [0..A049820(n)].
 * https://oeis.org/A349042
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   row 0 = {0}; for r >= 1 row r has A049820(r)+1 = r - d(r) + 1
 *            terms, where d = number of divisors. Each term T(r,k) = number
 *            of k's among all earlier terms of the flattened triangle.
 *            Computed by direct simulation with a count table
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 90 (2026-11-21)
 * Helpers:   mem, num_divisors
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"
#include "../utils/num_divisors.h"

seq_t a(idx_t n)
{
    size_t size = (size_t)n + 3;
    seq_t *cnt = mem_new(seq_t, size);
    idx_t idx = 0;
    seq_t result = 0;

    for (idx_t r = 0; ; r++) {
        idx_t len;
        if (r == 0) {
            len = 1;
        } else {
            len = r - (idx_t)num_divisors((uint64_t)r) + 1;
        }
        for (idx_t k = 0; k < len; k++) {
            seq_t term = cnt[(size_t)k];
            if (idx == n) {
                result = term;
                mem_free(cnt);
                return result;
            }
            cnt[(size_t)(long long)term]++;
            idx++;
        }
    }
}
