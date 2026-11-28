/*
 * A364901  The n-volume of the unit regular n-simplex is
 *          sqrt(A364900(n))/a(n), with A364900(n) being squarefree.
 * https://oeis.org/A364901
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n! * 2^floor(n/2) / A000188(m), m = n+1 for even n, m =
 *            (n+1)/2 for odd n
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 11, u64 n <= 18, u128 n <= 31,
 *            big any n
 * Validated: full, pass, 426 terms through n = 425 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* sqrt of the largest square dividing m (A000188) */
static uint64_t A000188_s(uint64_t m)
{
    uint64_t r = 1, p;
    if (m == 0) return 1;
    for (p = 2; p <= m / p; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            unsigned e = 0;
            while (m % p == 0) { m /= p; e++; }
            while (e >= 2) { r *= p; e -= 2; }
        }
    }
    return r;
}

seq_t a(idx_t n)
{
    uint64_t m = (n & 1U) ? (uint64_t)((n + 1) / 2) : (uint64_t)(n + 1);
    uint64_t s = A000188_s(m);
    seq_t f = 1;
    idx_t i, k = n / 2;
    for (i = 2; i <= n; i++) f *= (seq_t)i;
    f /= (seq_t)s;   /* s <= n (or 1), so s divides n! */
    for (i = 0; i < k; i++) f *= 2;
    return f;
}
