/*
 * A156708  Triangle read by rows, binomial transform of A154325.
 * https://oeis.org/A156708
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=0..n} C(n,j)*A154325(j,k); closed form: T(n,0) =
 *            2^n, T(n,k) = 2*Sum_{j=k..n} C(n,j) - C(n,k) for k>=1
 * Range:     u8 n <= 35, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    idx_t k = n - r * (r + 1) / 2;

    seq_t c = 1;
    seq_t tail = 0;
    seq_t ck = 0;
    for (idx_t j = 0; j <= r; j++) {
        if (j >= k)
            tail += c;
        if (j == k)
            ck = c;
        if (j < r)
            c = c * (seq_t)(r - j) / (seq_t)(j + 1);
    }
    if (k == 0)
        return tail;
    return tail * 2 - ck;
}
