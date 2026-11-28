/*
 * A064688  a(n) = number of partitions of primes into distinct (also odd)
 *          parts.
 * https://oeis.org/A064688
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000009(prime(n)), the number of partitions of prime(n)
 *            into distinct parts (coefficient of x^p in
 *            Product_{m>=1}(1+x^m)), computed by a sieve for prime(n) and a
 *            knapsack DP
 * Range:     u8 n <= 9, u16 n <= 21, u32 n <= 51, u64 n <= 138, u128 n <= 400,
 *            big any n
 * Validated: full, pass, 400 terms through n = 400 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static uint64_t A064688_nth_prime(idx_t n)
{
    uint64_t lim = 64;
    for (;;) {
        unsigned char *comp = (unsigned char *)calloc((size_t)lim + 1, 1);
        uint64_t i, j;
        idx_t cnt = 0;
        if (!comp) return 2;
        for (i = 2; i * i <= lim; i++)
            if (!comp[i])
                for (j = i * i; j <= lim; j += i)
                    comp[j] = 1;
        for (i = 2; i <= lim; i++) {
            if (!comp[i]) {
                cnt++;
                if (cnt == n) {
                    free(comp);
                    return i;
                }
            }
        }
        free(comp);
        lim *= 2;
    }
}

seq_t a(idx_t n)
{
    uint64_t p = A064688_nth_prime(n);
    seq_t *dp = mem_new(seq_t, (size_t)p + 1);
    seq_t result;
    uint64_t part, s;
    if (!dp) return 0;
    dp[0] = 1;
    for (part = 1; part <= p; part++)
        for (s = p; s >= part; s--)
            dp[s] += dp[s - part];
    result = dp[p];
    mem_free(dp);
    return result;
}
