/*
 * A049825  a(n)=number of 4's in n-th row of array T given by A049816.
 * https://oeis.org/A049825
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = #{k in 1..n : T(n,k) = 4}, T(n,k) = number of nonzero
 *            remainders in the Euclidean algorithm on (n,k) (A049816);
 *            computed by direct count over row n
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static unsigned A049825_nzrem(idx_t a, idx_t b)
{
    unsigned cnt = 0;
    while (b != 0) {
        idx_t r = a % b;
        if (r != 0) cnt++;
        a = b;
        b = r;
    }
    return cnt;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t count = 0;
    for (idx_t k = 1; k <= n; k++) {
        if (A049825_nzrem(n, k) == 4) count++;
    }
    return count;
}
