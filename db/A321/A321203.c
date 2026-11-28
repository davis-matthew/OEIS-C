/*
 * A321203  Irregular triangle T giving the coefficients of x^n = x^{2*e2 +
 *          3*e3} of (1 + x^2 + x^3)^n, with the pair of nonnegative numbers
 *          [e2, e3] listed in row n of A321201, for n >= 2.
 * https://oeis.org/A321203
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(r,k) = r!/((r-e2-e3)!*e2!*e3!) =
 *            binomial(r,e2+e3)*binomial(e2+e3,e2), over pairs [e2,e3] with
 *            2*e2+3*e3=r, e2 increasing; a(n) is the (n-1)-th entry of the
 *            flattened triangle (rows r>=2)
 * Range:     u8 n <= 11, u16 n <= 25, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 44 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"

seq_t a(idx_t n)
{
    if (n < 2) return (seq_t)0;
    idx_t pos = n - 2;
    for (idx_t r = 2; ; ++r) {
        idx_t par = r & 1;
        idx_t m3 = r / 3;
        if (m3 < par) continue;
        idx_t max_e3 = ((m3 & 1) != par) ? m3 - 1 : m3;
        idx_t cnt = (max_e3 - par) / 2 + 1;
        if (pos < cnt) {
            idx_t e3 = max_e3 - 2 * pos;
            idx_t e2 = (r - 3 * e3) / 2;
            return binomial(r, e2 + e3) * binomial(e2 + e3, e2);
        }
        pos -= cnt;
    }
}
