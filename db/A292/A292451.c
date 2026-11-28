/*
 * A292451  Numbers where 1 outnumbers any other digit.
 * https://oeis.org/A292451
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   not stated
 * Range:     u8 n <= 22, u16 n <= 4807, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big n <= 6209
 * Validated: full, timeout, 6209 terms through n = 6209 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* Computes numbers where the count of digit 1 exceeds the count of any other digit */
#include <stdint.h>
#include <stdbool.h>

/* Test whether a number has more 1's than any other digit */
static bool more_ones_than_others(seq_t x)
{
    unsigned char cnt[10] = {0};

    if (x == 0) {
        cnt[0] = 1;                /* decimal '0' has one zero digit */
    } else {
        while (x > 0) {
            unsigned d = (unsigned)(x % 10);
            cnt[d]++;
            x /= 10;
        }
    }

    unsigned char max_other = 0;
    for (unsigned d = 0; d < 10; ++d) {
        if (d == 1) continue;
        if (cnt[d] > max_other) max_other = cnt[d];
    }
    return cnt[1] > max_other;
}

/* Return the nth term (1‑based index) of the sequence */
seq_t a(idx_t n)
{
    if (n < 1)            /* undefined for n=0, return 0 safely */
        return 0;

    seq_t candidate = 1;   /* start checking from 1 */
    idx_t found = 0;

    while (true) {
        if (more_ones_than_others(candidate)) {
            ++found;
            if (found == n)
                return candidate;
        }
        ++candidate;
    }
}
