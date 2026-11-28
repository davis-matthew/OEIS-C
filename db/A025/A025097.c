/*
 * A025097  s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n-k+1), where k = [ n/2 ], s =
 *          (Lucas numbers), t = A014306.
 * https://oeis.org/A025097
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} Lucas(i)*A014306(n-i+2), k = floor((n+1)/2),
 *            Lucas(1)=1, Lucas(2)=3
 * Range:     u8 n <= 18, u16 n <= 42, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A025097_is_tet(idx_t m) {
    /* true if m = j(j+1)(j+2)/6 for some j >= 0 */
    idx_t j = 0;
    for (;;) {
        unsigned __int128 v = (unsigned __int128)j * (j + 1) * (j + 2) / 6;
        if (v == m) return 1;
        if (v > m) return 0;
        j++;
    }
}

seq_t a(idx_t n) {
    idx_t k = (n + 1) / 2;
    seq_t cur = 1, nxt = 3, sum = 0;
    for (idx_t i = 1; i <= k; i++) {
        idx_t m = n - i + 2;
        if (!A025097_is_tet(m)) sum += cur;
        seq_t t = cur + nxt;
        cur = nxt;
        nxt = t;
    }
    return sum;
}
