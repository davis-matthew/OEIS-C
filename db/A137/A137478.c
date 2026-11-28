/*
 * A137478  A triangle of recursive Fibonacci Lah numbers: f(n) =
 *          Fibonacci(n)*f(n - 1), L(n, k) = binomial(n-1, k-1)*(f(n)/f(k)).
 * https://oeis.org/A137478
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = C(n-1,k-1) F(k+1) F(k+2) ... F(n), rows n >= 1, k = 1..n
 * Range:     u8 n <= 16, u16 n <= 29, u32 n <= 55, u64 n <= 105,
 *            u128 n <= 192, big any n
 * Validated: full, pass, 5050 terms through n = 5050 (2026-11-25)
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
    uint64_t N = (uint64_t)idx, n = 1;
    while (n * (n + 1) / 2 < N) n++;
    uint64_t k = N - n * (n - 1) / 2;              /* row n >= 1, k = 1..n */
    seq_t v = C(n - 1, k - 1), f0 = 0, f1 = 1;
    for (uint64_t j = 1; j <= n; j++) { seq_t t = f0 + f1; f0 = f1; f1 = t; if (j > k) v *= f0; }   /* f0 = F(j) */
    return v;
}
