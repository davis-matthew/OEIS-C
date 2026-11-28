/*
 * A072874  Numbers k such that A000213(k) == 1 (mod k).
 * https://oeis.org/A072874
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th k >= 1 such that A000213(k) == 1 (mod k), where
 *            A000213(m) = A000213(m-1)+A000213(m-2)+A000213(m-3),
 *            A000213(0)=A000213(1)=A000213(2)=1; found by search using 3x3
 *            matrix power mod k
 * Range:     u8 n <= 23, u16 n <= 1756, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

typedef struct { uint64_t m[3][3]; } A072874_mat;

static A072874_mat A072874_mul(const A072874_mat *a, const A072874_mat *b, uint64_t mod)
{
    A072874_mat r;
    int i, j, l;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++) {
            uint64_t s = 0;
            for (l = 0; l < 3; l++)
                s = (s + (a->m[i][l] * b->m[l][j]) % mod) % mod;
            r.m[i][j] = s;
        }
    return r;
}

static int A072874_ok(uint64_t k)
{
    A072874_mat res, base;
    uint64_t e = k, s;
    int i, j;
    if (k == 1) return 1;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++) {
            res.m[i][j] = (i == j) ? 1 % k : 0;
            base.m[i][j] = 0;
        }
    base.m[0][1] = 1 % k;
    base.m[1][2] = 1 % k;
    base.m[2][0] = 1 % k;
    base.m[2][1] = 1 % k;
    base.m[2][2] = 1 % k;
    while (e) {
        if (e & 1) res = A072874_mul(&res, &base, k);
        e >>= 1;
        if (e) base = A072874_mul(&base, &base, k);
    }
    s = (res.m[0][0] + res.m[0][1] + res.m[0][2]) % k;
    return s == 1 % k;
}

static uint64_t *A072874_terms = 0;
static uint64_t A072874_cnt = 0, A072874_cap = 0, A072874_next = 1;

seq_t a(idx_t n)
{
    while (A072874_cnt < (uint64_t)n) {
        if (A072874_ok(A072874_next)) {
            if (A072874_cnt == A072874_cap) {
                A072874_cap = A072874_cap ? A072874_cap * 2 : 1024;
                A072874_terms = (uint64_t *)realloc(A072874_terms, A072874_cap * sizeof(uint64_t));
            }
            A072874_terms[A072874_cnt++] = A072874_next;
        }
        A072874_next++;
    }
    return (seq_t)A072874_terms[n - 1];
}
