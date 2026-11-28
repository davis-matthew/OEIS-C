/*
 * A140873  Triangle T(n, k) = H(n, k+1) - 2*H(n, k) - H(n, k-1), where H(n,
 *          k) = A060821(n+3, k), read by rows.
 * https://oeis.org/A140873
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = H(n,k+1) - 2*H(n,k) - H(n,k-1), 1<=k<=n, H(n,k) =
 *            A060821(n+3,k) = coefficient of x^k in the Hermite polynomial of
 *            order n+3
 * Range:     i8 n <= 1, i16 n <= 15, i32 n <= 67, i64 n <= 256, i128 n <= 907,
 *            big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A140873_herm(uint64_t r, int64_t kk)
{
    if (kk < 0 || (uint64_t)kk > r) return (seq_t)0;
    uint64_t k = (uint64_t)kk;
    if (((r - k) & 1ULL) != 0) return (seq_t)0;
    uint64_t m = (r - k) >> 1;
    seq_t res = (seq_t)1;
    for (uint64_t i = 1; i <= k; ++i)
        res = res * (seq_t)(r - k + i) / (seq_t)i;
    for (uint64_t i = m + 1; i <= 2 * m; ++i)
        res = res * (seq_t)i;
    for (uint64_t i = 0; i < k; ++i)
        res = res * (seq_t)2;
    if (m & 1ULL) res = -res;
    return res;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t r = 1;
    while (r * (r + 1) / 2 < N) ++r;
    int64_t k = (int64_t)(N - r * (r - 1) / 2);
    uint64_t m = r + 3;
    return A140873_herm(m, k + 1) - (seq_t)2 * A140873_herm(m, k) - A140873_herm(m, k - 1);
}
