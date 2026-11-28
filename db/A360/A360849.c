/*
 * A360849  Array read by antidiagonals: T(m,n) is the number of (undirected)
 *          cycles in the complete bipartite graph K_{m,n}.
 * https://oeis.org/A360849
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(m,n) = Sum_{j=2..min(m,n)} C(m,j) C(n,j) (j!/2) (j-1)! (products and sums only)
 * Range:     u8 n <= 31, u16 n <= 60, u32 n <= 143, u64 n <= 337,
 *            u128 n <= 881, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* Pascal's triangle by additions (exact mod 2^w in fixed widths) */
static seq_t *PC = NULL;
static uint64_t R = 0;

static seq_t C(int64_t ni, int64_t ki)
{
    if (ni < 0 || ki < 0 || ki > ni) return 0;
    uint64_t n = (uint64_t)ni, k = (uint64_t)ki;
    if (n > R || !PC) {
        uint64_t NR = R ? R : 64;
        while (NR < n) NR *= 2;
        mem_free(PC);
        PC = mem_new(seq_t, (NR + 1) * (NR + 1));
        for (uint64_t i = 0; i <= NR; i++) {
            PC[i * (NR + 1)] = 1;
            for (uint64_t j = 1; j <= i; j++) PC[i * (NR + 1) + j] = PC[(i - 1) * (NR + 1) + j - 1] + (j < i ? PC[(i - 1) * (NR + 1) + j] : (seq_t)0);
        }
        R = NR;
    }
    return PC[n * (R + 1) + k];
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, d = 1;
    while (d * (d + 1) / 2 < N) d++;
    uint64_t m = N - d * (d - 1) / 2, n = d + 1 - m;    /* T is symmetric, m, n >= 1 */
    seq_t s = 0;
    for (uint64_t j = 2; j <= (m < n ? m : n); j++) {
        seq_t f = 1;
        for (uint64_t i = 3; i <= j; i++) f *= (seq_t)i;              /* j!/2 */
        for (uint64_t i = 2; i < j; i++) f *= (seq_t)i;               /* (j-1)! */
        s += C((int64_t)m, (int64_t)j) * C((int64_t)n, (int64_t)j) * f;
    }
    return s;
}
