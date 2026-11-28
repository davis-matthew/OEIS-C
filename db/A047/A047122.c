/*
 * A047122  T(n,n), array T as in A047120.
 * https://oeis.org/A047122
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n), T(h,k) = number of up/right lattice paths
 *            (0,0)->(h,k) touching y=x/4 only at lattice points; T(h,k) =
 *            T(h-1,k) + T(h,k-1), where the up step into (h,k) is excluded
 *            when h mod 4 != 0 and floor(h/4) = k-1; T(0,0) = 1
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 17, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *cur = mem_new(seq_t, (size_t)n + 1);
    if (!cur) return (seq_t)0;
    for (idx_t i = 0; i <= n; ++i) {
        for (idx_t j = 0; j <= n; ++j) {
            if (i == 0 && j == 0) {
                cur[0] = (seq_t)1;
                continue;
            }
            seq_t val = (i > 0) ? cur[j] : (seq_t)0;
            if (j > 0) {
                bool_dummy:;
                int allow = 1;
                if (i % 4 != 0 && (i / 4) == j - 1) allow = 0;
                if (allow) val += cur[j - 1];
            }
            cur[j] = val;
        }
    }
    seq_t result = cur[n];
    mem_free(cur);
    return result;
}
