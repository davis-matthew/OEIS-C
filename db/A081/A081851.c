/*
 * A081851  Consider recurrence b(0) = (2n+1)/4, b(n) = b(0)*ceiling(b(n-1));
 *          sequence gives first integer reached (or -1 if no integer is ever
 *          reached).
 * https://oeis.org/A081851
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   r = 2n+1, m_0 = ceil(r/4), m_(j+1) = ceil(r m_j / 4); a(n) = r m_j / 4 for the
 *            first m_j == 0 (mod 4), -1 if m_j becomes stationary first (exact)
 * Range:     u8 n <= 4, u16 n <= 4, u32 n <= 26, u64 n <= 42, u128 n <= 275,
 *            big any n
 * Validated: full, pass, 9999 terms through n = 10000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    uint64_t r = 2 * (uint64_t)n + 1;
    bn m = {0}, p = {0};
    bn_set_u64(&m, (r + 3) / 4);
    seq_t res;
    for (;;) {
        bn_copy(&p, &m);
        bn_mul_u64(&p, r);                      /* r m */
        if (bn_mod_u32(&m, 4) == 0) { bn_shr(&p, 2); res = bn_to_seq(&p); break; }
        bn_add_u64(&p, 3); bn_shr(&p, 2);       /* ceil(r m / 4) */
        if (bn_cmp(&p, &m) == 0) { res = (seq_t)-1; break; }
        bn_copy(&m, &p);
    }
    bn_free(&m); bn_free(&p);
    return res;
}
