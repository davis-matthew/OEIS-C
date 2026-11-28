/*
 * A151858  If A151857 is regarded as a triangle then the rows converge to
 *          this sequence.
 * https://oeis.org/A151858
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A151857(n) + 2*A151857(n+1), where
 *            A151857(0)=A151857(1)=1, A151857(2)=3, and for m>=3 with
 *            m=2^i+j, 0<=j<2^i: A151857(m) = A151857(j) + 2*A151857(j+1),
 *            plus 1 if j=2^i-1
 * Range:     u8 n <= 26, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 60 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n + 2;
    seq_t *f = mem_new(seq_t, N + 1);
    f[0] = 1;
    f[1] = 1;
    f[2] = 3;
    for (size_t m = 3; m <= (size_t)n + 1; m++) {
        size_t p = 1;
        while ((p << 1) <= m) p <<= 1;
        size_t j = m - p;
        seq_t r = f[j] + (seq_t)2 * f[j + 1];
        if (j == p - 1) r += 1;
        f[m] = r;
    }
    seq_t res = f[(size_t)n] + (seq_t)2 * f[(size_t)n + 1];
    mem_free(f);
    return res;
}
