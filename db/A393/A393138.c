/*
 * A393138  Triangle read by rows. T(n, k) = Sum_{i=0..k} C(k, i) * C(n - i,
 *          floor((n - i) / 2)).
 * https://oeis.org/A393138
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{i=0..k} C(k,i) * C(n-i, floor((n-i)/2)); binomials by Pascal additions
 *            (exact mod 2^w)
 * Range:     u8 n <= 26, u16 n <= 88, u32 n <= 274, u64 n <= 986,
 *            u128 n <= 3568, big any n
 * Validated: full, pass, 11476 terms through n = 11475 (2026-11-26)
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

seq_t a(idx_t n)
{
    uint64_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= (uint64_t)n) r++;
    uint64_t k = (uint64_t)n - r * (r + 1) / 2;
    seq_t s = 0;
    for (uint64_t i = 0; i <= k; i++) s += C(k, i) * C(r - i, (r - i) / 2);
    return s;
}
