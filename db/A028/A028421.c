/*
 * A028421  Triangle read by rows: T(n, k) = (k+1)*A132393(n+1, k+1), for 0 <=
 *          k <= n.
 * https://oeis.org/A028421
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  tabl, nonn
 * Formula:   T(n,k) = (k+1) c(n+1,k+1), c the unsigned Stirling numbers of the first
 *            kind: c(m+1,j) = m c(m,j) + c(m,j-1)
 * Range:     u8 n <= 15, u16 n <= 36, u32 n <= 79, u64 n <= 211,
 *            u128 n <= 595, big any n
 * Validated: full, pass, 1275 terms through n = 1274 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* additions and multiplications only (exact mod 2^w in fixed widths) */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, r = 0;
    while ((r + 1) * (r + 2) / 2 <= N) r++;
    uint64_t k = N - r * (r + 1) / 2, M = r + 1;   /* need c(M, k+1) */
    seq_t *c = mem_new(seq_t, M + 2);
    c[0] = 1;                                      /* c(0,0) */
    for (uint64_t m = 0; m < M; m++) {             /* row m -> m+1 */
        for (uint64_t j = m + 1; j >= 1; j--) c[j] = (seq_t)m * c[j] + c[j - 1];
        c[0] = (seq_t)m * c[0];
    }
    seq_t v = (seq_t)(k + 1) * c[k + 1];
    mem_free(c);
    return v;
}
