/*
 * A297171  Möbius transform of A243071.
 * https://oeis.org/A297171
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} mu(n/d)*A243071(d), with A243071(1)=0,
 *            A243071(2)=1, A243071(2n)=2*A243071(n),
 *            A243071(2n+1)=1+2*A243071(A064989(2n+1))
 * Range:     u8 n <= 22, u16 n <= 58, u32 n <= 136, u64 n <= 312,
 *            u128 n <= 726, big any n
 * Validated: full, pass, 4096 terms through n = 4096 (2026-11-26)
 * Helpers:   factor_u64, is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/is_prime.h"

static uint64_t A243071_prev_prime(uint64_t n)
{
    uint64_t p = n - 1;
    for (;; --p) {
        if (is_prime((idx_t)p)) return p;
    }
}

static uint64_t A243071_f(uint64_t m)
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
        b = A243071_prev_prime(pr[i]);
        for (e = 0; e < ex[i]; ++e) res *= b;
    }
    return res;
}

static seq_t A243071_go(uint64_t n)
{
    if (n == 1) return (seq_t)0;
    if (n == 2) return (seq_t)1;
    if ((n & 1ULL) == 0) {
        unsigned k = 0;
        unsigned j;
        seq_t v;
        while ((n & 1ULL) == 0) { n >>= 1; ++k; }
        if (n == 1) { v = (seq_t)1; k -= 1; }
        else v = A243071_go(n);
        for (j = 0; j < k; ++j) v = v * 2;
        return v;
    }
    return (seq_t)1 + (seq_t)2 * A243071_go(A243071_f(n));
}

seq_t a(idx_t n)
{
    uint64_t pr[64];
    uint64_t ex[64];
    size_t cnt = 0;
    size_t mask, total, i;
    seq_t pos = (seq_t)0, neg = (seq_t)0;
    if (n < 1) return (seq_t)0;
    factor_u64((uint64_t)n, pr, ex, &cnt);
    total = (size_t)1 << cnt;
    for (mask = 0; mask < total; ++mask) {
        uint64_t e = 1;
        int bits = 0;
        for (i = 0; i < cnt; ++i) {
            if (mask & ((size_t)1 << i)) { e *= pr[i]; ++bits; }
        }
        {
            seq_t v = A243071_go((uint64_t)n / e);
            if (bits & 1) neg += v;
            else pos += v;
        }
    }
    return pos - neg;
}
