/*
 * A151848  If A151847 is regarded as a triangle then the rows converge to
 *          this sequence.
 * https://oeis.org/A151848
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A151847(n) + A151847(n+1), where A151847: b(0)=1, b(1)=0,
 *            b(2)=1; for n>=3, n=2^i+j with 0<=j<2^i,
 *            b(n)=b(j)+b(j+1)+(j==2^i-1 ? 1 : 0)
 * Range:     u8 n <= 84, u16 n <= 84, u32 n <= 84, u64 n <= 84, u128 n <= 84,
 *            big any n
 * Validated: partial, pass, 85 terms through n = 84 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t total = n + 2;
    seq_t *b = mem_new(seq_t, (size_t)total);
    for (idx_t i = 0; i < total; ++i) {
        if (i == 0) b[i] = (seq_t)1;
        else if (i == 1) b[i] = (seq_t)0;
        else if (i == 2) b[i] = (seq_t)1;
        else {
            idx_t pw = 1;
            while (pw <= i / 2) pw <<= 1;
            idx_t j = i - pw;
            seq_t v = b[j] + b[j + 1];
            if (j == pw - 1) ++v;
            b[i] = v;
        }
    }
    seq_t r = b[n] + b[n + 1];
    mem_free(b);
    return r;
}
