/*
 * A392690  a(n) = denominator( (-1)^(n-1)*H(2*n)/(2*n + 1) ), where H(n) is
 *          the n-th harmonic number.
 * https://oeis.org/A392690
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = denominator(H(2n)/(2n+1)); H(2n) is an exact rational, extended incrementally
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 12, u64 n <= 21, u128 n <= 44,
 *            big any n
 * Validated: full, pass, 1145 terms through n = 1144 (2026-11-26)
 * Helpers:   bigrat
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/bigrat.h"

static br A392690_H;
static uint64_t A392690_K = 0;

seq_t a(idx_t n)
{
    if (n == 0) return 1;
    br t = {0}, u = {0};
    uint64_t m = 2 * (uint64_t)n;
    if (A392690_K == 0 || m < A392690_K) { br_set_i64(&A392690_H, 0, 1); A392690_K = 0; }
    while (A392690_K < m) {
        A392690_K++;
        br_set_i64(&t, 1, A392690_K);
        br_add(&u, &A392690_H, &t);
        br_copy(&A392690_H, &u);
    }
    br_set_i64(&t, 1, m + 1);
    br_mul(&u, &A392690_H, &t);
    seq_t res = br_den_seq(&u);
    br_free(&t); br_free(&u);
    return res;
}
