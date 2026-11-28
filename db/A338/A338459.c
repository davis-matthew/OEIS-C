/*
 * A338459  Position of first occurrence of n in A340300.
 * https://oeis.org/A338459
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = smallest k with A340300(k) = n, found by a
 *            branch-and-bound search backwards from 1. Predecessors of x are:
 *            3x; x/2 when x == 2 (mod 6); and d*(3x-d) when d is the larger
 *            of the two middle divisors' partner pair, i.e. d < 3x-d, 3 does
 *            not divide d, and d is the largest divisor of d*(3x-d)...
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 29, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 29 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

#define A338459_MAXN 64
#define A338459_SAT ((uint64_t)1 << 62)

static uint64_t A338459_vals[A338459_MAXN];
static int A338459_have = 0;
static uint64_t A338459_best;

/* Lower bound on any value reached r backward steps from v, when v cannot be
   halved (v is not 2 mod 6). Each step either multiplies by 3 (giving at least
   3v-1), or uses two steps: an even pair predecessor (>= 6v-4) and then a halving. */
static uint64_t A338459_F(uint64_t v, unsigned r) {
    if (v < 1) v = 1;
    for (unsigned i = 0; i < r / 2; i++) {
        if (v >= A338459_SAT / 3) return A338459_SAT;
        v = 3 * v - 2;
    }
    if (r & 1u) {
        if (v >= A338459_SAT / 3) return A338459_SAT;
        v = 3 * v - 1;
    }
    return v;
}

/* Lower bound for the real node x with r steps left */
static uint64_t A338459_LB(uint64_t x, unsigned r) {
    if (r == 0) return x;
    uint64_t v = A338459_F(x, r);
    if (x % 6 == 2) {
        uint64_t w = A338459_F(x / 2, r - 1);
        if (w < v) v = w;
    }
    return v;
}

/* Lower bound for k with r steps left, assuming k might be halved (monotone in k) */
static uint64_t A338459_LBh(uint64_t k, unsigned r) {
    if (r == 0) return k;
    uint64_t v = A338459_F(k, r);
    uint64_t w = A338459_F(k / 2, r - 1);
    return w < v ? w : v;
}

static int A338459_hasdiv(const uint64_t *pr, const int *ex, int np, int i,
                          uint64_t cur, uint64_t lo, uint64_t hi) {
    if (cur > lo && cur < hi) return 1;
    if (i == np) return 0;
    uint64_t c = cur;
    for (int j = 0; j <= ex[i]; j++) {
        if (A338459_hasdiv(pr, ex, np, i + 1, c, lo, hi)) return 1;
        if (c > hi / pr[i]) break;
        c *= pr[i];
        if (c >= hi) break;
    }
    return 0;
}

static void A338459_addp(uint64_t *pr, int *ex, int *np, uint64_t p, int e) {
    for (int i = 0; i < *np; i++)
        if (pr[i] == p) { ex[i] += e; return; }
    pr[*np] = p; ex[*np] = e; (*np)++;
}

/* Is d the largest divisor of d*e that is <= sqrt(d*e)? (d < e) That holds when
   no divisor of d*e lies strictly between d and e. */
static bool A338459_valid(uint64_t d, uint64_t e) {
    if (is_prime_u64(e)) return true;
    uint64_t pr[64];
    int ex[64];
    int np = 0;
    /* factor d */
    uint64_t t = d;
    for (uint64_t p = 2; p * p <= t; p++) {
        if (t % p == 0) {
            int c = 0;
            while (t % p == 0) { t /= p; c++; }
            A338459_addp(pr, ex, &np, p, c);
        }
    }
    if (t > 1) A338459_addp(pr, ex, &np, t, 1);
    /* factor e, trial dividing only by primes up to d */
    uint64_t c = e;
    uint64_t p = 2;
    while (p <= d && p * p <= c) {
        if (c % p == 0) {
            int k = 0;
            while (c % p == 0) { c /= p; k++; }
            A338459_addp(pr, ex, &np, p, k);
        }
        p++;
    }
    if (c > 1) {
        if (p * p <= c) {
            /* every prime factor of c is > d; if c is composite, its smallest
               prime factor is a divisor in (d, sqrt(de)] */
            if (!is_prime_u64(c)) return false;
        }
        A338459_addp(pr, ex, &np, c, 1);
    }
    return !A338459_hasdiv(pr, ex, np, 0, 1, d, e);
}

static void A338459_dfs(uint64_t x, unsigned r) {
    if (r == 0) {
        if (x < A338459_best) A338459_best = x;
        return;
    }
    /* halving predecessor */
    if (x % 6 == 2 && x != 2) {
        uint64_t y = x / 2;
        if (A338459_LB(y, r - 1) < A338459_best) A338459_dfs(y, r - 1);
    }
    /* middle-divisor predecessors k = d*e with d + e = 3x */
    uint64_t s = 3 * x;
    for (uint64_t d = 1; 2 * d < s; d++) {
        if (d % 3 == 0) continue;
        uint64_t e = s - d;
        if (d > (2 * A338459_best + 2) / e) break;
        uint64_t k = d * e;
        if (A338459_LBh(k, r - 1) >= A338459_best) break;
        if (A338459_LB(k, r - 1) >= A338459_best) continue;
        if (!A338459_valid(d, e)) continue;
        A338459_dfs(k, r - 1);
    }
    /* times-3 predecessor */
    {
        uint64_t y = 3 * x;
        if (A338459_LB(y, r - 1) < A338459_best) A338459_dfs(y, r - 1);
    }
}

seq_t a(idx_t n) {
    if (n >= A338459_MAXN) return (seq_t)0;
    if (A338459_have == 0) {
        A338459_vals[0] = 1;
        A338459_have = 1;
    }
    while ((idx_t)A338459_have <= n) {
        int m = A338459_have;
        uint64_t prev = A338459_vals[m - 1];
        if (prev >= A338459_SAT / 4) return (seq_t)0;
        A338459_best = 3 * prev + 1;
        A338459_dfs(1, (unsigned)m);
        A338459_vals[m] = A338459_best;
        A338459_have = m + 1;
    }
    return (seq_t)A338459_vals[n];
}
