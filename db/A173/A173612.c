/*
 * A173612  Odd bisection of A173610.
 * https://oeis.org/A173612
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A173610(2n+1) = b(n)^2, where b = A173611 is the
 *            self-convolution of A173610. A173610: c(0) = 1, c(2k+1) =
 *            b(k)^2, c(2k) = b(k-1)*b(k) for k >= 1
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 11, u64 n <= 19, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 19 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    size_t cnt = (size_t)n + 1;
    seq_t *c = mem_new(seq_t, cnt + 1);
    seq_t *b = mem_new(seq_t, cnt + 1);
    c[0] = (seq_t)1;
    /* c[m] for m = 1..n, b[j] computed once c[0..j] known */
    b[0] = (seq_t)1;
    for (size_t m = 1; m <= (size_t)n; ++m) {
        /* ensure b[k] is known for the k needed (k <= m/2 < m) */
        if (m & 1) {
            size_t k = (m - 1) / 2;
            c[m] = b[k] * b[k];
        } else {
            size_t k = m / 2;
            c[m] = b[k - 1] * b[k];
        }
        /* compute b[m] now that c[0..m] are known */
        seq_t s = (seq_t)0;
        for (size_t i = 0; i <= m; ++i) {
            s += c[i] * c[m - i];
        }
        b[m] = s;
    }
    seq_t r = b[(size_t)n] * b[(size_t)n];
    mem_free(c);
    mem_free(b);
    return r;
}
