/*
 * A049717  a(n) = T(n,n+1), array T as in A048149.
 * https://oeis.org/A049717
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n+1) = #{(h,k): h,k >= 0, h^2+k^2 <= n^2+(n+1)^2};
 *            computed by direct lattice-point count
 * Range:     u8 n <= 10, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t R2 = N * N + (N + 1) * (N + 1);
    idx_t r = n;
    while (((seq_t)(r + 1)) * (seq_t)(r + 1) <= R2)
        r++;
    idx_t k = r;
    seq_t count = 0;
    for (idx_t h = 0; h <= r; ++h) {
        seq_t rem = R2 - (seq_t)h * (seq_t)h;
        while ((seq_t)k * (seq_t)k > rem)
            --k;
        count += (seq_t)k + 1;
    }
    return count;
}
