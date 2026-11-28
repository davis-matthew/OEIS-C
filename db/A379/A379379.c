/*
 * A379379  Sum of odd divisors of n except the "e" odd divisors described in
 *          A005279.
 * https://oeis.org/A379379
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000593(n) - A383147(n) = sum of odd divisors m of n,
 *            excluding those m for which some divisor d of n has d < m < 2*d.
 *            Computed by divisor enumeration
 * Range:     u8 n <= 73, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static idx_t A379379_divs[110000];

seq_t a(idx_t n)
{
    size_t cnt = 0;
    seq_t sum = 0;
    for (idx_t i = 1; i <= n / i; ++i) {
        if (n % i == 0) {
            A379379_divs[cnt++] = i;
            idx_t j = n / i;
            if (j != i)
                A379379_divs[cnt++] = j;
        }
    }
    for (size_t mi = 0; mi < cnt; ++mi) {
        idx_t m = A379379_divs[mi];
        if ((m & 1) == 0)
            continue;
        int bad = 0;
        for (size_t di = 0; di < cnt; ++di) {
            idx_t d = A379379_divs[di];
            if (d < m && d > m / 2) {
                bad = 1;
                break;
            }
        }
        if (!bad)
            sum += (seq_t)m;
    }
    return sum;
}
