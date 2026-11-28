/*
 * A123540  Row sums of A123539.
 * https://oeis.org/A123540
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{m=0..floor(n/2)} binomial(n-m, n - binomial(m,
 *            floor(m/2))), with terms where n - binomial(m, floor(m/2)) is
 *            outside 0..n-m counted as 0
 * Range:     u8 n <= 14, u16 n <= 26, u32 n <= 42, u64 n <= 76, u128 n <= 140,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/binomial.h"

/* binomial(m, m/2) for m <= 70, as a 128-bit native value (fits: C(70,35) ~ 1.1e20) */
static unsigned __int128 A123540_cb(idx_t m)
{
    idx_t k = m / 2;
    unsigned __int128 res = 1;
    for (idx_t i = 1; i <= k; ++i)
        res = res * (m - k + i) / i;
    return res;
}

seq_t a(idx_t n)
{
    seq_t sum = 0;
    for (idx_t m = 0; m <= n / 2; ++m) {
        if (m > 70)
            break; /* binomial(m, m/2) exceeds any 64-bit index n */
        unsigned __int128 c = A123540_cb(m);
        if (c > (unsigned __int128)n)
            continue;
        idx_t k = n - (idx_t)c;
        if (k > n - m)
            continue;
        sum += binomial(n - m, k);
    }
    return sum;
}
