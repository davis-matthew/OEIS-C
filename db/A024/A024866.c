/*
 * A024866  a(n) = s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n-k+1), where k = [ n/2
 *          ], s = (natural numbers), t = A014306.
 * https://oeis.org/A024866
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..floor(n/2)} i*t(n-i+1), t = A014306: t(m)=0 if
 *            m=j(j+1)(j+2)/6, else 1
 * Range:     u8 n <= 45, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 64 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t kk = n / 2;
    seq_t k = (seq_t)kk;
    seq_t sum = k * (k + 1) / 2;
    idx_t lo = n + 1 - kk; /* tetrahedral T in [lo, n] gives i = n+1-T in [1, k] */
    for (idx_t m = 1;; m++) {
        unsigned __int128 T = (unsigned __int128)m * (m + 1);
        T *= (m + 2);
        T /= 6;
        if (T > (unsigned __int128)n) break;
        if (T >= (unsigned __int128)lo) {
            sum -= (seq_t)(n + 1 - (idx_t)T);
        }
    }
    return sum;
}
