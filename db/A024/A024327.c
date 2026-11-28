/*
 * A024327  a(n) = s(1)*t(n) + s(2)*t(n-1) + ... + s(k)*t(n+1-k), where k =
 *          floor( (n+1)/2 ), s = A023531, t = A014306.
 * https://oeis.org/A024327
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..floor((n+1)/2)} s(k)*t(n+1-k), s(k)=1 if
 *            k=m(m+3)/2 (m>=0) else 0 (A023531), t(j)=0 if j=m(m+1)(m+2)/6
 *            else 1 (A014306)
 * Range:     u8 n <= 1000, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A014306_t(idx_t x)
{
    idx_t m = 0;
    for (;;) {
        unsigned __int128 p = (unsigned __int128)m * (m + 1) * (m + 2) / 6;
        if (p == x) return 0;
        if (p > x) return 1;
        m++;
    }
}

seq_t a(idx_t n)
{
    idx_t K = (n + 1) / 2;
    seq_t total = 0;
    for (idx_t m = 1;; m++) {
        idx_t k = m * (m + 3) / 2;
        if (k > K) break;
        if (A014306_t(n + 1 - k)) total++;
    }
    return total;
}
