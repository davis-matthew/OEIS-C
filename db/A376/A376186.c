/*
 * A376186  a(n) = denominator of the sum S(n) defined in A376184.
 * https://oeis.org/A376186
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac, base
 * Formula:   a(n) = denominator of S(n) = Sum_{k=1..n} b(k)/c(k), in lowest
 *            terms, where b(1)=5/4, b(2i)=3/2, b(2i+1)=6/5, and c(k) is the
 *            greedy sequence A376184: c(n) = floor(b(n)*q/(b_den*(q-p))) + 1
 *            with S(n-1) = p/q. S(0) = 0/1
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 4, u64 n <= 5, u128 n <= 6,
 *            big any n
 * Validated: partial, pass, 8 terms through n = 8 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t A376186_gcd(seq_t x, seq_t y)
{
    while (y != (seq_t)0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

static idx_t   A376186_max = 0;
static size_t  A376186_cap = 0;
static seq_t  *A376186_p = NULL;
static seq_t  *A376186_q = NULL;

static void A376186_ensure(idx_t need)
{
    if ((idx_t)A376186_cap >= need + 1) return;
    size_t nc = A376186_cap ? A376186_cap << 1 : 16;
    while (nc < (size_t)(need + 1)) nc <<= 1;
    A376186_p = mem_resize(seq_t, A376186_p, nc);
    A376186_q = mem_resize(seq_t, A376186_q, nc);
    for (size_t i = A376186_cap; i < nc; ++i) {
        A376186_p[i] = (seq_t)0;
        A376186_q[i] = (seq_t)0;
    }
    A376186_cap = nc;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;

    if (A376186_max == 0) {
        A376186_ensure(1);
        A376186_p[0] = (seq_t)0;
        A376186_q[0] = (seq_t)1;
    }

    if (n > A376186_max) {
        A376186_ensure(n);
        for (idx_t k = A376186_max + 1; k <= n; ++k) {
            seq_t b_num, b_den;
            if (k == 1) { b_num = (seq_t)5; b_den = (seq_t)4; }
            else if ((k & 1) == 0) { b_num = (seq_t)3; b_den = (seq_t)2; }
            else { b_num = (seq_t)6; b_den = (seq_t)5; }

            seq_t p_prev = A376186_p[k - 1];
            seq_t q_prev = A376186_q[k - 1];

            seq_t diff = q_prev - p_prev;
            seq_t A_num = b_num * q_prev;
            seq_t A_den = b_den * diff;
            seq_t a_k = (A_num / A_den) + (seq_t)1;

            seq_t T_num = b_num;
            seq_t T_den = b_den * a_k;

            seq_t g1 = A376186_gcd(q_prev, T_den);
            seq_t mul1 = T_den / g1;
            seq_t mul2 = q_prev / g1;

            seq_t numer_new = p_prev * mul1 + T_num * mul2;
            seq_t denom_new = q_prev * mul1;

            seq_t g2 = A376186_gcd(numer_new, denom_new);
            A376186_p[k] = numer_new / g2;
            A376186_q[k] = denom_new / g2;
        }
        A376186_max = n;
    }
    return A376186_q[n];
}
