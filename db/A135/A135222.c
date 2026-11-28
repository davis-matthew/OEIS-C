/*
 * A135222  Triangle A049310 + A000012 - I, read by rows.
 * https://oeis.org/A135222
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,n) = 1; T(n,k) = 1 + C((n+k)/2, (n-k)/2) for n-k even, 1 for n-k odd
 * Range:     u8 n <= 126, u16 n <= 388, u32 n <= 1346, u64 n <= 4890,
 *            u128 n <= 5150, big any n
 * Validated: full, pass, 5151 terms through n = 5150 (2026-11-25)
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
    uint64_t k = N - n * (n + 1) / 2;
    if (k == n || ((n - k) & 1)) return 1;
    return (seq_t)1 + C((n + k) / 2, (n - k) / 2);
}
