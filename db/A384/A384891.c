/*
 * A384891  Number of permutations of {1..n} with all distinct lengths of
 *          maximal runs (increasing by 1).
 * https://oeis.org/A384891
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k>=1} k! * D(n,k) * A000255(k-1), a(0)=1, where
 *            D(n,k) = number of partitions of n into k distinct parts
 * Range:     u8 n <= 9, u16 n <= 20, u32 n <= 40, u64 n <= 90, u128 n <= 223,
 *            big any n
 * Validated: full, pass, 5001 terms through n = 5000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)1;

    size_t N = (size_t)n;
    size_t K = 0;
    while ((K + 1) * (K + 2) / 2 <= N)
        K++;

    size_t W = N + 1;
    seq_t *f = mem_new(seq_t, (K + 1) * W);
    f[0] = 1;
    for (size_t j = 1; j <= K; j++) {
        for (size_t m = j; m <= N; m++) {
            f[j * W + m] = f[j * W + m - j] + f[(j - 1) * W + m - j];
        }
    }

    seq_t total = 0;
    seq_t fact = 1;      /* k! */
    seq_t pprev = 1;     /* A000255(k-2) */
    seq_t pcur = 1;      /* A000255(k-1) at k=1 -> A(0)=1 */
    /* handle k=1 with A(0)=1; then advance */
    for (size_t k = 1; k <= K; k++) {
        fact = fact * (seq_t)k;
        seq_t Ak1;
        if (k == 1) {
            Ak1 = 1;
        } else if (k == 2) {
            Ak1 = 1; /* A(1) */
        } else {
            seq_t nxt = (seq_t)(k - 1) * pcur + (seq_t)(k - 2) * pprev;
            pprev = pcur;
            pcur = nxt;
            Ak1 = pcur;
        }
        total += f[k * W + N] * fact * Ak1;
    }

    mem_free(f);
    return total;
}
