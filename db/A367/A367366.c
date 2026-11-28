/*
 * A367366  a(n) = smallest k such that the commas sequence (cf. A121805) with
 *          initial term k contains n.
 * https://oeis.org/A367366
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = a(m) if n has a comma-predecessor m (m + 10*(m mod 10) +
 *            msd(n) = n, with msd(n) the smallest valid digit for m, m>=1),
 *            else a(n) = n; computed by walking back the unique predecessor
 *            chain
 * Range:     u8 n <= 255, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static seq_t A367366_msd(seq_t x)
{
    while (x >= 10) x /= 10;
    return x;
}

seq_t a(idx_t n)
{
    seq_t v = (seq_t)n;
    for (;;) {
        seq_t y = A367366_msd(v);
        seq_t b = v - y;
        seq_t x = b % 10;
        if (b <= x * 10) break;          /* predecessor would be < 1 */
        /* the successor of m must pick digit y as the smallest valid one */
        bool ok = true;
        for (seq_t d = 0; d < y; ++d) {
            if (A367366_msd(b + d) == d) { ok = false; break; }
        }
        if (!ok) break;
        v = b - x * 10;
    }
    return v;
}
