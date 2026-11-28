/*
 * A161507  First occurrence of n in A161506.
 * https://oeis.org/A161507
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = least m with A161506(m) = n; found by a search over m
 *            with non-increasing prime exponents (products of primorials),
 *            raising the bound until n is found (assumes the minimal m has
 *            that form)
 * Range:     u8 n <= 6, u16 n <= 9, u32 n <= 12, u64 n <= 13, u128 n <= 13,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 13 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>

static const uint64_t A161507_P[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};

static uint64_t A161507_pr[16];
static int      A161507_ex[16];
static int      A161507_np;
static uint64_t A161507_phi;

static uint64_t A161507_cnt(int i, uint64_t d)
{
    if (i == A161507_np)
        return d > A161507_phi / 2 ? 1 : 0;
    uint64_t s = 0;
    uint64_t x = d;
    for (int k = 0; k <= A161507_ex[i]; k++) {
        s += A161507_cnt(i + 1, x);
        if (k < A161507_ex[i]) x *= A161507_pr[i];
    }
    return s;
}

static uint64_t A161507_target;
static uint64_t A161507_limit;
static uint64_t A161507_best;

static void A161507_dfs(int idx, int maxe, uint64_t cur, uint64_t phi)
{
    if (cur < A161507_best) {
        A161507_np = idx;
        A161507_phi = phi;
        if (A161507_cnt(0, 1) == A161507_target)
            A161507_best = cur;
    }
    if (idx >= 16) return;
    uint64_t p = A161507_P[idx];
    uint64_t c = cur;
    uint64_t ph = phi;
    for (int e = 1; e <= maxe; e++) {
        if (c > A161507_limit / p) break;
        c *= p;
        ph = (e == 1) ? ph * (p - 1) : ph * p;
        if (c >= A161507_best) break;
        A161507_pr[idx] = p;
        A161507_ex[idx] = e;
        A161507_dfs(idx + 1, e, c, ph);
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    A161507_target = (uint64_t)n;
    uint64_t L = 1000;
    for (;;) {
        A161507_limit = L;
        A161507_best = UINT64_MAX;
        A161507_dfs(0, 70, 1, 1);
        if (A161507_best != UINT64_MAX)
            return (seq_t)A161507_best;
        if (L == UINT64_MAX) break;
        if (L > UINT64_MAX / 8) L = UINT64_MAX;
        else L *= 8;
    }
    return 0;
}
