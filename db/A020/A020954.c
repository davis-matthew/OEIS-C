/*
 * A020954  Least k such that A020952(k) = n.
 * https://oeis.org/A020954
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k with A020952(k) = n, where A020952(0)=2,
 *            A020952(1)=1, A020952(2m+1)=A020952(m),
 *            A020952(2m)=A020952(m)+A020952(m-1). Computed by a search: for
 *            each candidate partner y = A020952(k-1), run the step recurrence
 *            (x,y)->(x,x+y) / (x+y,y) backwards, subtractive-Euclid style,
 *            down to a b...
 * Range:     u8 n <= 5, u16 n <= 11, u32 n <= 27, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    if (n == 1) return (seq_t)1;
    if (n == 2) return (seq_t)0;

    uint64_t N = (uint64_t)n;
    uint64_t ymax = N * (N + 3) + 4;
    unsigned cap = (unsigned)(N + 6);
    if (cap > 120) cap = 120;

    bool found = false;
    seq_t best = 0;
    unsigned char bits[128];

    for (uint64_t y0 = 1; y0 <= ymax; y0++) {
        uint64_t x = N, y = y0;
        unsigned steps = 0;
        bool ok = false;
        seq_t k = 0;
        for (;;) {
            if (x == 3 && y == 1) { k = 2; ok = true; break; }
            if (x == 1 && y == 2) {
                if (steps == 0) { k = 1; ok = true; }
                else if (bits[steps - 1] == 1) { k = 1; ok = true; }
                break;
            }
            if (x == y) break;
            if (steps >= cap) break;
            if (x > y) { x -= y; bits[steps++] = 0; }
            else { y -= x; bits[steps++] = 1; }
        }
        if (!ok) continue;
        for (unsigned i = steps; i > 0; i--) {
            k = k * 2 + (seq_t)bits[i - 1];
        }
        if (!found || k < best) { best = k; found = true; }
    }
    return best;
}
