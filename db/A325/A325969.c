/*
 * A325969  a(n) = A325968(n) - n.
 * https://oeis.org/A325969
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A325968(n) - n, where A325968(n) is the largest subset
 *            sum k of the divisors of n with gcd(n-k, 2n-sigma(n)-(n-k)) = 1
 *            (subset-sum DP, scanning sums downward)
 * Range:     u8 n <= 119, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#include "../utils/gcd.h"

static seq_t A325968_a(idx_t n)
{
    seq_t sigma = 0;
    size_t cap = 4096;
    uint64_t *divisors = (uint64_t *)malloc(cap * sizeof(uint64_t));
    size_t dcnt = 0;

    for (idx_t i = 1; i * i <= n; ++i) {
        if (n % i == 0) {
            if (dcnt + 2 > cap) {
                cap *= 2;
                divisors = (uint64_t *)realloc(divisors, cap * sizeof(uint64_t));
            }
            divisors[dcnt++] = (uint64_t)i;
            sigma += (seq_t)i;
            idx_t j = n / i;
            if (j != i) {
                divisors[dcnt++] = (uint64_t)j;
                sigma += (seq_t)j;
            }
        }
    }

    size_t dp_size = (size_t)sigma + 1;
    unsigned char *dp = (unsigned char *)calloc(dp_size, 1);
    if (!dp) { free(divisors); return 0; }
    dp[0] = 1;

    for (size_t i = 0; i < dcnt; ++i) {
        uint64_t v = divisors[i];
        for (long long s = (long long)(dp_size - 1); s >= (long long)v; --s) {
            if (dp[s - v]) dp[s] = 1;
        }
    }

    int64_t two_n_minus_sigma = 2 * (int64_t)n - (int64_t)sigma;

    seq_t answer = 0;
    for (long long k_ll = (long long)sigma; k_ll >= 0; --k_ll) {
        if (!dp[(size_t)k_ll]) continue;

        seq_t k = (seq_t)k_ll;
        int64_t A = (int64_t)n - k_ll;
        int64_t B = two_n_minus_sigma - A;

        seq_t absA = (A < 0) ? (seq_t)(-A) : (seq_t)A;
        seq_t absB = (B < 0) ? (seq_t)(-B) : (seq_t)B;

        if (gcd(absA, absB) == 1) {
            answer = k;
            break;
        }
    }

    free(dp);
    free(divisors);
    return answer;
}

seq_t a(idx_t n)
{
    return A325968_a(n) - (seq_t)n;
}
