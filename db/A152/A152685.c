/*
 * A152685  Triangle read by rows, A100861(n,k) * A118930(k).
 * https://oeis.org/A152685
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(n,k) = n!/(k!(n-2k)!2^k) * A118930(k), 0<=k<=floor(n/2), read
 *            by rows; A118930(m) = Sum_{j=0..floor(m/2)} m!/(j!(m-2j)!2^j) *
 *            A118930(j), A118930(0)=1
 * Range:     u8 n <= 18, u16 n <= 39, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 51 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t bessel_T(idx_t r, idx_t k)
{
    seq_t A = 1;
    for (idx_t j = 1; j <= k; ++j) {
        seq_t n1 = (seq_t)r - (seq_t)(2 * j) + 2;
        seq_t n2 = (seq_t)r - (seq_t)(2 * j) + 1;
        A = (A * n1 * n2) / ((seq_t)2 * (seq_t)j);
    }
    return A;
}

static seq_t involution_A118930(idx_t m)
{
    seq_t *c = mem_new(seq_t, (size_t)m + 1);
    if (!c) return 0;
    c[0] = 1;
    for (idx_t i = 1; i <= m; ++i) {
        seq_t sum = 0;
        for (idx_t k = 0; k <= i / 2; ++k)
            sum += c[(size_t)k] * bessel_T(i, k);
        c[(size_t)i] = sum;
    }
    seq_t res = c[(size_t)m];
    mem_free(c);
    return res;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while (n >= r / 2 + 1) {
        n -= r / 2 + 1;
        ++r;
    }
    idx_t k = n;
    return bessel_T(r, 2 * 0 + k) * involution_A118930(k);
}
