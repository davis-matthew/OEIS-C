/*
 * A166357  Exponential Riordan array [1+x*arctanh(x), x].
 * https://oeis.org/A166357
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn, tabl
 * Formula:   T(n,k) = [k<=n]*A166356((n-k)/2)*C(n,k)*(1+(-1)^(n-k))/2,
 *            flattened by rows (a(N) = T(n,k), N = n(n+1)/2 + k);
 *            A166356(0)=1, A166356(1)=2, A166356(m)=2*m*(2*m-3)*A166356(m-1)
 * Range:     u8 n <= 28, u16 n <= 54, u32 n <= 104, u64 n <= 252,
 *            u128 n <= 665, big any n
 * Validated: full, pass, 1275 terms through n = 1274 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A166357_g(idx_t m)
{
    if (m == 0) return (seq_t)1;
    seq_t d = 2;
    for (idx_t i = 2; i <= m; ++i)
        d = d * ((seq_t)(2 * i) * (seq_t)(2 * i - 3));
    return d;
}

seq_t a(idx_t N)
{
    idx_t n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) ++n;
    idx_t k = N - n * (n + 1) / 2;

    if (((n - k) & 1) != 0) return (seq_t)0;

    idx_t r = (k < n - k) ? k : n - k;
    seq_t b = 1;
    for (idx_t j = 1; j <= r; ++j) {
        b = b * (seq_t)(n - r + j);
        b = b / (seq_t)j;
    }
    return A166357_g((n - k) / 2) * b;
}
