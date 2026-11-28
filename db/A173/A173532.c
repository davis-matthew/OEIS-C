/*
 * A173532  a(n) = A173531(n) - A139251(n).
 * https://oeis.org/A173532
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A173531(n) - A139251(n), where A173531(0)=0, A173531(n) =
 *            2^(popcount(n>>1)+popcount((n-1)>>1)) for n>0, and A139251(0)=0,
 *            A139251(2^i)=2^i, A139251(2^i+j) = 2*A139251(j)+A139251(j+1) for
 *            0<j<2^i
 * Range:     u8 n <= 61, u16 n <= 74, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 74 (2026-11-21)
 * Helpers:   mem, pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/pow2.h"
#include "../utils/mem.h"

static seq_t A173531_a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    idx_t h1 = n >> 1;
    idx_t h2 = (n - 1) >> 1;
    unsigned int pop = __builtin_popcountll((unsigned long long)h1) +
                       __builtin_popcountll((unsigned long long)h2);
    return pow2((idx_t)pop);
}

static seq_t A139251_a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    seq_t *arr = mem_new(seq_t, n + 1);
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
            arr[k] = 2 * arr[j] + arr[j + 1];
        }
    }
    seq_t result = arr[n];
    mem_free(arr);
    return result;
}

seq_t a(idx_t n)
{
    return A173531_a(n) - A139251_a(n);
}
