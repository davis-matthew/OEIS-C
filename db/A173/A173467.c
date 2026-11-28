/*
 * A173467  Partial sums of A038569.
 * https://oeis.org/A173467
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} A038569(i); A038569 lists 1, then for each
 *            reduced fraction p/q<1 (by increasing q, then p) the
 *            denominators q and p (q for p/q, p for its reciprocal q/p)
 * Range:     u8 n <= 52, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A173467_gcd(idx_t a, idx_t b)
{
    while (b != 0) {
        idx_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

seq_t a(idx_t n)
{
    seq_t total = 1;              /* A038569(0) = 1 */
    if (n == 0)
        return total;
    idx_t m = 0;                  /* fractions consumed after 1/1 */
    for (idx_t q = 2;; ++q) {
        for (idx_t p = 1; p < q; ++p) {
            if (A173467_gcd(p, q) != 1)
                continue;
            ++m;
            idx_t pos = 2 * m - 1;    /* index of term q */
            if (pos > n)
                return total;
            total += (seq_t)q;
            if (pos + 1 > n)
                return total;
            total += (seq_t)p;
        }
    }
}
