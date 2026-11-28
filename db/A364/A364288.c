/*
 * A364288  a(n) = n - A243071(n).
 * https://oeis.org/A364288
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = n - A243071(n), where A243071(1)=0, A243071(2)=1,
 *            A243071(2n)=2*A243071(n),
 *            A243071(2n+1)=1+2*A243071(A064989(2n+1))
 * Range:     i8 n <= 18, i16 n <= 52, i32 n <= 130, i64 n <= 310,
 *            i128 n <= 718, big any n
 * Validated: full, pass, 12288 terms through n = 12288 (2026-11-26)
 * Helpers:   factor_u64, is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/is_prime.h"

static uint64_t A364288_prev_prime(uint64_t n)
{
    uint64_t p = n - 1;
    for (;; --p) {
        if (is_prime((idx_t)p)) return p;
    }
}

/* A064989 for odd m > 1 */
static uint64_t A364288_f(uint64_t m)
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
        b = A364288_prev_prime(pr[i]);
        for (e = 0; e < ex[i]; ++e) res *= b;
    }
    return res;
}

static seq_t A364288_go(uint64_t n)
{
    if (n == 1) return (seq_t)0;
    if (n == 2) return (seq_t)1;
    if ((n & 1ULL) == 0) {
        unsigned k = 0;
        unsigned j;
        seq_t v;
        while ((n & 1ULL) == 0) { n >>= 1; ++k; }
        if (n == 1) { v = (seq_t)1; k -= 1; }
        else v = A364288_go(n);
        for (j = 0; j < k; ++j) v = v * 2;
        return v;
    }
    return (seq_t)1 + (seq_t)2 * A364288_go(A364288_f(n));
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    return (seq_t)n - A364288_go((uint64_t)n);
}
