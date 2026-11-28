/*
 * A194213  Partial sums of A194212.
 * https://oeis.org/A194213
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A194212(k), where A194212(k) =
 *            floor(Sum_{j=1..k} frac(2*j*Pi))
 * Range:     u8 n <= 31, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const unsigned long long A194213_SCALE = 1000000000000ULL;
static const unsigned long long A194213_PI_SCALE = 3141592653590ULL;

seq_t a(idx_t n)
{
    unsigned long long sum = 0;
    seq_t total = 0;
    idx_t k;

    for (k = 1; k <= n; ++k)
    {
        unsigned __int128 prod = (unsigned __int128)2 * A194213_PI_SCALE * k;
        sum += (unsigned long long)(prod % A194213_SCALE);
        total += (seq_t)(sum / A194213_SCALE);
    }

    return total;
}
