/*
 * A374441  Triangle read by rows: T(n, k) = binomial(n - floor(k/2),
 *          ceiling(k/2)) - binomial(n - ceiling(k/2), floor(k/2)).
 * https://oeis.org/A374441
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = C(n - floor(k/2), ceil(k/2)) - C(n - ceil(k/2), floor(k/2)) = 0 for even k and
 *            C(n-m-1, m+1) for k = 2m+1 (Pascal's rule); binomials by Pascal additions
 * Range:     u8 n <= 126, u16 n <= 390, u32 n <= 1350, u64 n <= 4899,
 *            u128 n <= 11475, big any n
 * Validated: full, pass, 11476 terms through n = 11475 (2026-11-26)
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

seq_t a(idx_t n)
{
    uint64_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= (uint64_t)n) r++;
    uint64_t k = (uint64_t)n - r * (r + 1) / 2;
    if (k % 2 == 0) return 0;
    uint64_t m = k / 2;
    if (r < m + 1) return 0;
    return C(r - m - 1, m + 1);
}
