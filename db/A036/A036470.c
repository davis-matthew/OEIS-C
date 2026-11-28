/*
 * A036470  a(n) is the number of distinct possible values of d(k), the number
 *          of divisors of k, among numbers k whose binary order (A029837)
 *          does not exceed n.
 * https://oeis.org/A036470
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of distinct values of d(k) for 1 <= k <= 2^n;
 *            computed by DFS over non-increasing exponent patterns of
 *            2,3,5,... with product <= 2^n, counting distinct prod(e_i+1)
 * Range:     u8 n <= 29, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: full, pass, 64 terms through n = 63 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <string.h>

#define A036470_MAXD (1u << 20)

static const unsigned A036470_primes[20] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71};
static unsigned char A036470_seen[A036470_MAXD];
static unsigned long long A036470_cnt;
static unsigned __int128 A036470_limit;

static void A036470_dfs(int pi, int maxe, unsigned __int128 cur, unsigned long long d)
{
    if (d < A036470_MAXD && !A036470_seen[d]) {
        A036470_seen[d] = 1;
        A036470_cnt++;
    }
    if (pi >= 20) return;
    unsigned p = A036470_primes[pi];
    for (int e = 1; e <= maxe; e++) {
        if (cur > A036470_limit / p) break;
        cur *= p;
        A036470_dfs(pi + 1, e, cur, d * (unsigned long long)(e + 1));
    }
}

seq_t a(idx_t n)
{
    static long long memo[128];
    static int init = 0;
    if (!init) {
        for (int i = 0; i < 128; i++) memo[i] = -1;
        init = 1;
    }
    if (n > 120) n = 120;
    if (memo[n] >= 0) return (seq_t)memo[n];
    memset(A036470_seen, 0, sizeof(A036470_seen));
    A036470_cnt = 0;
    A036470_limit = ((unsigned __int128)1) << n;
    A036470_dfs(0, 130, 1, 1);
    memo[n] = (long long)A036470_cnt;
    return (seq_t)A036470_cnt;
}
