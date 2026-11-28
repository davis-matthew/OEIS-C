/*
 * A393756  E.g.f.: exp( x * Sum_{n>=0} n! * 6^n * x^n ).
 * https://oeis.org/A393756
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1, a(n) = sum_{k=1..n} (n-1)!/(n-k)! k! 6^(k-1) a(n-k), all
 *            integers, in seq_t
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 6, u64 n <= 10, u128 n <= 16,
 *            big any n
 * Validated: full, pass, 301 terms through n = 300 (2026-11-22)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* (The old code was wrong from a(35) on.) */
seq_t a(idx_t n)
{
    static seq_t *A = NULL;
    static uint64_t have = 0;
    uint64_t N = (uint64_t)n, m, k;
    if (!A || N >= have) {
        uint64_t cap = N + 1 > 64 ? N + 1 : 64;
        seq_t *B = mem_new(seq_t, cap);
        for (m = 0; m < have; m++) B[m] = A[m];
        if (A) mem_free(A);
        A = B;
        if (have == 0) { A[0] = 1; have = 1; }
        for (m = have; m <= N; m++) {
            seq_t s = 0, ff = 1, kf = 1, p6 = 1;        /* (m-1)!/(m-k)!, k!, 6^(k-1) */
            for (k = 1; k <= m; k++) {
                if (k > 1) { ff *= (seq_t)(m - k + 1); p6 *= 6; }
                kf *= (seq_t)k;
                s += ff * kf * p6 * A[m - k];
            }
            A[m] = s;
        }
        have = N + 1;
    }
    return A[N];
}
