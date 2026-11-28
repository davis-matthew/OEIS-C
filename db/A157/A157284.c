/*
 * A157284  Triangle T(n, k, m) = (m+1)^n*binomial(n,k)*f(n,m)*f(k,n-m)/n!,
 *          with T(n, 0, m) = 1, where f(n, k) = Product_{j=1..n} ( (1 -
 *          (k+1)^J)/(-k)^j ), f(n, 0) = n!, and m = 0, read by rows.
 * https://oeis.org/A157284
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy, less
 * Formula:   (m = 0) T(0,0) = 1; T(n,k) = C(n,k) Prod_{j=1..k} ((n+1)^j - 1)/n with
 *            ((n+1)^j - 1)/n = Sum_{i<j} (n+1)^i
 * Range:     u8 n <= 12, u16 n <= 18, u32 n <= 26, u64 n <= 34, u128 n <= 63,
 *            big any n
 * Validated: full, pass, 351 terms through n = 350 (2026-11-25)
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
    uint64_t k = N - n * (n + 1) / 2;              /* row n >= 0, k = 0..n */
    if (n == 0) return 1;
    seq_t v = C(n, k);
    for (uint64_t j = 1; j <= k; j++) {
        seq_t s = 0, p = 1;
        for (uint64_t i = 0; i < j; i++) { s += p; p *= (seq_t)(n + 1); }
        v *= s;
    }
    return v;
}
