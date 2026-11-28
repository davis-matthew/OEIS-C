/*
 * A187221  First differences of A187220.
 * https://oeis.org/A187221
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=0, a(1)=1, a(n) = 2*A139251(n-1) for n >= 2, where
 *            A139251(0)=0, A139251(2^i)=2^i, and for n = 2^i + j (0 < j <
 *            2^i), A139251(n) = 2*A139251(j) + A139251(j+1)
 * Range:     u8 n <= 60, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 66 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t A139251_a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;

    seq_t *arr = mem_new(seq_t, (size_t)(n + 2));
    if (!arr)
        return (seq_t)0;

    arr[0] = (seq_t)0;
    for (idx_t k = 1; k <= n; ++k)
    {
        if ((k & (k - 1)) == 0)
        {
            arr[k] = (seq_t)k;
        }
        else
        {
            idx_t p = 1;
            while ((p << 1) <= k)
                p <<= 1;
            idx_t j = k - p;
            arr[k] = (seq_t)2 * arr[j] + arr[j + 1];
        }
    }

    seq_t result = arr[n];
    mem_free(arr);
    return result;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    if (n == 1)
        return (seq_t)1;
    return (seq_t)2 * A139251_a(n - 1);
}
