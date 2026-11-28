/*
 * A143810  Eigentriangle of A051731, the inverse Mobius transform.
 * https://oeis.org/A143810
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,k) = A051731(r,k) * A003238(k) = (k | r ? A003238(k) : 0),
 *            1<=k<=r; A003238(1)=1, A003238(m+1)=Sum_{d|m} A003238(d)
 * Range:     u8 n <= 91, u16 n <= 91, u32 n <= 91, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) r++;
    idx_t k = n - r * (r - 1) / 2;
    if (r % k != 0) return (seq_t)0;

    seq_t *f = mem_new(seq_t, (size_t)k + 1);
    seq_t *acc = mem_new(seq_t, (size_t)k + 1);
    for (idx_t j = 1; j <= k; j++) {
        if (j == 1) f[j] = 1;
        else f[j] = acc[j - 1];
        for (idx_t m = j; m < k; m += j) acc[m] += f[j];
    }
    seq_t res = f[k];
    mem_free(f);
    mem_free(acc);
    return res;
}
