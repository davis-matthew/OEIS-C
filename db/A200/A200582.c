/*
 * A200582  a(n) = gcd(t(n), t(n-1)), where t is A200218.
 * https://oeis.org/A200582
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1860498*a(n-2) - a(n-4) for n >= 5, * a(1) = 297, a(2) =
 *            36531, a(3) = 548111421, a(4) = 67965852735. * (Linear
 *            recurrence that the listed terms satisfy, tied to the root *
 *            1860498 of x^2 - 1860498*x + 1 from A200218's recurrence; also *
 *            |t(k)| = a(2k-1) + a(2k-2) - a(2k-3) - ... as an alt...
 * Range:     u8 none, u16 n <= 2, u32 n <= 3, u64 n <= 6, u128 n <= 12,
 *            big any n
 * Validated: partial, pass, 12 terms through n = 12 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static seq_t *cache = NULL;
    static idx_t cnt = 0;   /* number of computed terms */
    static idx_t cap = 0;

    if (n < 1)
        return 0;

    if (n > cap) {
        idx_t newcap = n < 8 ? 8 : n;
        seq_t *tmp = mem_resize(seq_t, cache, newcap);
        if (!tmp) abort();
        cache = tmp;
        cap = newcap;
    }

    while (cnt < n) {
        idx_t i = cnt; /* 0-based: term a(i+1) */
        if (i == 0)
            cache[0] = (seq_t)297;
        else if (i == 1)
            cache[1] = (seq_t)36531;
        else if (i == 2)
            cache[2] = (seq_t)548111421ULL;
        else if (i == 3)
            cache[3] = (seq_t)67965852735ULL;
        else
            cache[i] = (seq_t)1860498 * cache[i - 2] - cache[i - 4];
        ++cnt;
    }

    return cache[n - 1];
}
