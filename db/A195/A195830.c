/*
 * A195830  Triangle read by rows with T(n,k) = n - A074377(k), n>=1, k>=1, if
 *          (n - A074377(k))>=0.
 * https://oeis.org/A195830
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = r - A074377(k), reading rows r=1,2,3,... of the triangle
 *            T(r,k) = r - A074377(k) for k>=1 with A074377(k) <= r, where
 *            A074377(2j)=j*(4j+3) and A074377(2j+1)=(2j+1)^2+j
 * Range:     u8 n <= 73, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A074377_g(idx_t k)
{
    if ((k & 1) == 0) {
        idx_t j = k >> 1;
        return j * (4 * j + 3);
    } else {
        idx_t j = (k - 1) >> 1;
        idx_t m = 2 * j + 1;
        return m * m + j;
    }
}

seq_t a(idx_t n)
{
    idx_t r = 1, len = 0, cum = 0;
    while (1) {
        while (A074377_g(len + 1) <= r) len++;
        if (cum + len >= n) break;
        cum += len;
        r++;
    }
    idx_t k = n - cum;  /* 1-based column */
    return (seq_t)(r - A074377_g(k));
}
