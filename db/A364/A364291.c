/*
 * A364291  Numbers k such that A243071(k) <= k.
 * https://oeis.org/A364291
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 such that A243071(k) <= k (found by direct
 *            search)
 * Range:     u8 n <= 68, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   factor_u64, is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/is_prime.h"

static uint64_t A364291_prev_prime(uint64_t n)
{
    uint64_t p = n - 1;
    for (;; --p) {
        if (is_prime((idx_t)p)) return p;
    }
}

/* A064989 for odd m > 1 */
static uint64_t A364291_f(uint64_t m)
{
    uint64_t pr[64];
    uint64_t ex[64];
    size_t cnt = 0;
    size_t i;
    uint64_t res = 1;
    factor_u64(m, pr, ex, &cnt);
    for (i = 0; i < cnt; ++i) {
        uint64_t b, e;
        if (pr[i] == 2) continue;
        b = A364291_prev_prime(pr[i]);
        for (e = 0; e < ex[i]; ++e) res *= b;
    }
    return res;
}

static uint64_t A364291_go(uint64_t n)
{
    if (n == 1) return 0;
    if (n == 2) return 1;
    if ((n & 1ULL) == 0) {
        unsigned k = 0;
        unsigned j;
        uint64_t v;
        while ((n & 1ULL) == 0) { n >>= 1; ++k; }
        if (n == 1) { v = 1; k -= 1; }
        else v = A364291_go(n);
        for (j = 0; j < k; ++j) v = v * 2;
        return v;
    }
    return 1 + 2 * A364291_go(A364291_f(n));
}

seq_t a(idx_t n)
{
    uint64_t k = 0;
    uint64_t count = 0;
    if (n < 1) return (seq_t)0;
    while (count < (uint64_t)n) {
        ++k;
        if (A364291_go(k) <= k) ++count;
    }
    return (seq_t)k;
}
