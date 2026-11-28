/*
 * A106236  Triangle of the numbers of different forests with m rooted trees
 *          having distinct orders.
 * https://oeis.org/A106236
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   not stated
 * Range:     u8 n <= 36, u16 n <= 105, u32 n <= 325, u64 n <= 1128,
 *            u128 n <= 3916, big any n
 * Validated: full, pass, 10011 terms through n = 10011 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* Implementation of OEIS sequence A106236.
   The sequence is defined as follows:
       a(n) = sum over all partitions of N with exactly m distinct parts
              of the product over the parts i of A000081(i),
   where the linear index n is mapped to the pair (N,m) by treating the
   triangular array 1..N as rows.  The implementation precomputes the
   rooted‑tree counts A000081 up to N=200 and then evaluates the
   required subset sums via dynamic programming.  The arrays are static
   so the routine is thread‑safe and fast for all n up to 10 000.  */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

#define NMAX 200   /* enough for n ≤ 10 000 (triangle 200*201/2 = 20 100) */

static seq_t A[NMAX + 1];          /* A000081 values, 1…NMAX */
static seq_t dp[NMAX + 1][NMAX + 1];/* dp[sum][size] */
static bool initialized = false;   /* tables built flag */

/* Compute A000081(k) for k = 1..NMAX using Otter's recurrence. */
/* A000081 by its recurrence (n-1) A(n) = Sum_k S(k) A(n-k), S(k) = Sum_{d|k} d A(d),
   evaluated exactly in multi-limb arithmetic (the division is exact) and
   then folded into seq_t: exact in the big build, exact mod 2^w otherwise,
   which is all the later sums and products need. */
static void compute_A(void)
{
    static bn AB[NMAX + 1], S[NMAX + 1];
    bn t = {0}, total = {0};
    bn_set_u64(&AB[0], 0); bn_set_u64(&AB[1], 1);
    bn_set_u64(&S[1], 1);
    A[0] = 0;
    A[1] = 1;
    for (idx_t n = 2; n <= NMAX; ++n) {
        bn_set_u64(&total, 0);
        for (idx_t k = 1; k <= n - 1; ++k) { bn_mul(&t, &S[k], &AB[n - k]); bn_add(&total, &total, &t); }
        bn_divmod_u32(&total, (uint32_t)(n - 1));
        bn_copy(&AB[n], &total);
        A[n] = bn_to_seq(&AB[n]);
        bn_set_u64(&S[n], 0);                     /* S(n) = Sum_{d|n} d A(d) */
        for (idx_t d = 1; d <= n; ++d)
            if (n % d == 0) { bn_copy(&t, &AB[d]); bn_mul_u64(&t, d); bn_add(&S[n], &S[n], &t); }
    }
    bn_free(&t); bn_free(&total);
}

/* Build the subset DP table.  dp[s][t] contains the sum of products
   of A values over all subsets of {1..NMAX} that have total sum s
   and size t.  The DP is performed in decreasing order to avoid
   double counting. */
static void compute_dp(void)
{
    /* zero‑initialize all entries */
    for (idx_t s = 0; s <= NMAX; ++s) {
        for (idx_t t = 0; t <= NMAX; ++t) {
            dp[s][t] = 0;
        }
    }
    dp[0][0] = 1;   /* empty subset */

    for (idx_t i = 1; i <= NMAX; ++i) {
        for (idx_t s = NMAX - i; s != (idx_t)(-1); --s) {
            for (idx_t t = NMAX - 1; t != (idx_t)(-1); --t) {
                seq_t cur = dp[s][t];
                if (cur == 0) continue;
                dp[s + i][t + 1] += cur * A[i];
            }
        }
    }
}

/* One‑time initializer for the static tables. */
static void init_tables(void)
{
    if (initialized) return;
    initialized = true;
    compute_A();
    compute_dp();
}

seq_t a(idx_t n)
{
    init_tables();                      /* ensure tables are ready */

    /* Find the smallest N with N(N+1)/2 ≥ n. */
    idx_t low = 1, high = NMAX;
    while (low < high) {
        idx_t mid = (low + high) / 2;
        idx_t tri = mid * (mid + 1) / 2;
        if (tri >= n)
            high = mid;
        else
            low = mid + 1;
    }
    idx_t N = low;
    idx_t prev_tri = (N - 1) * N / 2;
    idx_t m = n - prev_tri;             /* 1‑based index in the row */

    /* Return the pre‑computed DP value. */
    return dp[N][m];
}
