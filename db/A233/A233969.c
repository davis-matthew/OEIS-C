/*
 * A233969  Partial sums of A006950.
 * https://oeis.org/A233969
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A006950(k), where sum_{k>=0} A006950(k) x^k
 *            = Product_{k>=1} (1 + x^(2k-1)) / (1 - x^(2k)); computed as
 *            partitions into parts not congruent to 2 mod 4, then
 *            prefix-summed
 * Range:     u8 n <= 15, u16 n <= 44, u32 n <= 141, u64 n <= 492,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A233969_memo = 0;
static idx_t A233969_cap = 0;

seq_t a(idx_t n) {
    if (n >= A233969_cap) {
        idx_t newcap = n + 1;
        if (newcap < 2 * A233969_cap) newcap = 2 * A233969_cap;
        if (newcap < 64) newcap = 64;
        seq_t *f = mem_new(seq_t, (size_t)newcap);
        f[0] = 1;
        for (idx_t k = 1; k < newcap; k++) {
            if (k % 4 == 2) continue;
            for (idx_t i = k; i < newcap; i++) {
                f[i] += f[i - k];
            }
        }
        /* prefix sums */
        for (idx_t i = 1; i < newcap; i++) {
            f[i] += f[i - 1];
        }
        if (A233969_memo) mem_free(A233969_memo);
        A233969_memo = f;
        A233969_cap = newcap;
    }
    return A233969_memo[n];
}
