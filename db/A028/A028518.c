/*
 * A028518  Character of extremal vertex operator algebra of rank 32.
 * https://oeis.org/A028518
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = [x^n] (A(x)^4 - 992*x*A(x)), where A(x) = sum A007245(k)
 *            x^k = E_4(x)/f(-x)^8
 * Range:     u8 n <= 1, u16 n <= 1, u32 n <= 3, u64 n <= 11, u128 n <= 13,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 13 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *c28518_A = NULL;
static idx_t c28518_len = 0;

static void c28518_build(idx_t len) {
    idx_t k, i, d, m;
    int r;
    seq_t *P, *S3, *A;
    if (len <= c28518_len) return;
    P = mem_new(seq_t, (size_t)len);
    S3 = mem_new(seq_t, (size_t)len);
    A = mem_new(seq_t, (size_t)len);
    for (i = 0; i < len; i++) { P[i] = 0; S3[i] = 0; A[i] = 0; }
    P[0] = 1;
    for (r = 0; r < 8; r++)
        for (k = 1; k < len; k++)
            for (i = k; i < len; i++)
                P[i] += P[i - k];
    for (d = 1; d < len; d++) {
        seq_t cube = (seq_t)d * (seq_t)d * (seq_t)d;
        for (m = d; m < len; m += d) S3[m] += cube;
    }
    for (i = 0; i < len; i++) {
        seq_t s = P[i];
        for (k = 1; k <= i; k++)
            s += P[i - k] * (S3[k] * 240);
        A[i] = s;
    }
    mem_free(P);
    mem_free(S3);
    if (c28518_A != NULL) mem_free(c28518_A);
    c28518_A = A;
    c28518_len = len;
}

seq_t a(idx_t n) {
    idx_t i, j;
    seq_t *B;
    seq_t r = 0;
    c28518_build(n + 1);
    B = mem_new(seq_t, (size_t)(n + 1));
    for (i = 0; i <= n; i++) {
        seq_t s = 0;
        for (j = 0; j <= i; j++)
            s += c28518_A[j] * c28518_A[i - j];
        B[i] = s;
    }
    for (i = 0; i <= n; i++)
        r += B[i] * B[n - i];
    mem_free(B);
    if (n >= 1) r -= (seq_t)992 * c28518_A[n - 1];
    return r;
}
