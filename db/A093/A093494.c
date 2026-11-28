/*
 * A093494  Index of the first occurrence of n in A093493.
 * https://oeis.org/A093494
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least m >= 1 with A093493(m) = n, where A093493(m) = |{ r
 *            : 1 <= r <= m-1, tau(m-r) = tau(m+r) }|; found by a doubling
 *            search over m with a divisor-count sieve
 * Range:     u8 n <= 59, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    unsigned long long target = (unsigned long long)n;
    unsigned long long L = 64;
    while (L <= (1ULL << 24)) {
        unsigned long long lim = 2 * L;
        uint32_t *tau = (uint32_t *)calloc((size_t)(lim + 1), sizeof(uint32_t));
        if (!tau) return 0;
        for (unsigned long long i = 1; i <= lim; ++i)
            for (unsigned long long j = i; j <= lim; j += i)
                tau[j]++;
        for (unsigned long long m = 1; m <= L; ++m) {
            unsigned long long c = 0;
            for (unsigned long long r = 1; r < m; ++r)
                if (tau[m - r] == tau[m + r]) ++c;
            if (c == target) {
                free(tau);
                return (seq_t)m;
            }
        }
        free(tau);
        L *= 2;
    }
    return 0;
}
