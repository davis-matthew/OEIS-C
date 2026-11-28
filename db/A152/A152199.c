/*
 * A152199  Trajectory of 7 under the map m -> A082010(m).
 * https://oeis.org/A152199
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 7, a(n) = A082010(a(n-1)), where A082010(m) = m/2 if m is
 *            even, otherwise floor(8*m/5)+1; the trajectory is kept exactly (bignum,
 *            resumed from the previous call)
 * Range:     u8 n <= 20, u16 n <= 93, u32 n <= 419, u64 n <= 1310,
 *            u128 n <= 2575, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/bignum.h"

static bn A152199_v = {0};
static idx_t A152199_n = 0;

seq_t a(idx_t n)
{
    if (A152199_n == 0 || n < A152199_n) { bn_set_u64(&A152199_v, 7); A152199_n = 1; }
    while (A152199_n < n) {
        bn *v = &A152199_v;
        if (v->n == 0 || (v->d[0] & 1) == 0) bn_shr(v, 1);
        else { bn_mul_u32(v, 8); bn_divmod_u32(v, 5); bn_add_u64(v, 1); }
        A152199_n++;
    }
    return bn_to_seq(&A152199_v);
}
