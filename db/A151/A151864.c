/*
 * A151864  If A151863 is regarded as a triangle then the rows converge to
 *          this sequence.
 * https://oeis.org/A151864
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*A151863(n) + A151863(n+1), where A151863(0)=1,
 *            A151863(1)=0, A151863(2)=2, and for m>=3, m=2^i+j (0<=j<2^i):
 *            A151863(m)=2*A151863(j)+A151863(j+1), plus 1 if j=2^i-1
 * Range:     u8 n <= 59, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 69 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A151864_base(idx_t n, seq_t *out_next)
{
    size_t N = (size_t)n + 2;
    seq_t *c = mem_new(seq_t, N + 1);
    if (!c) exit(1);
    for (size_t i = 0; i <= N; ++i) {
        if (i == 0) c[i] = (seq_t)1;
        else if (i == 1) c[i] = (seq_t)0;
        else if (i == 2) c[i] = (seq_t)2;
        else {
            size_t p = 1;
            while ((p << 1) <= i) p <<= 1;
            size_t j = i - p;
            seq_t v = 2 * c[j] + c[j + 1];
            if (j == p - 1) ++v;
            c[i] = v;
        }
    }
    seq_t r = c[(size_t)n];
    *out_next = c[(size_t)n + 1];
    mem_free(c);
    return r;
}

seq_t a(idx_t n)
{
    seq_t nx;
    seq_t cur = A151864_base(n, &nx);
    return 2 * cur + nx;
}
