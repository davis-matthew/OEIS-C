/*
 * A271825  Triangle read by rows: T(n,m) =
 *          (-1)^(n-m-1)*m*binomial(2*n-3*m-1,n-m-1)/(n-m), T(n,n)=1.
 * https://oeis.org/A271825
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,n) = 1; T(n,m) = (-1)^(n-m-1) m C(2n-3m-1, n-m-1)/(n-m), C(-a,b) = (-1)^b C(a+b-1,b) (exact)
 * Range:     i8 n <= 28, i16 n <= 78, i32 n <= 231, i64 n <= 703,
 *            i128 n <= 2485, big any n
 * Validated: full, pass, 5050 terms through n = 5050 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static void binom(bn *x, uint64_t m, uint64_t k)
{
    if (k > m) { bn_set_u64(x, 0); return; }
    if (k > m - k) k = m - k;
    bn_set_u64(x, 1);
    for (uint64_t i = 1; i <= k; i++) { bn_mul_u64(x, m - k + i); bn_divmod_u32(x, (uint32_t)i); }
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 1;
    while (n * (n + 1) / 2 < N) n++;
    uint64_t k = N - n * (n - 1) / 2;              /* row n >= 1, k = 1..n */
    uint64_t m = k;
    if (m == n) return 1;
    int64_t top = 2 * (int64_t)n - 3 * (int64_t)m - 1, bot = (int64_t)(n - m - 1);
    int sg = (int)((n - m - 1) & 1);
    bn x = {0};
    if (top >= 0) binom(&x, (uint64_t)top, (uint64_t)bot);
    else { binom(&x, (uint64_t)(-top + bot - 1), (uint64_t)bot); sg ^= (int)(bot & 1); }
    bn_mul_u64(&x, m);
    bn_divmod_u32(&x, (uint32_t)(n - m));
    seq_t v = bn_to_seq(&x);
    bn_free(&x);
    return sg ? (seq_t)0 - v : v;
}
