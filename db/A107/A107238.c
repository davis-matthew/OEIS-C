/*
 * A107238  A Chebyshev transform of number triangle A107230.
 * https://oeis.org/A107238
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn, tabl
 * Formula:   T(n,k) = Sum_{j=0..floor(n/2)}
 *            (n/(n-j))*(-1)^j*C(n-j,j)*A107230(n-2j,k), T(0,k)=0^k, with
 *            A107230(m,k)=C(m,k)*C(m-k,floor((m-k)/2)); a(n) is T read by
 *            rows. Here n/(n-j)*C(n-j,j)=C(n-j,j)+C(n-j-1,j-1) for j>=1
 * Range:     u8 n <= 47, u16 n <= 74, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 74 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"

static seq_t A107238_inv(idx_t m, idx_t k)
{
    if (k > m) return (seq_t)0;
    idx_t r = m - k;
    return binomial(m, k) * binomial(r, r >> 1);
}

seq_t a(idx_t n)
{
    idx_t row = 0;
    while ((row + 1) * (row + 2) / 2 <= n) row++;
    idx_t k = n - row * (row + 1) / 2;

    if (row == 0) return (seq_t)(k == 0 ? 1 : 0);

    seq_t pos = 0, neg = 0;
    for (idx_t j = 0; 2 * j <= row; j++) {
        idx_t m = row - 2 * j;
        if (m < k) break;
        seq_t c;
        if (j == 0) {
            c = 1;
        } else {
            c = binomial(row - j, j) + binomial(row - j - 1, j - 1);
        }
        seq_t term;
        if (m == 0) term = (seq_t)(k == 0 ? 1 : 0);
        else term = A107238_inv(m, k);
        term = c * term;
        if (j & 1) neg += term;
        else pos += term;
    }
    return pos - neg;
}
