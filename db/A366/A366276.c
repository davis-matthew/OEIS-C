/*
 * A366276  Permutation of nonnegative integers: a(n) = A057889(A243071(n)).
 * https://oeis.org/A366276
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A057889(A243071(n)); A243071(1)=0, A243071(2)=1,
 *            A243071(2n)=2*A243071(n),
 *            A243071(2n+1)=1+2*A243071(A064989(2n+1))
 * Range:     u8 n <= 22, u16 n <= 58, u32 n <= 136, u64 n <= 312,
 *            u128 n <= 726, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   factor_u64, is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/is_prime.h"

static uint64_t A366276_prev_prime(uint64_t n)
{
    uint64_t p = n - 1;
    for (;; --p) {
        if (is_prime((idx_t)p)) return p;
    }
}

/* A064989 for odd m > 1 */
static uint64_t A366276_f(uint64_t m)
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
        b = A366276_prev_prime(pr[i]);
        for (e = 0; e < ex[i]; ++e) res *= b;
    }
    return res;
}

static seq_t A366276_go(uint64_t n)
{
    if (n == 1) return (seq_t)0;
    if (n == 2) return (seq_t)1;
    if ((n & 1ULL) == 0) {
        unsigned k = 0;
        unsigned j;
        seq_t v;
        while ((n & 1ULL) == 0) { n >>= 1; ++k; }
        if (n == 1) { v = (seq_t)1; k -= 1; }
        else v = A366276_go(n);
        for (j = 0; j < k; ++j) v = v * 2;
        return v;
    }
    return (seq_t)1 + (seq_t)2 * A366276_go(A366276_f(n));
}

/* A057889: reverse binary digits of odd part, keep trailing zeros */
static seq_t A366276_rev(seq_t v)
{
    unsigned tz = 0, j;
    seq_t rev = 0;
    if (v == 0) return (seq_t)0;
    while ((v & 1) == 0) { v >>= 1; ++tz; }
    while (v > 0) {
        rev = (rev << 1) | (v & 1);
        v >>= 1;
    }
    for (j = 0; j < tz; ++j) rev = rev * 2;
    return rev;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    return A366276_rev(A366276_go((uint64_t)n));
}
