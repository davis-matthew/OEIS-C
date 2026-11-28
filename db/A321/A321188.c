/*
 * A321188  Number of set systems with no singletons whose multiset union is
 *          row n of A305936 (a multiset whose multiplicities are the prime
 *          indices of n).
 * https://oeis.org/A321188
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = coefficient of x^d in Product_{S subset of {1..k},
 *            |S|>=2} (1 + x^S), where d = prime indices of n in weakly
 *            decreasing order (k = bigomega(n)); computed by a 0/1 knapsack
 *            DP over degree vectors
 * Range:     u8 n <= 40, u16 n <= 40, u32 n <= 40, u64 n <= 40, u128 n <= 40,
 *            big any n
 * Validated: partial, pass, 40 terms through n = 40 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;

    /* prime indices of n */
    unsigned long long tmp = (unsigned long long)n;
    unsigned long long *d = (unsigned long long *)malloc(80 * sizeof(unsigned long long));
    int k = 0;
    for (unsigned long long p = 2; p <= tmp; ++p) {
        if (tmp % p != 0) continue;
        /* prime index of p: count primes <= p */
        unsigned long long idx = 0;
        for (unsigned long long q = 2; q <= p; ++q) {
            bool pr = true;
            for (unsigned long long r = 2; r * r <= q; ++r)
                if (q % r == 0) { pr = false; break; }
            if (pr) ++idx;
        }
        while (tmp % p == 0) {
            tmp /= p;
            d[k++] = idx;
        }
    }
    /* sort descending (insertion sort) */
    for (int i = 1; i < k; ++i) {
        unsigned long long v = d[i];
        int j = i - 1;
        while (j >= 0 && d[j] < v) { d[j + 1] = d[j]; --j; }
        d[j + 1] = v;
    }
    if (k > 30) { free(d); return (seq_t)0; }

    unsigned long long *stride = (unsigned long long *)malloc((k + 1) * sizeof(unsigned long long));
    unsigned long long T = 1;
    for (int j = 0; j < k; ++j) {
        stride[j] = T;
        T *= (d[j] + 1);
    }

    seq_t *dp = mem_new(seq_t, (size_t)T);
    dp[0] = (seq_t)1;

    for (unsigned long long mask = 3; mask < (1ULL << k); ++mask) {
        if ((mask & (mask - 1)) == 0) continue; /* singleton */
        unsigned long long w = 0;
        for (int j = 0; j < k; ++j)
            if (mask >> j & 1) w += stride[j];
        for (unsigned long long t = T; t-- > w; ) {
            bool ok = true;
            for (int j = 0; j < k; ++j) {
                if (!(mask >> j & 1)) continue;
                if ((t / stride[j]) % (d[j] + 1) == 0) { ok = false; break; }
            }
            if (ok) dp[t] += dp[t - w];
        }
    }

    seq_t res = dp[T - 1];
    mem_free(dp);
    free(stride);
    free(d);
    return res;
}
