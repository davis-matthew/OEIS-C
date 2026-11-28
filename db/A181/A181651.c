/*
 * A181651  Eigentriangle of number triangle A070909.
 * https://oeis.org/A181651
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = [x^(n-k)] g_k(x), where g_k(x) = (1+x-x^2)/(1-3x^2) for
 *            k even and (1+x-2x^2-x^3)/(1-3x^2) for k odd; the triangle is
 *            read by rows, so a(n) = T(r,k) with r(r+1)/2 + k = n
 * Range:     u8 n <= 65, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A181651_p3(idx_t e)
{
    seq_t r = 1;
    while (e--) r *= 3;
    return r;
}

seq_t a(idx_t n)
{
    idx_t r = 0, start = 0;
    while (start + r + 1 <= n) { start += r + 1; r++; }
    idx_t k = n - start;
    idx_t m = r - k;
    if (k % 2 == 0) {
        if (m == 0) return (seq_t)1;
        if (m % 2 == 1) return A181651_p3((m - 1) / 2);
        return (seq_t)2 * A181651_p3((m - 2) / 2);
    } else {
        if (m <= 2) return (seq_t)1;
        if (m % 2 == 0) return A181651_p3((m - 2) / 2);
        return (seq_t)2 * A181651_p3((m - 3) / 2);
    }
}
