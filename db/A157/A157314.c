/*
 * A157314  G.f.: A(x) = exp( Sum_{n>=1} A157313(n)*x^n/n ) = 1/Product_{n>=1}
 *          (1 - A157313(n-1)*x^n).
 * https://oeis.org/A157314
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   A(x) = 1/Product_{k>=1} (1 - A157313(k-1)*x^k), where A157313(m)
 *            = Sum_{d|m} d*A157313(d-1)^(m/d), A157313(0)=1 (A157313(1)=1
 *            matches the offset)
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 13, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A157314_pw(seq_t b, idx_t e)
{
    seq_t r = (seq_t)1;
    while (e > 0) {
        if (e & 1) r = r * b;
        e >>= 1;
        if (e > 0) b = b * b;
    }
    return r;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    /* b[m] = A157313(m), m = 0..n-1 */
    seq_t *b = mem_new(seq_t, (size_t)n + 1);
    seq_t *f = mem_new(seq_t, (size_t)n + 1);
    if (!b || !f) abort();
    b[0] = (seq_t)1;
    for (idx_t m = 1; m < n; ++m) {
        seq_t s = (seq_t)0;
        for (idx_t d = 1; d <= m; ++d) {
            if (m % d == 0) {
                s += (seq_t)d * A157314_pw(b[d - 1], m / d);
            }
        }
        b[m] = s;
    }
    f[0] = (seq_t)1;
    for (idx_t k = 1; k <= n; ++k) {
        seq_t c = b[k - 1];
        for (idx_t m = k; m <= n; ++m) {
            f[m] += c * f[m - k];
        }
    }
    seq_t res = f[n];
    mem_free(b);
    mem_free(f);
    return res;
}
