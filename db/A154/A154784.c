/*
 * A154784  Row sums of triangle in A154721.
 * https://oeis.org/A154784
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = 2n * #{ d in 1..n-1 : n-d and n+d are both 1 or prime }
 *            (sieve)
 * Range:     u8 n <= 23, u16 n <= 569, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    if (n <= 1)
        return 0;
    idx_t lim = 2 * n;
    unsigned char *comp = (unsigned char *)malloc((size_t)lim + 1);
    if (!comp)
        return 0;
    for (idx_t i = 0; i <= lim; i++)
        comp[i] = 0;
    comp[0] = 1;
    for (idx_t i = 2; i * i <= lim; i++) {
        if (!comp[i]) {
            for (idx_t j = i * i; j <= lim; j += i)
                comp[j] = 1;
        }
    }
    idx_t cnt = 0;
    for (idx_t d = 1; d < n; d++) {
        if (!comp[n - d] && !comp[n + d])
            cnt++;
    }
    free(comp);
    return (seq_t)(2 * n) * (seq_t)cnt;
}
