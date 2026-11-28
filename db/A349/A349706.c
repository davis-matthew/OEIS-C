/*
 * A349706  Square array T(n,k) = Sum_{j=0..k} binomial(k,j) * j^n for n and k
 *          >= 0, read by ascending antidiagonals.
 * https://oeis.org/A349706
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=0..k} C(k,j) j^n (0^0 = 1); antidiagonal s lists T(s-k, k), k = 0..s
 * Range:     u8 n <= 38, u16 n <= 81, u32 n <= 177, u64 n <= 443,
 *            u128 n <= 1186, big any n
 * Validated: full, pass, 9870 terms through n = 9869 (2026-11-26)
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

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, s = 0;
    while ((s + 1) * (s + 2) / 2 <= N) s++;
    int64_t k = (int64_t)(N - s * (s + 1) / 2), n = (int64_t)s - k;
    seq_t r = 0;
    for (int64_t j = 0; j <= k; j++) {
        seq_t p = 1;
        for (int64_t e = 0; e < n; e++) p *= (seq_t)j;
        r += C(k, j) * p;
    }
    return r;
}
