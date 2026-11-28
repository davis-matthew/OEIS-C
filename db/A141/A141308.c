/*
 * A141308  Euler transform of A141307.
 * https://oeis.org/A141308
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] Product_{k>=1} 1/(1-x^k)^c(k), the Euler transform
 *            of * c(k) = A141307(k) = 2^k * p(k), where p(1) = 1 and * p(m) =
 *            m! - Sum_{k=1..m-1} p(k)*(m-k)! (connected permutations). * Each
 *            factor (1-x^k)^(-c) = Sum_j C(c+j-1, j) x^(k*j), with every
 *            binomial * built exactly as M_j = M_{j-1}*(...
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 10, u64 n <= 16, u128 n <= 28,
 *            big any n
 * Validated: full, pass, 400 terms through n = 400 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *fact = mem_new(seq_t, N + 1);
    seq_t *conn = mem_new(seq_t, N + 1);
    seq_t *b    = mem_new(seq_t, N + 1);
    seq_t *nb   = mem_new(seq_t, N + 1);
    size_t i, k, j;
    seq_t p2 = (seq_t)1;
    seq_t result;

    fact[0] = (seq_t)1;
    for (i = 1; i <= N; i++) fact[i] = fact[i - 1] * (seq_t)i;

    for (i = 1; i <= N; i++) {
        seq_t s = (seq_t)0;
        for (k = 1; k < i; k++) s += conn[k] * fact[i - k];
        conn[i] = fact[i] - s;
    }

    b[0] = (seq_t)1;
    for (k = 1; k <= N; k++) {
        seq_t t, M;
        p2 = p2 * (seq_t)2;
        t = p2 * conn[k];
        for (i = 0; i <= N; i++) nb[i] = b[i];
        M = (seq_t)1;
        for (j = 1; k * j <= N; j++) {
            seq_t jj = (seq_t)j;
            seq_t g = gcd(M, jj);
            seq_t num = t + (seq_t)(j - 1);
            M = (M / g) * (num / (jj / g));
            {
                size_t off = k * j;
                for (i = off; i <= N; i++) nb[i] += M * b[i - off];
            }
        }
        for (i = 0; i <= N; i++) b[i] = nb[i];
    }

    result = b[N];
    mem_free(fact);
    mem_free(conn);
    mem_free(b);
    mem_free(nb);
    return result;
}
