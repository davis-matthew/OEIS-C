/*
 * A174574  Partial sums of A065363.
 * https://oeis.org/A174574
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, changed
 * Formula:   a(0) = 0, a(n) = a(n-1) + A065363(n), n >= 1, where A065363(n)
 *            is the sum of the balanced ternary digits of n
 * Range:     u8 n <= 327, u16 n <= 81197, u32 n <= 84822, u64 n <= 83834,
 *            u128 n <= 84357, big n <= 84928
 * Validated: full, timeout, 84929 terms through n = 84928 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static long long A065363_digsum(idx_t n)
{
    long long sum = 0;
    idx_t x = n;
    while (x != 0) {
        idx_t r = x % 3;
        if (r == 0) {
            x = x / 3;
        } else if (r == 1) {
            sum += 1;
            x = x / 3;
        } else {
            sum -= 1;
            x = x / 3 + 1;
        }
    }
    return sum;
}

seq_t a(idx_t n)
{
    long long total = 0;
    idx_t i;
    for (i = 1; i <= n; i++)
        total += A065363_digsum(i);
    return (seq_t)total;
}
