/*
 * A157638  Triangle of the elementwise product of binomial coefficients with
 *          q-binomial coefficients [n,k] for q = 2.
 * https://oeis.org/A157638
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = C(n,k) * [n,k]_q, both triangles built by their Pascal rules
 * Range:     u8 n <= 16, u16 n <= 30, u32 n <= 58, u64 n <= 125,
 *            u128 n <= 240, big any n
 * Validated: full, pass, 1275 terms through n = 1274 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* Row r of the q-Pascal triangle from [i,k] = [i-1,k-1] + q^k [i-1,k]
   (additions and multiplications only: exact mod 2^w in fixed widths, exact
   in the big build). B holds the ordinary binomials, built alike. */
seq_t a(idx_t n)
{
    const int64_t Q = 2;
    uint64_t N = (uint64_t)n, r = 0;
    while ((r + 1) * (r + 2) / 2 <= N) r++;
    uint64_t k = N - r * (r + 1) / 2;
    seq_t *T = mem_new(seq_t, r + 1), *B = NULL, *qp = mem_new(seq_t, r + 1);
    B = mem_new(seq_t, r + 1);
    qp[0] = 1;
    for (uint64_t i = 1; i <= r; i++) qp[i] = qp[i - 1] * (seq_t)Q;
    T[0] = 1; if (B) B[0] = 1;
    for (uint64_t i = 1; i <= r; i++) {
        T[i] = 1;
        for (uint64_t j = i - 1; j >= 1; j--) T[j] = T[j - 1] + qp[j] * T[j];
        for (uint64_t j = i; j >= 1; j--) B[j] = B[j] + B[j - 1];
    }
    seq_t v = T[k] * B[k];
    mem_free(T); mem_free(qp);
    mem_free(B);
    return v;
}
