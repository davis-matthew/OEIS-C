/*
 * A163481  Row 0 of A163336 (column 0 of A163334).
 * https://oeis.org/A163481
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A163332(A208665(n)), A208665(0)=0; equivalently with n =
 *            sum d_i*3^i, a(n) = sum_i (2*P_i + 3*d_i) * 9^i, P_i = parity of
 *            the number of digits d_k = 1 with k >= i
 * Range:     u8 n <= 8, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    int d[64];
    int par[65];
    size_t len = 0;
    idx_t t = n;
    while (t > 0) {
        d[len++] = (int)(t % 3);
        t /= 3;
    }
    par[len] = 0;
    for (size_t i = len; i > 0; --i) {
        par[i - 1] = par[i] ^ (d[i - 1] == 1 ? 1 : 0);
    }
    seq_t result = 0;
    seq_t p9 = 1;
    for (size_t i = 0; i < len; ++i) {
        result += (seq_t)(2 * par[i] + 3 * d[i]) * p9;
        p9 *= 9;
    }
    return result;
}
