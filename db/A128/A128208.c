/*
 * A128208  Inverse of number triangle A128210.
 * https://oeis.org/A128208
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,n)=1, T(n,n-1)=A001045(n) (Jacobsthal), T(n,k)=0 otherwise;
 *            triangle read by rows, a(n(n+1)/2+k)=T(n,k)
 * Range:     u8 n <= 63, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A128208_jac(idx_t m) {
    seq_t x = 0;
    for (idx_t i = 1; i <= m; i++) {
        x = x * 2;
        if (i & 1) x += 1; else x -= 1;
    }
    return x;
}

seq_t a(idx_t n) {
    idx_t r = 0;
    /* find row r: r(r+1)/2 <= n < (r+1)(r+2)/2 */
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;
    if (k == r) return (seq_t)1;
    if (r >= 1 && k == r - 1) return A128208_jac(r);
    return (seq_t)0;
}
