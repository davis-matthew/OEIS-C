/*
 * A061796  Number of distinct sums sigma(i) + sigma(j) for 1<=i<=j<=n, where
 *          sigma(k) = A000203(k).
 * https://oeis.org/A061796
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   not stated
 * Range:     u8 n <= 59, u16 n <= 2500, u32 n <= 2500, u64 n <= 2500,
 *            u128 n <= 2500, big n <= 2278
 * Validated: full, timeout, 2278 terms through n = 2278 (2026-11-20)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* Computation: a(n) = number of distinct sums sigma(i)+sigma(j)
   for 1 ≤ i ≤ j ≤ n, where sigma(k) is the sum of divisors of k. */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mem.h"

/* Compute σ(i) by trial division up to √i. */
static seq_t sigma_of(idx_t n)
{
    seq_t sum = (seq_t)0;
    for (idx_t d = 1; d * d <= n; ++d) {
        if (n % d == 0) {
            sum += (seq_t)d;
            idx_t d2 = n / d;
            if (d2 != d)
                sum += (seq_t)d2;
        }
    }
    return sum;
}

seq_t a(idx_t n)
{
    if (n < 1)
        return 0;

    /* 1. Compute sigma(1)..sigma(n) and find maximum */
    seq_t *sigma = mem_new(seq_t, (size_t)n);
    if (!sigma)
        return 0;

    seq_t max_sigma = 0;
    for (idx_t i = 1; i <= n; ++i) {
        seq_t s = sigma_of(i);
        sigma[i - 1] = s;
        if (s > max_sigma)
            max_sigma = s;
    }

    /* 2. Array to record which sums have appeared.
       Maximum possible sum is 2*max_sigma. */
    size_t sum_limit = (size_t)max_sigma * 2 + 1;
    unsigned char *present = (unsigned char *)calloc(sum_limit, 1);
    if (!present) {
        mem_free(sigma);
        return 0;
    }

    /* 3. Enumerate all i ≤ j and count distinct sums */
    seq_t distinct = 0;
    for (idx_t i = 0; i < n; ++i) {
        seq_t si = sigma[i];
        for (idx_t j = i; j < n; ++j) {
            seq_t sum = si + sigma[j];
            size_t idx = (size_t)sum;
            if (!present[idx]) {
                present[idx] = 1;
                ++distinct;
            }
        }
    }

    free(present);
    mem_free(sigma);
    return distinct;
}
