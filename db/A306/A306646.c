/*
 * A306646  Square array A(n,k), n >= 0, k >= 1, read by antidiagonals, where
 *          column k is the expansion of g.f. (k+1-x^k)/(1-x^k-x^(k+1)).
 * https://oeis.org/A306646
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(0,k) = k+1; A(n,k) = (k+1) B(n,k) - B(n-k,k) with B = A306713 (0 for 0 < n < k);
 *            antidiagonal t lists A(j, t-j+1), j = 0..t
 * Range:     u8 n <= 89, u16 n <= 323, u32 n <= 1174, u64 n <= 4463,
 *            u128 n <= 9869, big any n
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

static seq_t C(int64_t ni, int64_t ki)
{
    if (ni < 0 || ki < 0 || ki > ni) return 0;
    uint64_t n = (uint64_t)ni, k = (uint64_t)ki;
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

static seq_t T713(int64_t n, int64_t k)          /* Sum_{j} C(j, n - k j) */
{
    seq_t s = 0;
    for (int64_t j = 0; k * j <= n; j++) s += C(j, n - k * j);
    return s;
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, t = 0;
    while ((t + 1) * (t + 2) / 2 <= N) t++;
    uint64_t j = N - t * (t + 1) / 2;              /* antidiagonal t, position j = 0..t */
    int64_t n = (int64_t)j, k = (int64_t)(t - j + 1);
    if (n == 0) return (seq_t)(k + 1);
    if (n < k) return 0;
    return (seq_t)(k + 1) * T713(n, k) - T713(n - k, k);
}
