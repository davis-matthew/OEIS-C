/*
 * A165602  Positions of zeros in A165601.
 * https://oeis.org/A165602
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 0 with Sum_{i=0..2k+1} J(i,4k+3) = 0, found by
 *            search. Write m = 4k+3 = s*w^2 with s squarefree. Then the sum
 *            equals S(s) * Prod_{p | m, p does not divide s} (1 - J(p,s)),
 *            where S(s) = Sum_{i=1..(s-1)/2} J(i,s) > 0 (class number
 *            formula, s == 3 mod 4). So the sum is 0 exactly whe...
 * Range:     u8 n <= 17, u16 n <= 5190, u32 n <= 21422, u64 n <= 21422,
 *            u128 n <= 21422, big any n
 * Validated: full, pass, 21423 terms through n = 21422 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static int A165602_jac(uint64_t a, uint64_t n) {
    if (n == 0) return 0;
    a %= n;
    if (a == 0) return 0;
    int res = 1;
    while (a != 0) {
        while ((a & 1) == 0) {
            a >>= 1;
            uint64_t r = n & 7;
            if (r == 3 || r == 5) res = -res;
        }
        uint64_t t = a; a = n; n = t;
        if ((a & 3) == 3 && (n & 3) == 3) res = -res;
        a %= n;
    }
    return (n == 1) ? res : 0;
}

static bool A165602_is_zero(uint64_t k) {
    uint64_t m = 4 * k + 3;
    uint64_t s = 1;
    uint64_t qp[24];
    int nq = 0;
    uint64_t t = m;
    for (uint64_t p = 3; p * p <= t; p += 2) {
        if (t % p == 0) {
            int e = 0;
            while (t % p == 0) { t /= p; e++; }
            if (e & 1) s *= p; else qp[nq++] = p;
        }
    }
    if (t > 1) s *= t;
    for (int j = 0; j < nq; j++)
        if (A165602_jac(qp[j], s) == 1) return true;
    return false;
}

static uint64_t *A165602_zs = 0;
static size_t A165602_cnt = 0, A165602_cap = 0;
static uint64_t A165602_next = 0;

seq_t a(idx_t n)
{
    while (A165602_cnt <= (size_t)n) {
        uint64_t k = A165602_next++;
        if (A165602_is_zero(k)) {
            if (A165602_cnt == A165602_cap) {
                A165602_cap = A165602_cap ? A165602_cap * 2 : 1024;
                A165602_zs = (uint64_t *)realloc(A165602_zs, A165602_cap * sizeof(uint64_t));
            }
            A165602_zs[A165602_cnt++] = k;
        }
    }
    return (seq_t)A165602_zs[n];
}
