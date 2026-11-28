/*
 * A163842  Triangle interpolating the swinging factorial (A056040) restricted
 *          to odd indices with its binomial transform. Same as interpolating
 *          the beta numbers 1/beta(n,n) (A002457) with (A163869). Triangle
 *          read by rows, for n >= 0, k >= 0.
 * https://oeis.org/A163842
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{i=k..n} C(n-k, n-i) (2i+1)$, $ = swinging factorial
 * Range:     u8 n <= 9, u16 n <= 27, u32 n <= 90, u64 n <= 377,
 *            u128 n <= 1274, big any n
 * Validated: full, pass, 1275 terms through n = 1274 (2026-11-25)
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

/* swinging factorial m! / floor(m/2)!^2 = Prod_p p^(Sum_i floor(m/p^i) mod 2), skipping p = 2
   when odd != 0 (products only: exact mod 2^w) */
static seq_t swing(uint64_t m, int odd)
{
    seq_t r = 1;
    for (uint64_t p = 2 + (odd ? 1 : 0); p <= m; p++) {
        int pr = 1;
        for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
        if (!pr) continue;
        uint64_t e = 0;
        for (uint64_t pk = p; pk <= m; pk *= p) { e += (m / pk) & 1; if (pk > m / p) break; }
        for (uint64_t i = 0; i < e; i++) r *= (seq_t)p;
    }
    return r;
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;              /* row n >= 0, k = 0..n */
    seq_t s = 0;
    for (uint64_t i = k; i <= n; i++) s += C(n - k, n - i) * swing(2 * i + 1, 0);
    return s;
}
