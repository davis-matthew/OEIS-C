/*
 * A023869  a(n) = 1*t(n) + 2*t(n-1) + ... + k*t(n+1-k), where
 *          k=floor((n+1)/2) and t is A014306.
 * https://oeis.org/A023869
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..k} j*t(n+1-j), k=floor((n+1)/2), t = A014306
 *            (t(m)=0 if m is tetrahedral m'(m'+1)(m'+2)/6, else 1); computed
 *            as k(k+1)/2 minus sum of j with n+1-j tetrahedral
 * Range:     u8 n <= 44, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t k = (n + 1) / 2;
    seq_t s = (seq_t)k * ((seq_t)k + 1) / 2;
    for (unsigned __int128 m = 1;; m++) {
        unsigned __int128 T = m * (m + 1) * (m + 2) / 6;
        if (T > (unsigned __int128)n) break;
        idx_t j = n + 1 - (idx_t)T;
        if (j >= 1 && j <= k) s -= (seq_t)j;
    }
    return s;
}
