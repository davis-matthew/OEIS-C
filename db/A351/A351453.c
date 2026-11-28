/*
 * A351453  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A006530(i) = A006530(j) and A007733(i) = A007733(j) for all i,
 *          j >= 1.
 * https://oeis.org/A351453
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = RGS transform of the pair [A006530(n), A007733(n)]: a(n)
 *            = index of the first occurrence of this pair among n=1,2,...;
 *            computed by incremental scan with memoization
 * Range:     u8 n <= 772, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A351453_g = 0;   /* gpf per index */
static uint64_t *A351453_p = 0;   /* period per index */
static uint64_t *A351453_r = 0;   /* rank per index */
static uint64_t *A351453_dg = 0;  /* distinct pairs: gpf */
static uint64_t *A351453_dp = 0;  /* distinct pairs: period */
static uint64_t A351453_cnt = 0;  /* indices computed */
static uint64_t A351453_nd = 0;   /* distinct count */
static uint64_t A351453_cap = 0;

static uint64_t A351453_gpf(uint64_t n)
{
    if (n == 1) return 1;
    uint64_t g = 1, m = n;
    while (m % 2 == 0) { g = 2; m /= 2; }
    for (uint64_t i = 3; i * i <= m; i += 2)
        while (m % i == 0) { g = i; m /= i; }
    if (m > 1) g = m;
    return g;
}

static uint64_t A351453_per(uint64_t n)
{
    uint64_t q = n;
    while (q % 2 == 0) q /= 2;
    if (q == 1) return 1;
    uint64_t pw = 2 % q, ord = 1;
    while (pw != 1) {
        pw = (pw * 2) % q;
        ord++;
    }
    return ord;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N > A351453_cap) {
        uint64_t nc = N < 1024 ? 1024 : N;
        A351453_r = (uint64_t *)realloc(A351453_r, (nc + 1) * sizeof(uint64_t));
        A351453_dg = (uint64_t *)realloc(A351453_dg, (nc + 1) * sizeof(uint64_t));
        A351453_dp = (uint64_t *)realloc(A351453_dp, (nc + 1) * sizeof(uint64_t));
        A351453_cap = nc;
    }
    while (A351453_cnt < N) {
        uint64_t m = A351453_cnt + 1;
        uint64_t g = A351453_gpf(m), p = A351453_per(m);
        uint64_t k, found = 0;
        for (k = 0; k < A351453_nd; k++) {
            if (A351453_dg[k] == g && A351453_dp[k] == p) { found = k + 1; break; }
        }
        if (!found) {
            A351453_dg[A351453_nd] = g;
            A351453_dp[A351453_nd] = p;
            A351453_nd++;
            found = A351453_nd;
        }
        A351453_r[m] = found;
        A351453_cnt = m;
    }
    return (seq_t)A351453_r[N];
}
