/*
 * A025096  a(n) = s(1)*t(n) + s(2)*t(n-1) + ... + s(k)*t(n-k+1), where k =
 *          floor(n/2), s = A000032, t = A023533.
 * https://oeis.org/A025096
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..floor(n/2)} L(i)*t(n-i+1), L = A000032 (Lucas),
 *            t = A023533 (1 if tetrahedral m(m+1)(m+2)/6, else 0)
 * Range:     u8 n <= 30, u16 n <= 57, u32 n <= 101, u64 n <= 211,
 *            u128 n <= 403, big any n
 * Validated: full, pass, 4999 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A025096_lucas(idx_t n)
{
    seq_t x = 2, y = 1, t;
    idx_t i;
    if (n == 0)
        return x;
    for (i = 1; i < n; i++) {
        t = x + y;
        x = y;
        y = t;
    }
    return y;
}

seq_t a(idx_t n)
{
    idx_t k = n / 2;
    seq_t sum = 0;
    uint64_t m;
    for (m = 0;; m++) {
        unsigned __int128 T = (unsigned __int128)m * (m + 1) * (m + 2) / 6;
        if (T > (unsigned __int128)n)
            break;
        /* i = n + 1 - T must lie in 1..k */
        unsigned __int128 i = (unsigned __int128)n + 1 - T;
        if (i >= 1 && i <= (unsigned __int128)k)
            sum += A025096_lucas((idx_t)i);
    }
    return sum;
}
