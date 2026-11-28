/*
 * A303826  Hankel transform of A001246.
 * https://oeis.org/A303826
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, changed
 * Formula:   a(n) = det[ A001246(i+j) ]_{0<=i,j<=n}, where A001246(k) =
 *            C(k)^2, C(0) = 1, C(k+1) = C(k)*2*(2k+1)/(k+2). Computed with
 *            fraction-free Bareiss elimination, keeping each entry as a sign
 *            and a magnitude
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 3, u64 n <= 5, u128 n <= 6,
 *            big any n
 * Validated: full, pass, 42 terms through n = 41 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A001246_a(idx_t n) {
    seq_t c = 1;
    idx_t k;
    for (k = 0; k < n; k++) {
        c = c * (seq_t)(2 * (2 * k + 1));
        c = c / (seq_t)(k + 2);
    }
    return c * c;
}

seq_t a(idx_t n) {
    int N = (int)n + 1;
    int i, j, k;
    seq_t *M = mem_new(seq_t, (long long)N * N);
    unsigned char *neg = mem_new(unsigned char, (long long)N * N);
    seq_t prev = 1;
    seq_t result;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            M[i * N + j] = A001246_a((idx_t)(i + j));
    for (k = 0; k < N - 1; k++) {
        for (i = k + 1; i < N; i++) {
            for (j = k + 1; j < N; j++) {
                seq_t t1 = M[i * N + j] * M[k * N + k];
                seq_t t2 = M[i * N + k] * M[k * N + j];
                unsigned char s1 = neg[i * N + j];
                unsigned char s2 = (unsigned char)(neg[i * N + k] ^ neg[k * N + j]);
                seq_t mag;
                unsigned char sg;
                if (s1 != s2) {
                    mag = t1 + t2;
                    sg = s1;
                } else if (t1 >= t2) {
                    mag = t1 - t2;
                    sg = s1;
                } else {
                    mag = t2 - t1;
                    sg = (unsigned char)!s1;
                }
                mag = mag / prev;
                if (mag == 0) sg = 0;
                M[i * N + j] = mag;
                neg[i * N + j] = sg;
            }
        }
        prev = M[k * N + k];
    }
    result = M[(N - 1) * N + (N - 1)];
    mem_free(M);
    mem_free(neg);
    return result;
}
