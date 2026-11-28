/*
 * A176195  Largest prime factor of A174562(n).
 * https://oeis.org/A176195
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = largest prime factor of A174562(n); A174562(1)=2,
 *            A174562(2)=3, A174562(n)=A174562(n-1)+A174562(n-2) if n odd,
 *            A174562(n-1)-A174562(n-2) if n even. Factored by trial division
 * Range:     u8 n <= 20, u16 n <= 42, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

static seq_t A176195_base(idx_t n)
{
    seq_t p = 2, q = 3, r;
    if (n == 1) return p;
    if (n == 2) return q;
    for (idx_t i = 3; i <= n; ++i) {
        if (i & 1) r = q + p;
        else r = q - p;
        p = q;
        q = r;
    }
    return q;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    seq_t m = A176195_base(n);
    if (m < 2) return m;
    seq_t best = 1;
    while ((m & 1) == 0) { best = 2; m /= 2; }
    while (m % 3 == 0) { best = 3; m /= 3; }
    seq_t d = 5;
    int step = 2;
    while (d <= m / d) {
        if (m % d == 0) {
            best = d;
            while (m % d == 0) m /= d;
        }
        d += step;
        step = 6 - step;
    }
    if (m > 1) best = m;
    return best;
}
