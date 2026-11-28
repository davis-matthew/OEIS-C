/*
 * A123641  Triangular array related to sequence A123640 with row sum A001045.
 * https://oeis.org/A123641
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = 1 if k=1 and n odd; 2^(k-2) if k>=2 and n-k even; 0
 *            otherwise (n-k odd); read by rows, a(m) = T(n,k) with m =
 *            n(n-1)/2 + k, 1<=k<=n
 * Range:     u8 n <= 54, u16 n <= 79, u32 n <= 79, u64 n <= 79, u128 n <= 79,
 *            big any n
 * Validated: partial, pass, 79 terms through n = 79 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t r = 1;
    idx_t start = 0; /* number of terms before row r */
    while (start + r < n) {
        start += r;
        r++;
    }
    idx_t k = n - start;
    if ((r - k) & 1) {
        return (seq_t)0;
    }
    if (k == 1) {
        return (seq_t)1;
    }
    seq_t x = (seq_t)1;
    idx_t i;
    for (i = 0; i + 2 < k; i++) {
        x = x * 2;
    }
    return x;
}
