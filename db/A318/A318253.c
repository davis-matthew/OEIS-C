/*
 * A318253  Coefficient of x of the OmegaPolynomials (A318146), T(n, k) = [x]
 *          P(n, k) with n>=1 and k>=0, square array read by ascending
 *          antidiagonals.
 * https://oeis.org/A318253
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = 1 if k=1; 0 if k=0 or n=1; else (-1)^(k+1)*A181937(n,
 *            n*k-1) (n-alternating permutations of length n*k-1); a(m) read
 *            by antidiagonals, n descending from d to 1, k=d-n
 * Range:     i8 n <= 18, i16 n <= 25, i32 n <= 40, i64 n <= 55, i128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A318253_andre(long long n, long long k)
{
    if (k == 0) return (seq_t)1;
    seq_t *dp = mem_new(seq_t, k + 2);
    seq_t *ndp = mem_new(seq_t, k + 2);
    seq_t *pref = mem_new(seq_t, k + 2);
    dp[1] = (seq_t)1;
    for (long long len = 1; len < k; ++len) {
        long long next = len + 1;
        pref[0] = (seq_t)0;
        for (long long i = 1; i <= len; ++i)
            pref[i] = pref[i - 1] + dp[i];
        if (len % n != 0) {
            ndp[1] = (seq_t)0;
            for (long long r = 2; r <= next; ++r)
                ndp[r] = pref[r - 1];
        } else {
            seq_t total = pref[len];
            ndp[1] = total;
            for (long long r = 2; r <= len; ++r)
                ndp[r] = total - pref[r - 1];
            ndp[next] = (seq_t)0;
        }
        for (long long i = 1; i <= next; ++i)
            dp[i] = ndp[i];
    }
    seq_t total = (seq_t)0;
    for (long long i = 1; i <= k; ++i)
        total += dp[i];
    mem_free(dp);
    mem_free(ndp);
    mem_free(pref);
    return total;
}

seq_t a(idx_t idx)
{
    idx_t d = 1;
    while (d * (d + 1) / 2 < idx) d++;
    idx_t p = idx - 1 - d * (d - 1) / 2;
    idx_t n = d - p;
    idx_t k = p;
    if (k == 1) return (seq_t)1;
    if (k == 0 || n == 1) return (seq_t)0;
    seq_t v = A318253_andre((long long)n, (long long)(n * k - 1));
    if ((k & 1) == 0) v = -v;
    return v;
}
