/*
 * A058704  McKay-Thompson series of class 51A for the Monster group.
 * https://oeis.org/A058704
 *
 * Offset:    -1    (a(-1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [q^(n+1)] A*B, A = G(q^17)*G(q^3) + q^4*H(q^17)*H(q^3), B
 *            = G(q^51)*H(q) - q^10*H(q^51)*G(q), G = g.f. of A003114, H =
 *            g.f. of A003106
 * Range:     u8 n <= 28, u16 n <= 79, u32 n <= 247, u64 n <= 831,
 *            u128 n <= 2979, big n <= 5479
 * Validated: full, timeout, 5481 terms through n = 5479 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t N = n + 1;
    if (N < 0) return 0;
    size_t sz = (size_t)N + 1;
    seq_t *G = mem_new(seq_t, sz);
    seq_t *H = mem_new(seq_t, sz);
    seq_t *A = mem_new(seq_t, sz);
    seq_t *B1 = mem_new(seq_t, sz);
    seq_t *B2 = mem_new(seq_t, sz);
    idx_t i, j, p;

    G[0] = 1;
    H[0] = 1;
    for (p = 1; p <= N; p++) {
        int r = (int)(p % 5);
        if (r == 1 || r == 4) {
            for (i = p; i <= N; i++) G[i] += G[i - p];
        } else if (r == 2 || r == 3) {
            for (i = p; i <= N; i++) H[i] += H[i - p];
        }
    }

    for (i = 0; 17 * i <= N; i++) {
        for (j = 0; 17 * i + 3 * j <= N; j++) {
            idx_t k = 17 * i + 3 * j;
            A[k] += G[i] * G[j];
            if (k + 4 <= N) A[k + 4] += H[i] * H[j];
        }
    }
    for (i = 0; 51 * i <= N; i++) {
        for (j = 0; 51 * i + j <= N; j++) {
            idx_t k = 51 * i + j;
            B1[k] += G[i] * H[j];
            if (k + 10 <= N) B2[k + 10] += H[i] * G[j];
        }
    }

    seq_t pos = 0, neg = 0;
    for (i = 0; i <= N; i++) {
        pos += A[i] * B1[N - i];
        neg += A[i] * B2[N - i];
    }
    seq_t res = pos - neg;

    mem_free(G);
    mem_free(H);
    mem_free(A);
    mem_free(B1);
    mem_free(B2);
    return res;
}
