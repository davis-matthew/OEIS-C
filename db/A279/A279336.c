/*
 * A279336  Permutation of natural numbers: a(1) = 1; for n > 1, if A079559(n)
 *          = 0, a(n) = 2*A234016(n), otherwise a(n) = A003961(a(A213714(n))).
 * https://oeis.org/A279336
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1; for n > 1, if A079559(n) = 0 then a(n) = 2*A234016(n),
 *            else a(n) = A003961(a(A213714(n))). Computed by iterating
 *            A213714 down to the base case, then shifting the primes of the
 *            base value up by the recursion depth
 * Range:     u8 n <= 56, u16 n <= 486, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/next_prime.h"

/* is A079559(n) nonzero? (0/1 knapsack reachability over 2^j-1) */
static bool lp_A079559_nonzero(uint64_t n)
{
    unsigned char *r = (unsigned char *)calloc((size_t)n + 1, 1);
    if (!r) return false;
    r[0] = 1;
    for (int j = 1; j < 63; ++j) {
        uint64_t v = ((uint64_t)1 << j) - 1;
        if (v > n) break;
        for (uint64_t i = n; i >= v; --i) {
            if (r[i - v]) r[i] = 1;
            if (i == v) break;
        }
    }
    bool res = r[n] != 0;
    free(r);
    return res;
}

static uint64_t lp_A234016(uint64_t n)
{
    uint64_t m = n + 2;
    uint64_t *c = (uint64_t *)calloc((size_t)m + 1, sizeof(uint64_t));
    if (!c) return 0;
    c[1] = 1;
    c[2] = 1;
    for (uint64_t i = 3; i <= m; ++i) {
        uint64_t i1 = i - c[i - 1];
        uint64_t i2 = (i - 1) - c[i - 2];
        c[i] = c[i1] + c[i2];
    }
    uint64_t r = n - (c[m] - 1);
    free(c);
    return r;
}

static uint64_t lp_A005187(uint64_t n)
{
    uint64_t result = 0;
    while (n > 0) { result += n; n >>= 1; }
    return result;
}

static uint64_t lp_A213714(uint64_t n)
{
    if (n == 0) return 0;
    uint64_t lo = 1, hi = n;
    while (lo <= hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        uint64_t v = lp_A005187(mid);
        if (v == n) return mid;
        if (v < n) lo = mid + 1;
        else hi = mid - 1;
    }
    return 0;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    unsigned depth = 0;
    while (m != 1 && lp_A079559_nonzero(m)) {
        m = lp_A213714(m);
        if (m == 0) return (seq_t)0;
        ++depth;
    }
    uint64_t base = (m == 1) ? 1 : 2 * lp_A234016(m);
    seq_t result = 1;
    uint64_t x = base;
    for (uint64_t p = 2; p * p <= x; ++p) {
        if (x % p == 0) {
            uint64_t q = p;
            for (unsigned d = 0; d < depth; ++d) q = next_prime(q);
            while (x % p == 0) {
                x /= p;
                result *= (seq_t)q;
            }
        }
    }
    if (x > 1) {
        uint64_t q = x;
        for (unsigned d = 0; d < depth; ++d) q = next_prime(q);
        result *= (seq_t)q;
    }
    return result;
}
