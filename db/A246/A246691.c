/*
 * A246691  Number of compositions of n into parts of the n-th list of
 *          distinct parts in the order given by A246688.
 * https://oeis.org/A246691
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = A246690(n,n): number of compositions of n into parts from
 *            the n-th list of distinct parts (lists ordered by sum, then
 *            lexicographically, as in A246688); computed by enumerating
 *            lists, then DP c(k)=sum_{p in list, p<=k} c(k-p), c(0)=1
 * Range:     u8 n <= 9, u16 n <= 24, u32 n <= 42, u64 n <= 87, u128 n <= 136,
 *            big any n
 * Validated: full, pass, 1261 terms through n = 1260 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

static unsigned long long A246691_target;
static int A246691_found;
static int A246691_cur[4096];
static int A246691_parts[4096];
static int A246691_len;

static void A246691_gen(int rem, int minp, int depth)
{
    if (rem == 0) {
        if (A246691_target == 0) {
            for (int i = 0; i < depth; ++i) A246691_parts[i] = A246691_cur[i];
            A246691_len = depth;
            A246691_found = 1;
        } else {
            A246691_target--;
        }
        return;
    }
    for (int p = minp; p <= rem && !A246691_found; ++p) {
        A246691_cur[depth] = p;
        A246691_gen(rem - p, p + 1, depth + 1);
    }
}

seq_t a(idx_t n)
{
    A246691_target = (unsigned long long)n;
    A246691_found = 0;
    A246691_len = 0;
    for (int s = 0; !A246691_found; ++s) {
        A246691_gen(s, 1, 0);
    }
    size_t N = (size_t)n;
    seq_t *dp = mem_new(seq_t, N + 1);
    dp[0] = 1;
    for (size_t k = 1; k <= N; ++k) {
        seq_t sum = 0;
        for (int i = 0; i < A246691_len; ++i) {
            size_t p = (size_t)A246691_parts[i];
            if (p > k) break;
            sum += dp[k - p];
        }
        dp[k] = sum;
    }
    seq_t r = dp[N];
    mem_free(dp);
    return r;
}
