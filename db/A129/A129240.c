/*
 * A129240  A128174 * A129234.
 * https://oeis.org/A129240
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=k..n, n-j even, k|j} (j/k + k - 1), read by rows
 *            (matrix product A128174 * A129234)
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t lo = 1, hi = n;
    while (lo < hi) {
        idx_t mid = lo + ((hi - lo) >> 1);
        unsigned __int128 s = (unsigned __int128)mid * (mid + 1) / 2;
        if (s >= n) hi = mid; else lo = mid + 1;
    }
    idx_t r = lo;
    idx_t k = n - (idx_t)((unsigned __int128)(r - 1) * r / 2);
    seq_t sum = 0;
    idx_t q = r / k;
    for (idx_t m = 1; m <= q; m++) {
        idx_t j = m * k;
        if (((r - j) & 1) == 0) {
            sum += (seq_t)m + (seq_t)k - 1;
        }
    }
    return sum;
}
