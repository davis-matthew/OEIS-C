/*
 * A091867  Triangle read by rows: T(n,k) = number of Dyck paths of semilength
 *          n having k peaks at odd height.
 * https://oeis.org/A091867
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = r(n-k) C(n,k), r = Riordan numbers (M(n) = r(n) + r(n+1)); rows n >= 0
 * Range:     u8 n <= 36, u16 n <= 92, u32 n <= 235, u64 n <= 748,
 *            u128 n <= 2570, big any n
 * Validated: full, pass, 20301 terms through n = 20300 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* Pascal's triangle and the Motzkin, Riordan and Catalan numbers from their
   additive recurrences (sums and products only: exact mod 2^w in fixed
   widths, exact in the big build); tables grow by doubling. */
static seq_t *PC = NULL, *MZ = NULL, *RD = NULL, *CT = NULL;
static uint64_t R = 0;

static seq_t C(uint64_t n, uint64_t k) { return k > n ? (seq_t)0 : PC[n * (R + 1) + k]; }

static void need(uint64_t m)
{
    if (m <= R && PC) return;
    uint64_t NR = R ? R : 64;
    while (NR < m) NR *= 2;
    mem_free(PC); mem_free(MZ); mem_free(RD); mem_free(CT);
    PC = mem_new(seq_t, (NR + 1) * (NR + 1));
    MZ = mem_new(seq_t, NR + 2); RD = mem_new(seq_t, NR + 2); CT = mem_new(seq_t, NR + 2);
    for (uint64_t i = 0; i <= NR; i++) {
        PC[i * (NR + 1)] = 1;
        for (uint64_t j = 1; j <= i; j++) PC[i * (NR + 1) + j] = PC[(i - 1) * (NR + 1) + j - 1] + (j < i ? PC[(i - 1) * (NR + 1) + j] : (seq_t)0);
    }
    MZ[0] = 1; MZ[1] = 1;
    for (uint64_t i = 2; i <= NR; i++) { seq_t s = MZ[i - 1]; for (uint64_t k = 0; k + 2 <= i; k++) s += MZ[k] * MZ[i - 2 - k]; MZ[i] = s; }
    RD[0] = 1;                                   /* M(n) = r(n) + r(n+1) */
    for (uint64_t i = 0; i < NR; i++) RD[i + 1] = MZ[i] - RD[i];
    CT[0] = 1;
    for (uint64_t i = 1; i <= NR; i++) { seq_t s = 0; for (uint64_t k = 0; k < i; k++) s += CT[k] * CT[i - 1 - k]; CT[i] = s; }
    R = NR;
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;
    need(n + 2);
    return RD[n - k] * C(n, k);
}
