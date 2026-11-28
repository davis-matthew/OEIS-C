/*
 * A247872  Least prime factor of A247681(n).
 * https://oeis.org/A247872
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = least prime factor of A247681(n), where A247681 lists the
 *            odd composites == 1 (mod 9), i.e. 1 and the composites 18k+1.
 *            Computed by search with trial division
 * Range:     u8 n <= 7, u16 n <= 2562, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big n <= 8113
 * Validated: full, timeout, 8112 terms through n = 8113 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

static seq_t A247872_lpf_or_zero(seq_t c)
{
    /* returns least prime factor if c is composite, else 0 */
    if (c % 3 == 0) return (seq_t)3;
    for (seq_t d = 5; d <= c / d; d += 2) {
        if (c % d == 0) return d;
    }
    return (seq_t)0;
}

seq_t a(idx_t n)
{
    if (n < 2) return (seq_t)1;
    idx_t need = n - 1;      /* count of composites 18k+1, k>=1 */
    idx_t found = 0;
    seq_t c = 1;
    for (;;) {
        c += 18;
        seq_t p = A247872_lpf_or_zero(c);
        if (p != 0) {
            found++;
            if (found == need) return p;
        }
    }
}
