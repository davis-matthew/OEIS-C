/*
 * A132042  Number of times record values occur in A132015.
 * https://oeis.org/A132042
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of times the n-th record value of A132015 occurs
 *            in A132015; computed by enumerating admissible partitions (DFS)
 *            to a doubling bound N and counting
 * Range:     u8 n <= 98, u16 n <= 98, u32 n <= 98, u64 n <= 98, u128 n <= 98,
 *            big any n
 * Validated: partial, pass, 98 terms through n = 98 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static void A132042_dfs(unsigned int *dp, size_t max_n, size_t sum, size_t last)
{
    size_t next_min = last * last + 1;
    size_t remaining = max_n - sum;
    if (next_min > remaining)
        return;
    for (size_t q = next_min; q <= remaining; ++q) {
        size_t ns = sum + q;
        dp[ns] += 1u;
        A132042_dfs(dp, max_n, ns, q);
    }
}

#define A132042_CACHE 4096
static unsigned long long A132042_res[A132042_CACHE];

seq_t a(idx_t n)
{
    if (n < (idx_t)1)
        return (seq_t)0;
    if (n < (idx_t)A132042_CACHE && A132042_res[(size_t)n] != 0ULL)
        return (seq_t)A132042_res[(size_t)n];

    size_t want = (size_t)n;
    size_t N = 256;
    unsigned long long result = 0;
    for (;;) {
        unsigned int *dp = (unsigned int *)calloc(N + 1, sizeof(unsigned int));
        if (!dp)
            return (seq_t)0;
        for (size_t p = 1; p <= N; ++p) {
            dp[p] += 1u;
            A132042_dfs(dp, N, p, p);
        }
        unsigned int best = 0;
        size_t k = 0;
        unsigned long long cnt = 0;
        size_t last = 0;
        unsigned int val = 0;
        int found = 0;
        for (size_t m = 1; m <= N; ++m) {
            if (dp[m] > best) {
                if (found)
                    break;          /* next record reached; target is complete */
                best = dp[m];
                ++k;
                if (k == want) {
                    found = 1;
                    val = best;
                    cnt = 1;
                    last = m;
                }
            } else if (found && dp[m] == val) {
                ++cnt;
                last = m;
            }
        }
        /* continue scanning after the next record for further equal values */
        int ok = 0;
        if (found) {
            unsigned long long c2 = 0;
            size_t l2 = 0;
            size_t m;
            for (m = 1; m <= N; ++m) {
                if (dp[m] == val) {
                    ++c2;
                    l2 = m;
                }
            }
            cnt = c2;
            last = l2;
            ok = (4 * last <= N);
            if (ok) {
                for (m = last + 1; m <= N; ++m) {
                    if (dp[m] <= val) {
                        ok = 0;
                        break;
                    }
                }
            }
        }
        free(dp);
        if (found && (ok || N >= ((size_t)1 << 21))) {
            result = cnt;
            break;
        }
        if (N >= ((size_t)1 << 21)) {
            result = 0;
            break;
        }
        N *= 2;
    }
    if (n < (idx_t)A132042_CACHE)
        A132042_res[(size_t)n] = result;
    return (seq_t)result;
}
