/*
 * A151714  When A151552 is written as a triangle the rows converge to this.
 * https://oeis.org/A151714
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1, a(n) = A151553(n-1) for n >= 1, where A151553 has g.f.
 *            (1+x)*Product_{k>=1} (1 + x^(2^k-1) + x^(2^k)). A151553
 *            recurrence: b(0)=1, b(1)=b(2)=2, b(2^m-1)=2, b(2^m)=3,
 *            b(2^m-2)=m; otherwise for k=2^i+j (0 <= j < 2^i-1),
 *            b(k)=b(j)+b(j+1)
 * Range:     u8 n <= 92, u16 n <= 92, u32 n <= 92, u64 n <= 92, u128 n <= 92,
 *            big any n
 * Validated: partial, pass, 93 terms through n = 92 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include "../utils/mem.h"

static idx_t A151714_flog2(idx_t x)
{
    idx_t r = 0;
    while (x > 1) {
        x >>= 1;
        r++;
    }
    return r;
}

static seq_t *A151714_cache = NULL;
static size_t A151714_cap = 0;
static idx_t A151714_len = 0;

static seq_t A151714_b(idx_t n)
{
    if (n >= A151714_len) {
        size_t needed = (size_t)n + 1;
        if (A151714_cap < needed) {
            size_t nc = A151714_cap ? A151714_cap * 2 : 64;
            if (nc < needed) nc = needed;
            seq_t *p = mem_resize(seq_t, A151714_cache, nc);
            if (!p) abort();
            A151714_cache = p;
            A151714_cap = nc;
        }
        for (idx_t k = A151714_len; k <= n; ++k) {
            if (k == 0) {
                A151714_cache[k] = (seq_t)1;
            } else if (k == 1 || k == 2) {
                A151714_cache[k] = (seq_t)2;
            } else if ((k & (k - 1)) == 0) {
                A151714_cache[k] = (seq_t)3;
            } else if (((k + 1) & k) == 0) {
                A151714_cache[k] = (seq_t)2;
            } else if (((k + 2) & (k + 1)) == 0) {
                A151714_cache[k] = (seq_t)A151714_flog2(k + 2);
            } else {
                idx_t i = A151714_flog2(k);
                idx_t j = k - ((idx_t)1 << i);
                A151714_cache[k] = A151714_cache[j] + A151714_cache[j + 1];
            }
        }
        A151714_len = n + 1;
    }
    return A151714_cache[n];
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    return A151714_b(n - 1);
}
