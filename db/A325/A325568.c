/*
 * A325568  a(1) = 0; for n > 1, a(n) = 1 + a(A325567(n)).
 * https://oeis.org/A325568
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 0; for n > 1, a(n) = 1 + a(A325567(n)); computed
 *            iteratively by a divisor search
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A325567_rev(idx_t d)
{
    idx_t low = d & (~d + 1);
    return d ^ ((d - low) << 1);
}

static idx_t A325567_gf2(idx_t i, idx_t j)
{
    idx_t r = 0;
    while (j) {
        if (j & 1) r ^= i;
        i <<= 1;
        j >>= 1;
    }
    return r;
}

static idx_t A325567_d(idx_t n)
{
    idx_t q;
    if (n <= 1) return 1;
    for (q = 2; q <= n; q++) {
        if (n % q) continue;
        idx_t d = n / q;
        if (A325567_gf2(A325567_rev(d), q) == n)
            return d;
    }
    return 1;
}

seq_t a(idx_t n)
{
    seq_t c = 0;
    while (n > 1) {
        n = A325567_d(n);
        c++;
    }
    return c;
}
