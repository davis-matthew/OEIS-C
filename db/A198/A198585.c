/*
 * A198585  The second odd number appearing in the Collatz sequence starting
 *          with A198584(n).
 * https://oeis.org/A198585
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (4^k - 1)/3 where b = ceil(sqrt(n/3)), c = (n-1-3(b-1)^2)
 *            mod (2b-1), j = 2(c+1) if c < b-1 else 2c+3-2b, k =
 *            j+1+floor(j/2) (j-th term of A198586; this is the quoted formula
 *            with A079813 resolved)
 * Range:     u8 n <= 5, u16 n <= 29, u32 n <= 85, u64 n <= 373,
 *            u128 n <= 1009, big any n
 * Validated: full, pass, 1009 terms through n = 1009 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static seq_t A198586_a(idx_t j)
{
    idx_t k = j + 1 + j / 2;
    seq_t v = 0;
    for (idx_t i = 0; i < k; i++)
        v = v * 4 + 1;
    return v;
}

seq_t a(idx_t n)
{
    idx_t b = (idx_t)sqrt((double)n / 3.0);
    if (b < 1) b = 1;
    while (3 * b * b < n) b++;
    while (b > 1 && 3 * (b - 1) * (b - 1) >= n) b--;
    idx_t c = (n - 1 - 3 * (b - 1) * (b - 1)) % (2 * b - 1);
    idx_t j;
    if (c < b - 1)
        j = 2 * (c + 1);
    else
        j = 2 * c + 3 - 2 * b;
    return A198586_a(j);
}
