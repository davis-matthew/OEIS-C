/*
 * A025110  a(n) = s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n-k+1), where k = [ n/2
 *          ], s = (F(2), F(3), F(4), ...), t = A014306.
 * https://oeis.org/A025110
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} F(i+1)*t(n-i+1), k = ceil(n/2), where t(m) =
 *            0 if m+1 = j(j+1)(j+2)/6 for some j, else 1 (A014306 shifted by
 *            one). Fitted to the listed terms
 * Range:     u8 n <= 20, u16 n <= 42, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A014306_tz(idx_t m) {
    /* returns 0 if m+1 is tetrahedral, else 1 */
    unsigned __int128 target = (unsigned __int128)m + 1;
    unsigned __int128 j;
    for (j = 1;; j++) {
        unsigned __int128 v = j * (j + 1) * (j + 2) / 6;
        if (v == target) return 0;
        if (v > target) return 1;
    }
}

seq_t a(idx_t n) {
    idx_t k = (n + 1) / 2;
    seq_t f0 = 1, f1 = 1; /* F(1), F(2) */
    seq_t sum = 0;
    idx_t i;
    for (i = 1; i <= k; i++) {
        /* s(i) = F(i+1) = f1 */
        if (A014306_tz(n - i + 1)) sum += f1;
        seq_t nx = f0 + f1;
        f0 = f1;
        f1 = nx;
    }
    return sum;
}
