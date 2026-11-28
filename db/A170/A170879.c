/*
 * A170879  Partial sums of A151747.
 * https://oeis.org/A170879
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A151747(k), where A151747: b(0)=0, b(1)=1,
 *            b(2)=3, b(3)=5, and for n = 2^i + j, 0 < j < 2^i - 1: b(n) =
 *            2*b(j) + b(j+1), with closed-form boundary cases
 * Range:     u8 n <= 14, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 50 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A170879_b = NULL;
static seq_t *A170879_p = NULL;
static size_t A170879_cap = 0;
static size_t A170879_len = 0;

static idx_t A170879_flog2(idx_t v)
{
    idx_t r = 0;
    while (v > 1) { v >>= 1; r++; }
    return r;
}

seq_t a(idx_t n)
{
    size_t needed = (size_t)n + 1;
    if (needed > A170879_len)
    {
        if (A170879_cap < needed)
        {
            size_t nc = A170879_cap ? A170879_cap * 2 : 16;
            while (nc < needed) nc <<= 1;
            A170879_b = mem_resize(seq_t, A170879_b, nc);
            A170879_p = mem_resize(seq_t, A170879_p, nc);
            A170879_cap = nc;
        }
        for (size_t k = A170879_len; k < needed; ++k)
        {
            seq_t val;
            if (k == 0) val = 0;
            else if (k <= 3) val = (seq_t)2 * (seq_t)k - 1;
            else
            {
                idx_t i = A170879_flog2((idx_t)k);
                size_t base = (size_t)1 << i;
                size_t j = k - base;
                if (j == 0)
                    val = (seq_t)1 + (seq_t)(3 * i + 1) * (((seq_t)1) << (i - 2));
                else if (j == 1)
                    val = (seq_t)3 + (seq_t)3 * (((seq_t)1) << (i - 1));
                else if (j == base - 1)
                    val = (seq_t)2 * A170879_b[j] + A170879_b[j + 1] - 1;
                else
                    val = (seq_t)2 * A170879_b[j] + A170879_b[j + 1];
            }
            A170879_b[k] = val;
            A170879_p[k] = (k == 0) ? val : (seq_t)(A170879_p[k - 1] + val);
        }
        A170879_len = needed;
    }
    return A170879_p[n];
}
