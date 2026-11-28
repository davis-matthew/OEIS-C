/*
 * A195829  Triangle read by rows with T(n,k) = n - A118277(k), n>=1, k>=1, if
 *          (n - A118277(k))>=0.
 * https://oeis.org/A195829
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = r - A118277(k), reading rows r = 1,2,... of the triangle
 *            with k = 1.. while A118277(k) <= r (A118277(k) = 1, 6, 9, 19,
 *            24, ...)
 * Range:     u8 n <= 76, u16 n <= 76, u32 n <= 76, u64 n <= 76, u128 n <= 76,
 *            big any n
 * Validated: partial, pass, 76 terms through n = 76 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A118277_b(uint64_t k)
{
    /* k>=1: odd k -> m=(k+1)/2 : m(7m-5)/2 ; even k -> j=k/2 : j(7j+5)/2 */
    if (k & 1) {
        uint64_t m = (k + 1) / 2;
        return m * (7 * m - 5) / 2;
    } else {
        uint64_t j = k / 2;
        return j * (7 * j + 5) / 2;
    }
}

seq_t a(idx_t n)
{
    uint64_t cum = 0;      /* terms in completed rows */
    uint64_t c = 0;        /* columns in current row */
    uint64_t r = 0;
    for (;;) {
        ++r;
        while (A118277_b(c + 1) <= r) ++c;
        if (cum + c >= (uint64_t)n) break;
        cum += c;
    }
    uint64_t k = (uint64_t)n - cum;   /* 1-based column */
    return (seq_t)(r - A118277_b(k));
}
