/*
 * A023623  Convolution of Lucas numbers and A023533.
 * https://oeis.org/A023623
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{m>=1, T=m(m+1)(m+2)/6 <= n} LucasL(n-T+1), L(1)=1,
 *            L(2)=3, L(k)=L(k-1)+L(k-2)
 * Range:     u8 n <= 11, u16 n <= 22, u32 n <= 45, u64 n <= 91, u128 n <= 183,
 *            big any n
 * Validated: full, pass, 4700 terms through n = 4700 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    size_t N = (size_t)n;
    seq_t *L = mem_new(seq_t, N + 2);
    L[1] = (seq_t)1;
    if (N >= 2) L[2] = (seq_t)3;
    for (size_t k = 3; k <= N; k++) L[k] = L[k - 1] + L[k - 2];
    seq_t sum = (seq_t)0;
    for (uint64_t m = 1;; m++) {
        uint64_t T = m * (m + 1) * (m + 2) / 6;
        if (T > (uint64_t)n) break;
        sum += L[(size_t)(n - T + 1)];
    }
    mem_free(L);
    return sum;
}
