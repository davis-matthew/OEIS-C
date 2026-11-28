/*
 * A331338  E.g.f.: Sum_{k>=1} (1 - sech(x^k)) (even powers only).
 * https://oeis.org/A331338
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = -(2*n)! * Sum_{d|n} A028296(d)/(2*d)!, with A028296(d) =
 *            (-1)^d*m(d), m(k) = |Euler number E_{2k}|
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 6, u64 n <= 10, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 15 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *M_ = NULL;
static size_t M_cap = 0;
static idx_t M_max = 0;

static void ensure_M(idx_t n)
{
    if (M_ == NULL) {
        M_cap = 16;
        M_ = mem_new(seq_t, M_cap);
        M_[0] = 1;
        M_max = 0;
    }
    if ((size_t)n >= M_cap) {
        size_t nc = M_cap;
        while (nc <= (size_t)n) nc <<= 1;
        seq_t *t = mem_resize(seq_t, M_, nc);
        for (size_t i = M_cap; i < nc; ++i) t[i] = 0;
        M_ = t;
        M_cap = nc;
    }
    for (idx_t k = M_max + 1; k <= n; ++k) {
        seq_t P = 0, N = 0;
        seq_t binom = 1; /* C(2k, 2i) */
        for (idx_t i = 0; i < k; ++i) {
            seq_t term = M_[i] * binom;
            /* sign of term is (-1)^(k+1+i) */
            if (((k + 1 + i) & 1) == 0) P += term; else N += term;
            if (i < k - 1) {
                seq_t aik = (seq_t)k * 2 - (seq_t)i * 2;
                seq_t num = aik * (aik - 1);
                seq_t den = ((seq_t)i * 2 + 2) * ((seq_t)i * 2 + 1);
                binom = (binom * num) / den;
            }
        }
        M_[k] = P - N;
    }
    if (n > M_max) M_max = n;
}

seq_t a(idx_t n)
{
    ensure_M(n);
    seq_t P = 0, N = 0;
    for (idx_t d = 1; d <= n; ++d) {
        if (n % d != 0) continue;
        seq_t prod = M_[d];
        for (idx_t j = 2 * d + 1; j <= 2 * n; ++j) prod *= (seq_t)j;
        /* term = (-1)^(d+1) * prod */
        if (d & 1) P += prod; else N += prod;
    }
    return P - N;
}
