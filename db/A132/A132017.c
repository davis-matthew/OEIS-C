/*
 * A132017  Where record values occur in A132015.
 * https://oeis.org/A132017
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th position m where A132015(m) exceeds all earlier
 *            values (strict records); computed by enumerating admissible
 *            partitions up to a limit that is doubled until n records are
 *            found
 * Range:     u8 n <= 58, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static void A132017_dfs(seq_t *dp, size_t L, size_t sum, size_t last)
{
    size_t q = last * last + 1;
    while (sum + q <= L) {
        dp[sum + q] += (seq_t)1;
        A132017_dfs(dp, L, sum + q, q);
        ++q;
    }
}

static size_t *A132017_recs = NULL;
static size_t A132017_cnt = 0;

seq_t a(idx_t n)
{
    if (n < (idx_t)1)
        return (seq_t)0;
    size_t want = (size_t)n;
    if (A132017_cnt < want) {
        size_t L = want * want / 6 + 100;
        for (;;) {
            seq_t *dp = mem_new(seq_t, L + 1);
            if (!dp)
                return (seq_t)0;
            for (size_t p = 1; p <= L; ++p) {
                dp[p] += (seq_t)1;
                A132017_dfs(dp, L, p, p);
            }
            size_t *r = (size_t *)malloc((L + 1) * sizeof(size_t));
            if (!r) {
                mem_free(dp);
                return (seq_t)0;
            }
            size_t c = 0;
            seq_t best = (seq_t)0;
            for (size_t m = 1; m <= L; ++m) {
                if (dp[m] > best) {
                    best = dp[m];
                    r[c++] = m;
                }
            }
            mem_free(dp);
            if (c >= want) {
                free(A132017_recs);
                A132017_recs = r;
                A132017_cnt = c;
                break;
            }
            free(r);
            L *= 2;
        }
    }
    return (seq_t)A132017_recs[want - 1];
}
