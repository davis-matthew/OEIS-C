/*
 * A381073  Numbers k such that k and k+2 are both terms in A380846.
 * https://oeis.org/A381073
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k such that A380845(k) = 2*k and A380845(k+2) =
 *            2*(k+2), where A380845(k) = Sum_{d|k} d*[popcount(d) =
 *            popcount(k)]; computed by a segmented divisor sieve over k
 * Range:     u8 none, u16 n <= 15, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>

#define A381073_B (1u << 18)

static int A381073_pc(uint64_t x)
{
    return __builtin_popcountll(x);
}

seq_t a(idx_t n)
{
    static uint64_t *terms = NULL;
    static size_t cnt = 0, cap = 0;
    static uint64_t L = 1;              /* start of next block */
    static bool prevm2 = false, prevm1 = false; /* flags for L-2, L-1 */
    static uint64_t *sums = NULL;
    static uint8_t *pcs = NULL;
    static bool *flg = NULL;

    if (n < 1) return 0;
    if (!sums) {
        sums = (uint64_t *)malloc(sizeof(uint64_t) * A381073_B);
        pcs = (uint8_t *)malloc(A381073_B);
        flg = (bool *)malloc(sizeof(bool) * A381073_B);
    }
    while (cnt < n) {
        uint64_t H = L + A381073_B;
        size_t i;
        for (i = 0; i < A381073_B; ++i) {
            sums[i] = 0;
            pcs[i] = (uint8_t)A381073_pc(L + i);
        }
        for (uint64_t d = 1; d * d < H; ++d) {
            int pd = A381073_pc(d);
            uint64_t m = ((L + d - 1) / d) * d;
            if (m < d * d) m = d * d;
            uint64_t q = m / d;
            for (; m < H; m += d, ++q) {
                size_t idx = (size_t)(m - L);
                int pc = pcs[idx];
                if (pd == pc) sums[idx] += d;
                if (q != d && A381073_pc(q) == pc) sums[idx] += q;
            }
        }
        for (i = 0; i < A381073_B; ++i)
            flg[i] = (sums[i] == 2 * (L + i));
        for (i = 0; i < A381073_B; ++i) {
            if (!flg[i]) continue;
            bool before;
            if (i >= 2) before = flg[i - 2];
            else if (i == 1) before = prevm1;
            else before = prevm2;
            if (before) {
                if (cnt == cap) {
                    cap = cap ? cap * 2 : 1024;
                    terms = (uint64_t *)realloc(terms, sizeof(uint64_t) * cap);
                }
                terms[cnt++] = L + i - 2;
            }
        }
        prevm2 = flg[A381073_B - 2];
        prevm1 = flg[A381073_B - 1];
        L = H;
    }
    return (seq_t)terms[n - 1];
}
