/*
 * A246599  Number of connected trivalent bipartite labeled graphs with 2n
 *          labeled nodes.
 * https://oeis.org/A246599
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = binomial(2*n-1, n)*A001501(n) - Sum_{k=1..n-1}
 *            binomial(2*n-1, 2*k)*binomial(2*k, k)*A001501(k)*a(n-k), a(m) =
 *            0 for m < 3
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 6, u64 n <= 9, u128 n <= 14,
 *            big any n
 * Validated: full, pass, 48 terms through n = 50 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t u128_to_seq_a246599(unsigned __int128 u)
{
    seq_t r = 0;
    int k;
    for (k = 3; k >= 0; k--) {
        r = r * 65536ULL;
        r = r * 65536ULL;
        r += (seq_t)(uint64_t)(uint32_t)(u >> (32 * k));
    }
    return r;
}

static int a246599_big(void) {
    seq_t x = 1;
    int i;
    for (i = 0; i < 140; i++) x *= 2;
    return x != 0;
}

/* fill A[0..n] with A001501 values */
static void a246599_fill(seq_t *A, long long n) {
    long long i;
    A[0] = 1;
    if (n >= 1) A[1] = 0;
    if (n >= 2) A[2] = 0;
    if (a246599_big()) {
        seq_t b1 = 0, b2 = 0, b3 = 1, b4 = 0;
        for (i = 3; i <= n; i++) {
            seq_t N = (seq_t)i;
            seq_t c = (seq_t)12 * ((seq_t)3 * N - 5);
            seq_t t1 = (seq_t)9 * N * ((seq_t)3 * N * N - (seq_t)5 * N + 4) * (N - 1) * b1;
            seq_t t2 = (seq_t)3 * (N - 2) * N * ((seq_t)3 * N + 1) * (N - 1) * (N - 1) * b2;
            seq_t t3 = (N - 2) * (N - 2) * N * ((seq_t)9 * N * N - (seq_t)30 * N + 13) * (N - 1) * (N - 1) * b3;
            seq_t t4 = (N - 3) * (N - 3) * (N - 2) * (N - 2) * N * ((seq_t)3 * N - 2) * (N - 1) * (N - 1) * b4;
            seq_t r = ((t1 + t2 + t3) - t4) / c;
            b4 = b3; b3 = b2; b2 = b1; b1 = r;
            A[i] = r;
        }
    } else {
        typedef unsigned __int128 u128;
        u128 a1 = 0, a2 = 0, a3 = 1, a4 = 0;
        for (i = 3; i <= n; i++) {
            u128 N = (u128)i;
            u128 c = (u128)12 * (3 * N - 5);
            u128 t1 = 9 * N * (3 * N * N - 5 * N + 4) * (N - 1) * a1;
            u128 t2 = 3 * (N - 2) * N * (3 * N + 1) * (N - 1) * (N - 1) * a2;
            u128 t3 = (N - 2) * (N - 2) * N * (9 * N * N - 30 * N + 13) * (N - 1) * (N - 1) * a3;
            u128 t4 = (N - 3) * (N - 3) * (N - 2) * (N - 2) * N * (3 * N - 2) * (N - 1) * (N - 1) * a4;
            u128 r = (t1 + t2 + t3 - t4) / c;
            a4 = a3; a3 = a2; a2 = a1; a1 = r;
            A[i] = u128_to_seq_a246599(r);
        }
    }
}

seq_t a(idx_t n) {
    long long nn = (long long)n;
    long long N = 2 * nn;
    long long W = N + 1;
    long long i, j, m, k;
    seq_t *A = mem_new(seq_t, nn + 1);
    seq_t *R = mem_new(seq_t, nn + 1);
    seq_t *P = mem_new(seq_t, W * W);
    seq_t res;
    a246599_fill(A, nn);
    for (i = 0; i <= N; i++) {
        P[i * W] = 1;
        for (j = 1; j <= i; j++)
            P[i * W + j] = P[(i - 1) * W + j - 1] + (j <= i - 1 ? P[(i - 1) * W + j] : (seq_t)0);
    }
    for (m = 0; m <= nn; m++) R[m] = 0;
    for (m = 3; m <= nn; m++) {
        seq_t pos = P[(2 * m - 1) * W + m] * A[m];
        seq_t sub = 0;
        for (k = 1; k <= m - 3; k++) {
            if (R[m - k] == 0) continue;
            sub += P[(2 * m - 1) * W + 2 * k] * P[(2 * k) * W + k] * A[k] * R[m - k];
        }
        R[m] = pos - sub;
    }
    res = R[nn];
    mem_free(A);
    mem_free(R);
    mem_free(P);
    return res;
}
