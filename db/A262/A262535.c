/*
 * A262535  Triangle read by rows T(n,k) in which column k lists the partial
 *          sums of the k-th column of triangle A261699.
 * https://oeis.org/A262535
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(n,k) = Sum_{j=0..M} A261699(k(k+1)/2 + k*j, k), M =
 *            floor((n-k(k+1)/2)/k); i.e. k*(M+1) for odd k, (M+1)*(k+1+M) for
 *            even k; a(n) reads T row by row
 * Range:     u8 n <= 112, u16 n <= 112, u32 n <= 112, u64 n <= 112,
 *            u128 n <= 112, big any n
 * Validated: partial, pass, 112 terms through n = 112 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t row = 1, len = 1, pos = n;
    /* row r has length len = A003056(r); find the row containing flat index n */
    for (;;) {
        if (pos <= len) break;
        pos -= len;
        row++;
        while ((len + 1) * (len + 2) / 2 <= row) len++;
    }
    idx_t k = pos;
    idx_t s = k * (k + 1) / 2;
    idx_t M = (row - s) / k;
    seq_t cnt = (seq_t)M + 1;
    if (k & 1) {
        return cnt * (seq_t)k;
    }
    return cnt * ((seq_t)k + 1 + (seq_t)M);
}
