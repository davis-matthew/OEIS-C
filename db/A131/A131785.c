/*
 * A131785  a(n) = A131770( n*(n+1)/2 ) for n>=0.
 * https://oeis.org/A131785
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A131770(n*(n+1)/2), where A131770(0) = 1 and A131770(i) =
 *            A131770(i-1) + A131770(i - t), t = floor((sqrt(8*i+17)-3)/2)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 12, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A131785_cache = NULL;
static size_t A131785_size = 0;
static size_t A131785_cap = 0;
static uint64_t A131785_t = 0;   /* t for index A131785_size-1 */

static seq_t A131785_get(uint64_t N)
{
    if (!A131785_cache) {
        A131785_cap = 1024;
        A131785_cache = mem_new(seq_t, A131785_cap);
        if (!A131785_cache) abort();
        A131785_cache[0] = (seq_t)1;
        A131785_size = 1;
        A131785_t = 0;
    }
    if (N < A131785_size)
        return A131785_cache[N];
    if (N + 1 > A131785_cap) {
        size_t nc = A131785_cap;
        while (nc < N + 1) nc <<= 1;
        seq_t *tmp = mem_resize(seq_t, A131785_cache, nc);
        if (!tmp) abort();
        A131785_cache = tmp;
        A131785_cap = nc;
    }
    for (uint64_t i = A131785_size; i <= N; ++i) {
        uint64_t r = 8ULL * i + 17ULL;
        while ((2 * A131785_t + 5) * (2 * A131785_t + 5) <= r)
            A131785_t++;
        A131785_cache[i] = A131785_cache[i - 1] + A131785_cache[i - A131785_t];
    }
    A131785_size = (size_t)N + 1;
    return A131785_cache[N];
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n * ((uint64_t)n + 1) / 2;
    return A131785_get(N);
}
