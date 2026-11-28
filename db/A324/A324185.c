/*
 * A324185  Deficiency of n permuted by A163511: a(n) = A033879(A163511(n)) =
 *          2*A163511(n) - sigma(A163511(n)).
 * https://oeis.org/A324185
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, look
 * Formula:   a(n) = 2*A163511(n) - sigma(A163511(n)); A163511(n) = p(r) *
 *            Product_{i=1..r} p(i)^(gap_i), r = popcount(n), gap_i = distance
 *            between consecutive set bits of n; sigma is multiplicative over
 *            that known factorization
 * Range:     i8 n <= 34, i16 n <= 258, i32 n <= 8206, i64 n <= 16384,
 *            i128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t pr[64];
    int cnt = 0;
    for (uint64_t c = 2; cnt < 64; ++c) {
        int ok = 1;
        for (int j = 0; j < cnt && pr[j] * pr[j] <= c; ++j)
            if (c % pr[j] == 0) { ok = 0; break; }
        if (ok) pr[cnt++] = c;
    }

    seq_t m = 1, sg = 1;
    idx_t tmp = n;
    idx_t prev = 0, bitpos = 1;
    int i = 0;
    while (tmp) {
        if (tmp & 1) {
            idx_t e = bitpos - prev - 1;
            prev = bitpos;
            /* the last set bit gets one extra factor of its prime p(r) */
            if ((tmp >> 1) == 0) e += 1;
            seq_t p = (seq_t)pr[i];
            seq_t pw = 1, s = 1;
            for (idx_t t = 0; t < e; ++t) {
                pw *= p;
                s += pw;
            }
            m *= pw;
            sg *= s;
            ++i;
        }
        ++bitpos;
        tmp >>= 1;
    }
    return (seq_t)2 * m - sg;
}
