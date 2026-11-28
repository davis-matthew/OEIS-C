/*
 * A309010  Square array A(n, k) = Sum_{j=0..n} binomial(n,j)^k, n >= 0, k >=
 *          0, read by antidiagonals.
 * https://oeis.org/A309010
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(n,k) = Sum_{j=0..n} C(n,j)^k; antidiagonal s lists A(i, s-i), i = 0..s
 * Range:     u8 n <= 31, u16 n <= 59, u32 n <= 110, u64 n <= 180,
 *            u128 n <= 336, big any n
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
    uint64_t N = (uint64_t)idx, s = 0;
    while ((s + 1) * (s + 2) / 2 <= N) s++;
    uint64_t i = N - s * (s + 1) / 2, k = s - i;
    seq_t sum = 0;
    for (uint64_t t = 0; t <= i; t++) {
        seq_t c = C(i, t), p = 1;
        for (uint64_t e = 0; e < k; e++) p *= c;
        sum += p;
    }
    return sum;
}
