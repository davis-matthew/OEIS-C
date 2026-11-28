/*
 * A262279  Smallest m such that A261923(m) = n.
 * https://oeis.org/A262279
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = least m with A261923(m) = n, found by direct search (only
 *            a(0..4) = 0,1,2,6,75 are known)
 * Range:     u8 n <= 4, u16 n <= 4, u32 n <= 4, u64 n <= 4, u128 n <= 4,
 *            big any n
 * Validated: partial, pass, 5 terms through n = 4 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A262279_step(uint64_t x)
{
    unsigned len = 0;
    uint64_t t = x;
    while (t) { len++; t >>= 1; }
    if (len == 0) len = 1;
    for (uint64_t m = 0; ; ++m) {
        int found = 0;
        if (m == 0) {
            if (x == 0) found = 1;
            else {
                for (unsigned s = 0; s < len; ++s)
                    if (((x >> s) & 1) == 0) { found = 1; break; }
            }
        } else {
            unsigned lm = 0;
            uint64_t u = m;
            while (u) { lm++; u >>= 1; }
            if (lm <= len) {
                uint64_t mask = (lm >= 64) ? ~(uint64_t)0 : (((uint64_t)1 << lm) - 1);
                for (unsigned s = 0; s + lm <= len; ++s) {
                    if (((x >> s) & mask) == m) { found = 1; break; }
                }
            }
        }
        if (!found) return m;
    }
}

static uint64_t A262279_steps(uint64_t x)
{
    uint64_t steps = 0;
    while (x != 0) {
        x = A262279_step(x);
        steps++;
    }
    return steps;
}

seq_t a(idx_t n)
{
    if (n > 4) return (seq_t)0; /* a(5) is unknown (> 5*10^8) */
    for (uint64_t m = 0; ; ++m) {
        if (A262279_steps(m) == (uint64_t)n) return (seq_t)m;
    }
}
