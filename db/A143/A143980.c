/*
 * A143980  Binomial transform of A079260.
 * https://oeis.org/A143980
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=5..n} C(n,k)*A079260(k), where A079260(k) = 1 if k
 *            is a prime of form 4m+1, else 0
 * Range:     u8 n <= 10, u16 n <= 19, u32 n <= 34, u64 n <= 66, u128 n <= 131,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

static bool A143980_prime1mod4(idx_t k)
{
    if (k < 5 || k % 4 != 1)
        return false;
    for (idx_t d = 3; d <= k / d; d += 2)
        if (k % d == 0)
            return false;
    return true;
}

seq_t a(idx_t n)
{
    if (n < 5)
        return (seq_t)0;
    /* Pascal row n built additively (exact modulo the width of seq_t) */
    seq_t *row = mem_new(seq_t, (size_t)n + 1);
    row[0] = (seq_t)1;
    for (idx_t i = 1; i <= n; i++) {
        for (idx_t j = i; j >= 1; j--)
            row[j] = row[j] + row[j - 1];
    }
    seq_t sum = (seq_t)0;
    for (idx_t k = 5; k <= n; k++)
        if (A143980_prime1mod4(k))
            sum += row[k];
    mem_free(row);
    return sum;
}
