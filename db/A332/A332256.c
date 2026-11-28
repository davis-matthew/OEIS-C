/*
 * A332256  Expansion of e.g.f. 1 / (2 - exp(sinh(x))).
 * https://oeis.org/A332256
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = Sum_{k=1..n} binomial(n,k) * A003724(k) *
 *            a(n-k), where A003724(0)=1 and A003724(m) = Sum_{k odd, 1<=k<=m}
 *            binomial(m-1,k-1) * A003724(m-k)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 11, u64 n <= 18, u128 n <= 30,
 *            big any n
 * Validated: full, pass, 201 terms through n = 200 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A332256_vals = NULL;
static idx_t A332256_cnt = 0;

static void A332256_build(idx_t N) {
    size_t S = (size_t)N;
    seq_t *C = mem_new(seq_t, S * S);
    seq_t *B = mem_new(seq_t, S);
    seq_t *V = mem_new(seq_t, S);
    size_t i, j, k;
    for (i = 0; i < S; i++) {
        C[i * S] = 1;
        for (j = 1; j <= i; j++) {
            C[i * S + j] = C[(i - 1) * S + j - 1] + (j <= i - 1 ? C[(i - 1) * S + j] : (seq_t)0);
        }
    }
    B[0] = 1;
    for (i = 1; i < S; i++) {
        seq_t s = 0;
        for (k = 1; k <= i; k += 2) s += C[(i - 1) * S + (k - 1)] * B[i - k];
        B[i] = s;
    }
    V[0] = 1;
    for (i = 1; i < S; i++) {
        seq_t s = 0;
        for (k = 1; k <= i; k++) s += C[i * S + k] * B[k] * V[i - k];
        V[i] = s;
    }
    mem_free(C);
    mem_free(B);
    if (A332256_vals != NULL) mem_free(A332256_vals);
    A332256_vals = V;
    A332256_cnt = N;
}

seq_t a(idx_t n) {
    if (n >= A332256_cnt) {
        idx_t N = n + 1;
        if (N < 2 * A332256_cnt) N = 2 * A332256_cnt;
        if (N < 32) N = 32;
        A332256_build(N);
    }
    return A332256_vals[n];
}
