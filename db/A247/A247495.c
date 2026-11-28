/*
 * A247495  Generalized Motzkin numbers: Square array read by descending
 *          antidiagonals, T(n, k) = k!*[x^k](exp(n*x)* BesselI_{1}(2*x)/x),
 *          n>=0, k>=0.
 * https://oeis.org/A247495
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_m C(k,2m) n^(k-2m) Catalan(m); antidiagonal d lists n = 0..d, k = d-n
 * Range:     u8 n <= 37, u16 n <= 80, u32 n <= 174, u64 n <= 440,
 *            u128 n <= 1137, big any n
 * Validated: full, pass, 9870 terms through n = 9869 (2026-11-25)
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

static seq_t cat(uint64_t m) { return C(2 * m, m) - C(2 * m, m + 1); }   /* Catalan by Pascal */

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;              /* row n >= 0, k = 0..n */
    uint64_t nn = k, kk = n - k;
    seq_t s = 0;
    for (uint64_t m = 0; 2 * m <= kk; m++) {
        seq_t p = 1;
        for (uint64_t e = 0; e < kk - 2 * m; e++) p *= (seq_t)nn;
        s += C(kk, 2 * m) * p * cat(m);
    }
    return s;
}
