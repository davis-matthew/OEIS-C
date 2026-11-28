/*
 * A360282  Triangle read by rows. T(n, k) = (1/2) * binomial(2*(n - k + 1), n
 *          - k + 1) * binomial(2*n - k, k - 1) for n > 0, T(0, 0) = 1.
 * https://oeis.org/A360282
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(0,0) = 1; T(n,k) = (1/2) C(2u,u) C(2n-k,k-1) = C(2u-1,u-1) C(2n-k,k-1), u = n-k+1
 * Range:     u8 n <= 16, u16 n <= 46, u32 n <= 124, u64 n <= 413,
 *            u128 n <= 1325, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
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
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    int64_t k = (int64_t)(N - n * (n + 1) / 2), u = (int64_t)n - k + 1;
    if (n == 0) return 1;
    return C(2 * u - 1, u - 1) * C(2 * (int64_t)n - k, k - 1);
}
