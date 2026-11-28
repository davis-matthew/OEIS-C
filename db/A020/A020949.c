/*
 * A020949  Least k such that A(k) = n, where A( ) is sequence A020945.
 * https://oeis.org/A020949
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that A020945(k) = n, where A020945(2m) =
 *            A020945(m)+A020945(m-1), A020945(2m+1) =
 *            |A020945(2m)-A020945(2m-1)|, A020945(0)=0, A020945(1)=1; found
 *            by a linear search over k
 * Range:     u8 n <= 27, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A020945_cache = NULL;
static size_t A020945_cache_cap = 0;
static size_t A020945_cache_size = 0;

static seq_t A020945_a(idx_t n)
{
    if (A020945_cache == NULL)
    {
        A020945_cache_cap = 16;
        A020945_cache = mem_new(seq_t, A020945_cache_cap);
        if (!A020945_cache)
            abort();
        A020945_cache[0] = 0;
        A020945_cache[1] = 1;
        A020945_cache_size = 2;
    }

    if ((size_t)n >= A020945_cache_cap)
    {
        size_t new_cap = A020945_cache_cap;
        while (new_cap <= (size_t)n)
            new_cap <<= 1;
        seq_t *tmp = mem_resize(seq_t, A020945_cache, new_cap);
        if (!tmp) abort();
        A020945_cache = tmp;
        A020945_cache_cap = new_cap;
    }

    for (size_t i = A020945_cache_size; i <= (size_t)n; ++i)
    {
        if ((i & 1) == 0)
        {
            size_t k = i >> 1;
            A020945_cache[i] = A020945_cache[k] + A020945_cache[k - 1];
        }
        else
        {
            size_t k = (i - 1) >> 1;
            size_t idx1 = k << 1;
            size_t idx2 = idx1 - 1;
            seq_t v1 = A020945_cache[idx1];
            seq_t v2 = A020945_cache[idx2];
            A020945_cache[i] = (v1 > v2) ? (v1 - v2) : (v2 - v1);
        }
    }
    if ((size_t)n + 1 > A020945_cache_size)
        A020945_cache_size = (size_t)n + 1;

    return A020945_cache[(size_t)n];
}

seq_t a(idx_t n)
{
    seq_t target = (seq_t)n;
    idx_t k = 1;
    while (A020945_a(k) != target)
        k++;
    return (seq_t)k;
}
