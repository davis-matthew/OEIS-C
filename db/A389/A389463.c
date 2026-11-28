/*
 * A389463  Numbers k for which A389461(k) is a positive multiple of
 *          (k-A075423(k)).
 * https://oeis.org/A389463
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with s = sigma(k)-(rad(k)-1)-k > 0 and s == 0 mod
 *            (k-rad(k)+1); found by search with cached terms
 * Range:     u8 n <= 12, u16 n <= 1642, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static idx_t *A389463_terms = 0;
static size_t A389463_cnt = 0, A389463_cap = 0;
static idx_t A389463_next = 1;

static int A389463_test(idx_t k)
{
    idx_t t = k;
    seq_t sig = 1, rad = 1;
    for (idx_t p = 2; p * p <= t; ++p) {
        if (t % p == 0) {
            seq_t term = 1, pw = 1;
            while (t % p == 0) {
                t /= p;
                pw *= (seq_t)p;
                term += pw;
            }
            sig *= term;
            rad *= (seq_t)p;
        }
    }
    if (t > 1) {
        sig *= ((seq_t)t + 1);
        rad *= (seq_t)t;
    }
    seq_t s = sig - rad + 1;
    seq_t kk = (seq_t)k;
    if (!(s > kk)) return 0;
    seq_t v = s - kk;
    seq_t d = kk - rad + 1;
    return (v % d) == 0;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A389463_cnt < (size_t)n) {
        idx_t k = A389463_next++;
        if (A389463_test(k)) {
            if (A389463_cnt == A389463_cap) {
                size_t nc = A389463_cap ? A389463_cap * 2 : 1024;
                A389463_terms = (idx_t *)realloc(A389463_terms, nc * sizeof(idx_t));
                A389463_cap = nc;
            }
            A389463_terms[A389463_cnt++] = k;
        }
    }
    return (seq_t)A389463_terms[n - 1];
}
