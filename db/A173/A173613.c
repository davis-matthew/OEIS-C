/*
 * A173613  Even bisection of A173610.
 * https://oeis.org/A173613
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = b(n-1)*b(n) for n>0, a(0)=1, where b = A173611 is the
 *            self-convolution of A173610 (c(m) below). A173610: c(0)=1,
 *            c(2k+1)=b(k)^2, c(2k)=b(k-1)*b(k) (k>=1)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 12, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)1;
    size_t cnt = (size_t)n + 1;
    seq_t *c = mem_new(seq_t, cnt);
    seq_t *b = mem_new(seq_t, cnt);
    for (size_t m = 0; m < cnt; ++m) {
        if (m == 0) {
            c[0] = (seq_t)1;
        } else if (m & 1) {
            size_t k = (m - 1) >> 1;
            c[m] = b[k] * b[k];
        } else {
            size_t k = m >> 1;
            c[m] = b[k - 1] * b[k];
        }
        seq_t s = (seq_t)0;
        for (size_t i = 0; i <= m; ++i) s += c[i] * c[m - i];
        b[m] = s;
    }
    seq_t res = b[cnt - 2] * b[cnt - 1];
    mem_free(c);
    mem_free(b);
    return res;
}
