/*
 * A378439  Möbius transform of A033630, where A033630 is the number of
 *          partitions of n into distinct divisors of n.
 * https://oeis.org/A378439
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} mu(n/d)*A033630(d), where A033630(d) counts
 *            partitions of d into distinct divisors of d (subset-sum DP)
 * Range:     u8 n <= 179, u16 n <= 719, u32 n <= 2519, u64 n <= 15119,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static int mu_local(idx_t n)
{
    if (n == 1) return 1;
    idx_t t = n;
    int k = 0;
    for (idx_t p = 2; p <= t / p; ++p) {
        if (t % p == 0) {
            ++k;
            t /= p;
            if (t % p == 0) return 0;
        }
    }
    if (t > 1) ++k;
    return (k & 1) ? -1 : 1;
}

static seq_t A033630_a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    idx_t *divs = (idx_t *)malloc(sizeof(idx_t) * 2048);
    if (!divs) return (seq_t)0;
    size_t cnt = 0;
    for (idx_t i = 1; i <= n / i; ++i) {
        if (n % i == 0) {
            divs[cnt++] = i;
            if (i != n / i) divs[cnt++] = n / i;
        }
    }
    seq_t *dp = mem_new(seq_t, (size_t)n + 1);
    if (!dp) { free(divs); return (seq_t)0; }
    dp[0] = 1;
    for (size_t k = 0; k < cnt; ++k) {
        idx_t dv = divs[k];
        for (idx_t s = n; s >= dv; --s)
            dp[s] += dp[s - dv];
    }
    seq_t r = dp[n];
    mem_free(dp);
    free(divs);
    return r;
}

seq_t a(idx_t n)
{
    seq_t pos = 0, neg = 0;
    for (idx_t i = 1; i <= n / i; ++i) {
        if (n % i != 0) continue;
        idx_t d1 = i, d2 = n / i;   /* d = d1 with m = d2; d = d2 with m = d1 */
        int m1 = mu_local(d2);
        if (m1 != 0) {
            seq_t v = A033630_a(d1);
            if (m1 > 0) pos += v; else neg += v;
        }
        if (d1 != d2) {
            int m2 = mu_local(d1);
            if (m2 != 0) {
                seq_t v = A033630_a(d2);
                if (m2 > 0) pos += v; else neg += v;
            }
        }
    }
    return pos - neg;
}
