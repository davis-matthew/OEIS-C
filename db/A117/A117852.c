/*
 * A117852  Mirror image of A098473 formatted as a triangular array.
 * https://oeis.org/A117852
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = C(n,k) C(2n-2k,n-k) (Pascal's triangle by additions)
 * Range:     u8 n <= 15, u16 n <= 45, u32 n <= 137, u64 n <= 470,
 *            u128 n <= 1721, big any n
 * Validated: full, pass, 5050 terms through n = 5049 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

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
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;
    seq_t x = C(2 * n - 2 * k, n - k);
    return C(n, k) * x;
}
