/*
 * A308271  G.f. A(x) satisfies: A(x) = (1/(1 - x)) * A(x^2)*A(x^3)*A(x^5)*
 *          ... *A(x^prime(k))* ...
 * https://oeis.org/A308271
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   Euler transform of A008480: a(n) = (1/n) * Sum_{k=1..n}
 *            c(k)*a(n-k), a(0) = 1, where c(k) = Sum_{d|k} d*A008480(d)
 * Range:     u8 n <= 8, u16 n <= 24, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 47 (2026-11-21)
 * Helpers:   binomial, factor_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"
#include "../utils/binomial.h"
#include "../utils/factor_u64.h"

static seq_t A008480_a(idx_t n)
{
    if (n == 1)
        return (seq_t)1;
    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt = 0;
    factor_u64((uint64_t)n, primes, exps, &cnt);
    idx_t sum = 0;
    seq_t res = (seq_t)1;
    for (size_t i = 0; i < cnt; ++i) {
        idx_t k = (idx_t)exps[i];
        sum += k;
        seq_t choose = binomial(sum, k);
        res *= choose;
    }
    return res;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)1;
    size_t N = (size_t)n;
    seq_t *c = mem_new(seq_t, N + 1);
    seq_t *r = mem_new(seq_t, N + 1);
    for (size_t d = 1; d <= N; ++d) {
        seq_t t = (seq_t)d * A008480_a((idx_t)d);
        for (size_t m = d; m <= N; m += d)
            c[m] += t;
    }
    r[0] = (seq_t)1;
    for (size_t i = 1; i <= N; ++i) {
        seq_t s = (seq_t)0;
        for (size_t k = 1; k <= i; ++k)
            s += c[k] * r[i - k];
        r[i] = s / (seq_t)i;
    }
    seq_t res = r[N];
    mem_free(c);
    mem_free(r);
    return res;
}
