/*
 * A375555  Triangle read by rows: T(n, k) = abs(A181937(k, n)), where A181937
 *          are the André numbers, for 0 <= k <= n.
 * https://oeis.org/A375555
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A181937(k,n) = number of k-alternating permutations of
 *            length n (T(n,0)=T(n,1)=1), read by rows 0<=k<=n; computed by DP
 *            on rank of last element
 * Range:     u8 n <= 29, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>
#include "../utils/mem.h"

static seq_t T375555_count(idx_t m, idx_t len_total)
{
    if (m <= 1 || len_total <= 1)
        return (seq_t)1;
    int k = (int)len_total;
    seq_t *dp = mem_new(seq_t, k + 2);
    seq_t *ndp = mem_new(seq_t, k + 2);
    seq_t *pref = mem_new(seq_t, k + 2);
    dp[1] = (seq_t)1;
    for (int len = 1; len < k; ++len) {
        int next = len + 1;
        pref[1] = dp[1];
        for (int i = 2; i <= len; ++i)
            pref[i] = pref[i - 1] + dp[i];
        int less = ((idx_t)len % m != 0);
        if (less) {
            ndp[1] = (seq_t)0;
            for (int r = 2; r <= next; ++r)
                ndp[r] = pref[r - 1];
        } else {
            seq_t total = pref[len];
            ndp[1] = total;
            for (int r = 2; r <= len; ++r)
                ndp[r] = total - pref[r - 1];
            ndp[next] = (seq_t)0;
        }
        for (int i = 1; i <= next; ++i)
            dp[i] = ndp[i];
    }
    seq_t total = (seq_t)0;
    for (int i = 1; i <= k; ++i)
        total += dp[i];
    mem_free(dp);
    mem_free(ndp);
    mem_free(pref);
    return total;
}

seq_t a(idx_t n)
{
    idx_t r = (idx_t)((sqrt(8.0 * (double)n + 1.0) - 1.0) / 2.0);
    while (r * (r + 1) / 2 > n) --r;
    while ((r + 1) * (r + 2) / 2 <= n) ++r;
    idx_t k = n - r * (r + 1) / 2;
    return T375555_count(k, r);
}
