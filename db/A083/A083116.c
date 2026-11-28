/*
 * A083116  Smallest multiple of n using a single digit with multiplicity, or
 *          0 if no such number exists.
 * https://oeis.org/A083116
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   least repdigit d...d (m digits) divisible by n, over d = 1..9; 0 if none (exact)
 * Range:     u8 n <= 11, u16 n <= 12, u32 n <= 16, u64 n <= 22, u128 n <= 46,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

/* for digit d the residues of d...d (m digits) repeat within n steps, so the
   shortest length is found or ruled out by m <= n; shorter wins, then smaller d */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, bm = 0;
    int bd = 0;
    for (int d = 1; d <= 9; d++) {
        uint64_t r = (uint64_t)d % N, m = 1;
        while (r && m < N) { r = (r * 10 + (uint64_t)d) % N; m++; }
        if (r == 0 && (!bd || m < bm)) { bm = m; bd = d; }
    }
    if (!bd) return 0;
    bn v = {0};
    bn_set_u64(&v, 0);
    for (uint64_t i = 0; i < bm; i++) { bn_mul_u32(&v, 10); bn_add_u64(&v, (uint64_t)bd); }
    seq_t r = bn_to_seq(&v);
    bn_free(&v);
    return r;
}
