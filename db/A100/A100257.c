/*
 * A100257  Triangle of expansions of 2^(k-1)*x^k in terms of T(n,x), in
 *          descending degrees n of T, with T the Chebyshev polynomials.
 * https://oeis.org/A100257
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   row k, entry for T_m (m = k, k-1, ..., 0): 0 if k - m odd; C(k, (k-m)/2) for
 *            m > 0; for m = 0, C(k, k/2)/2 = C(k-1, k/2-1) (k > 0); a(0) = 1
 * Range:     u8 n <= 73, u16 n <= 205, u32 n <= 663, u64 n <= 2407,
 *            u128 n <= 6104, big any n
 * Validated: full, pass, 6105 terms through n = 6104 (2026-11-25)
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
    return k > n ? (seq_t)0 : PC[n * (R + 1) + k];
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, k = 0;
    while ((k + 1) * (k + 2) / 2 <= N) k++;
    uint64_t m = k - (N - k * (k + 1) / 2);
    if (k == 0) return 1;
    if ((k - m) & 1) return 0;
    if (m == 0) return C(k - 1, k / 2 - 1);
    return C(k, (k - m) / 2);
}
