/*
 * A117150  Retrograde trajectory of 4 under map k -> A094077(k).
 * https://oeis.org/A117150
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=4, a(n) = position p such that A094077(p) = a(n-1), i.e.
 *            a(n) = A094077^{-1}(a(n-1)); A094077: b(1)=1, b(k)=b(k-1)+k for
 *            even k, b(k)=mex of earlier terms for odd k. Computed by
 *            simulation
 * Range:     u8 n <= 26, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 53 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A117150_cache = NULL;
static size_t A117150_len = 0;
static size_t A117150_cap = 0;

/* position p with A094077(p) == v */
static seq_t A117150_inv(seq_t v)
{
    size_t L = (size_t)v * 2 + 8;
    unsigned char *used = (unsigned char *)calloc(L + 2, 1);
    if (!used) abort();
    size_t mex = 1;
    seq_t cur = 1;
    seq_t result = 0;
    size_t limit = 2 * L + 16;
    for (size_t i = 1; i <= limit; i++)
    {
        if (i == 1) cur = 1;
        else if ((i & 1) == 0) cur = cur + (seq_t)i;
        else cur = (seq_t)mex;
        if (cur <= (seq_t)L) used[(size_t)cur] = 1;
        while (mex <= L && used[mex]) mex++;
        if (cur == v) { result = (seq_t)i; break; }
    }
    free(used);
    return result;
}

seq_t a(idx_t n)
{
    if (A117150_len == 0)
    {
        A117150_cap = 16;
        A117150_cache = mem_new(seq_t, A117150_cap);
        A117150_cache[0] = (seq_t)4;
        A117150_len = 1;
    }
    while (A117150_len <= (size_t)n)
    {
        if (A117150_len >= A117150_cap)
        {
            A117150_cap *= 2;
            A117150_cache = mem_resize(seq_t, A117150_cache, A117150_cap);
        }
        A117150_cache[A117150_len] = A117150_inv(A117150_cache[A117150_len - 1]);
        A117150_len++;
    }
    return A117150_cache[(size_t)n];
}
