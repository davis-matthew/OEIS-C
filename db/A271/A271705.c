/*
 * A271705  Triangle read by rows, T(n,k) = Sum_{j=0..n}
 *          (-1)^(n-j)*C(-j-1,-n-1)*L(j,k), L the unsigned Lah numbers
 *          A271703, for n>=0 and 0<=k<=n.
 * https://oeis.org/A271705
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, tabl
 * Formula:   T(n,0) = 1; T(n,k) = Sum_{j=0..n-k} j! C(n,j+k) C(j+k,k) C(j+k-1,k-1) (k >= 1)
 * Range:     u8 n <= 15, u16 n <= 36, u32 n <= 79, u64 n <= 211,
 *            u128 n <= 562, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* Pascal's triangle by additions (exact mod 2^w in fixed widths) */
static seq_t *PC = NULL;
static uint64_t R = 0;

static seq_t C(uint64_t n, uint64_t k)
{
    if (k > n) return 0;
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
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;              /* row n >= 0, k = 0..n */
    if (k == 0) return 1;
    seq_t s = 0, f = 1;
    for (uint64_t j = 0; j + k <= n; j++) {
        if (j) f *= (seq_t)j;
        s += f * C(n, j + k) * C(j + k, k) * C(j + k - 1, k - 1);
    }
    return s;
}
