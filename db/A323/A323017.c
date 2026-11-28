/*
 * A323017  T(n,k) = A321477(n,k)/A321476(n,k), 0 <= k <= n - 1.
 * https://oeis.org/A323017
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = A321477(n,k)/A321476(n,k): period of U_m(k,-1) mod r
 *            divided by its rank (first m>0 with r | U_m), U_0=0, U_1=1,
 *            U_m=k*U_{m-1}+U_{m-2}; found by direct simulation
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A323017_ratio(idx_t r, idx_t k)
{
    if (r == 1) return (seq_t)1;
    seq_t mod = (seq_t)r;
    seq_t kk = (seq_t)k % mod;
    seq_t prev = 0, curr = 1, next;
    idx_t m = 1;
    idx_t rank = 0;
    for (;;) {
        next = (kk * curr + prev) % mod;
        ++m;
        if (rank == 0 && next == 0) rank = m;
        prev = curr;
        curr = next;
        if (prev == 0 && curr == 1) break;
    }
    idx_t period = m - 1;
    return (seq_t)(period / rank);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) ++r;
    idx_t k = n - r * (r - 1) / 2 - 1;
    return A323017_ratio(r, k);
}
