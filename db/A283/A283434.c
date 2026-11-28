/*
 * A283434  Triangle read by rows: T(n,m) is the number of pattern classes in
 *          the (n,m)-rectangular grid with 5 colors and n>=m, two patterns
 *          are in the same class if one of them can be obtained by a
 *          reflection or 180-degree rotation of the other.
 * https://oeis.org/A283434
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,m) = (5^(nm) + 5^(ceil(n/2) m) + 5^(n ceil(m/2)) + 5^ceil(nm/2))/4 (Burnside),
 *            rows n >= 0, m = 0..n (exact)
 * Range:     u8 n <= 7, u16 n <= 8, u32 n <= 13, u64 n <= 25, u128 n <= 42,
 *            big any n
 * Validated: full, pass, 741 terms through n = 740 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

/* Burnside over {identity, row reversal, column reversal, 180-degree turn}:
   T(n,m) = (K^(nm) + K^(ceil(n/2) m) + K^(n ceil(m/2)) + K^ceil(nm/2))/4, K = 5 (exact) */
seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;              /* row n >= 0, k = 0..n */
    const uint64_t K = 5;
    uint64_t m = k;
    bn s = {0}, t = {0};
    bn_pow_u64(&s, K, n * m);
    bn_pow_u64(&t, K, (n + 1) / 2 * m); bn_add(&s, &s, &t);
    bn_pow_u64(&t, K, n * ((m + 1) / 2)); bn_add(&s, &s, &t);
    bn_pow_u64(&t, K, (n * m + 1) / 2); bn_add(&s, &s, &t);
    bn_shr(&s, 2);
    seq_t v = bn_to_seq(&s);
    bn_free(&s); bn_free(&t);
    return v;
}
