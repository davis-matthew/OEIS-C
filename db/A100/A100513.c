/*
 * A100513  Denominator of Sum_{k=0..n} 1/C(2*n,2*k).
 * https://oeis.org/A100513
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, frac
 * Formula:   with m = 2n: Sum_k 1/C(m,k) = (m+1)/2^(m+1) Sum_{j=1..m+1} 2^j/j and
 *            Sum_k (-1)^k/C(m,k) = 2(m+1)/(m+2), so the even-k sum is the half-sum of the two;
 *            a(n) = its denominator (exact rationals)
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 13, u64 n <= 25, u128 n <= 49,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   bigrat
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bigrat.h"

seq_t a(idx_t n)
{
    static br H = {{0}, {0}, 0};              /* Sum_{j=1..at} 2^j/j */
    static uint64_t at = 0;
    uint64_t m = 2 * (uint64_t)n;
    br t = {{0}, {0}, 0}, A = {{0}, {0}, 0};
    if (!at || m + 1 < at) { br_set_i64(&H, 0, 1); at = 0; }
    while (at < m + 1) {
        at++;
        br_set_i64(&t, 1, at);
        bn_pow_u64(&t.num, 2, at);
        br_norm(&t);
        br_add(&H, &H, &t);
    }
    br_copy(&A, &H);
    br_mul_i64(&A, (int64_t)(m + 1), 1);
    bn p = {0};
    bn_pow_u64(&p, 2, m + 1);
    bn_mul(&A.den, &A.den, &p);
    br_norm(&A);
    br_set_i64(&t, (int64_t)(2 * (m + 1)), m + 2);
    br_add(&A, &A, &t);
    br_mul_i64(&A, 1, 2);
    seq_t v = br_den_seq(&A);
    br_free(&t); br_free(&A); bn_free(&p);
    return v;
}
