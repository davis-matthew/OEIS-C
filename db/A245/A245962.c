/*
 * A245962  Triangle read by rows: T(n,k) is the number of induced subgraphs
 *          of the Lucas cube Lambda(n) that are isomorphic to the hypercube
 *          Q(k).
 * https://oeis.org/A245962
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(n,k) = Sum_{i=k..floor(n/2)} (2 C(n-i,i) - C(n-i-1,i)) C(i,k); row n has k = 0..floor(n/2)
 * Range:     u8 n <= 30, u16 n <= 92, u32 n <= 327, u64 n <= 1165,
 *            u128 n <= 4440, big any n
 * Validated: full, pass, 10201 terms through n = 10200 (2026-11-25)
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
    uint64_t N = (uint64_t)idx, n = 0, cum = 0;
    while (cum + n / 2 + 1 <= N) { cum += n / 2 + 1; n++; }
    int64_t k = (int64_t)(N - cum), nn = (int64_t)n;
    if (nn == 0) return 1;                         /* 2 C(0,0) - C(-1,0) with C(-1,0) = 1 */
    seq_t s = 0;
    for (int64_t i = k; 2 * i <= nn; i++)
        s += ((seq_t)2 * C(nn - i, i) - C(nn - i - 1, i)) * C(i, k);
    return s;
}
