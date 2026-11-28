/*
 * A024736  s(n+3)/2, where s is A024735.
 * https://oeis.org/A024736
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = s(n+3)/2, where s(k) = Sum_{i=1..floor((k+1)/4)}
 *            s(2*i-1)*s(k-2*i+1), s(1)=2, s(2)=s(3)=1
 * Range:     u8 n <= 7, u16 n <= 13, u32 n <= 25, u64 n <= 31, u128 n <= 31,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 31 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A024735_cache = NULL;
static size_t A024735_cap = 0;
static size_t A024735_last = 0;

static seq_t
A024735_a(idx_t n)
{
    size_t N = (size_t)n;
    if (N == 0) return 0;
    if (A024735_cap <= N) {
        size_t nc = N + 1;
        seq_t *p = mem_resize(seq_t, A024735_cache, nc);
        if (!p) abort();
        for (size_t i = A024735_cap; i < nc; ++i) p[i] = 0;
        A024735_cache = p;
        A024735_cap = nc;
    }
    for (size_t k = A024735_last + 1; k <= N; ++k) {
        if (k == 1) A024735_cache[k] = 2;
        else if (k == 2 || k == 3) A024735_cache[k] = 1;
        else {
            seq_t sum = 0;
            size_t mx = (k + 1) / 4;
            for (size_t i = 1; i <= mx; ++i)
                sum += A024735_cache[2 * i - 1] * A024735_cache[k - 2 * i + 1];
            A024735_cache[k] = sum;
        }
    }
    if (N > A024735_last) A024735_last = N;
    return A024735_cache[N];
}

seq_t a(idx_t n)
{
    return A024735_a(n + 3) / 2;
}
