/*
 * A025116  s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n-k+1), where k = [ n/2 ], s =
 *          (odd natural numbers), t = A014306.
 * https://oeis.org/A025116
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} (2i-1)*t(n-i+1), k = ceil(n/2), t(m) = 0 if
 *            m+1 is tetrahedral (A014306 shifted by one), else 1
 * Range:     u8 n <= 32, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t k = (n + 1) / 2;
    seq_t total = (seq_t)k * (seq_t)k;
    idx_t lo = n - k + 1; /* smallest m in range */
    for (idx_t j = 1;; j++) {
        unsigned __int128 T = (unsigned __int128)j * (j + 1) * (j + 2) / 6;
        if (T > (unsigned __int128)n + 1) break;
        idx_t m = (idx_t)(T - 1);
        if (m >= lo && m <= n && m >= 1) {
            idx_t i = n - m + 1;
            total -= (seq_t)(2 * (seq_t)i - 1);
        }
    }
    return total;
}
