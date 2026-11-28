/*
 * A058670  McKay-Thompson series of class 41A for Monster.
 * https://oeis.org/A058670
 *
 * Offset:    -1    (a(-1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [q^(n+1)] (G(q^41)*H(q) - q^8*H(q^41)*G(q))^2, where G =
 *            g.f. of A003114 (parts 1,4 mod 5) and H = g.f. of A003106 (parts
 *            2,3 mod 5)
 * Range:     u8 n <= 21, u16 n <= 62, u32 n <= 195, u64 n <= 662,
 *            u128 n <= 2384, big any n
 * Validated: full, pass, 2502 terms through n = 2500 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n < -1) return 0;
    idx_t N = n + 1;
    size_t len = (size_t)N + 1;
    seq_t *G = mem_new(seq_t, len);
    seq_t *H = mem_new(seq_t, len);
    seq_t *A = mem_new(seq_t, len);
    seq_t *B = mem_new(seq_t, len);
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

    /* A = G(q^41)*H(q), B = q^8*H(q^41)*G(q) */
    for (i = 0; i <= N; i++) {
        seq_t sa = 0, sb = 0;
        for (j = 0; 41 * j <= i; j++) {
            sa += G[j] * H[i - 41 * j];
            if (i - 8 - 41 * j >= 0) sb += H[j] * G[i - 8 - 41 * j];
        }
        A[i] = sa;
        B[i] = sb;
    }

    seq_t pos = 0, neg = 0;
    for (i = 0; i <= N; i++) {
        pos += A[i] * A[N - i];
        pos += B[i] * B[N - i];
        neg += A[i] * B[N - i];
    }
    neg = neg + neg;
    seq_t res = pos - neg;

    mem_free(G);
    mem_free(H);
    mem_free(A);
    mem_free(B);
    return res;
}
