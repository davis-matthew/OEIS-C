/*
 * A026614  a(n) least k > a(n-1) such that a(k)=s(n), for n >= 2, where s =
 *          A026600.
 * https://oeis.org/A026614
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=1; a(n) = least k > a(n-1) with s(k) = s(n-1), where s(m) =
 *            (sum of base-3 digits of m-1) mod 3 + 1 (A026600); computed by
 *            linear search
 * Range:     u8 n <= 54, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A026614_s(idx_t n)
{
    idx_t m = n - 1;
    unsigned t = 0;
    while (m != 0) {
        t += (unsigned)(m % 3);
        m /= 3;
    }
    return t % 3 + 1;
}

seq_t a(idx_t n)
{
    idx_t cur = 1;
    idx_t i;
    for (i = 2; i <= n; i++) {
        unsigned target = A026614_s(i - 1);
        idx_t k = cur + 1;
        while (A026614_s(k) != target) k++;
        cur = k;
    }
    return (seq_t)cur;
}
