/*
 * A113678  Sequence array for A078008.
 * https://oeis.org/A113678
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn, tabl
 * Formula:   T(n,k) = A078008(n-k) for 0<=k<=n, read by rows; A078008(m) =
 *            A078008(m-1) + 2*A078008(m-2), A078008(0)=1, A078008(1)=0
 * Range:     u8 n <= 54, u16 n <= 82, u32 n <= 82, u64 n <= 82, u128 n <= 82,
 *            big any n
 * Validated: partial, pass, 83 terms through n = 82 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static seq_t A078008_a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    if (n == 1) return (seq_t)0;

    seq_t a0 = (seq_t)1;
    seq_t a1 = (seq_t)0;
    seq_t cur = (seq_t)0;

    for (idx_t i = 2; i <= n; ++i) {
        cur = a1 + a0 + a0;
        a0 = a1;
        a1 = cur;
    }
    return cur;
}

seq_t a(idx_t n)
{
    idx_t r = (idx_t)((sqrt(8.0 * (double)n + 1.0) - 1.0) / 2.0);
    while (r > 0 && r * (r + 1) / 2 > n) --r;
    while ((r + 1) * (r + 2) / 2 <= n) ++r;
    idx_t k = n - r * (r + 1) / 2;
    return A078008_a(r - k);
}
