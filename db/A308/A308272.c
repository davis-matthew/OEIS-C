/*
 * A308272  G.f. A(x) satisfies: A(x) = (1 + x) * A(x^2)*A(x^3)*A(x^5)* ...
 *          *A(x^prime(k))* ...
 * https://oeis.org/A308272
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. = Product_{k>=1} (1 + x^k)^A008480(k) (weigh transform of
 *            A008480), a(0) = 1
 * Range:     u8 n <= 23, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 53 (2026-11-21)
 * Helpers:   binomial, factor_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/binomial.h"
#include "../utils/factor_u64.h"
#include "../utils/mem.h"

static seq_t A008480_a(idx_t n)
{
    if (n == 1)
        return (seq_t)1;

    uint64_t primes[64];
    uint64_t exps[64];
    size_t   cnt = 0;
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
    size_t N = (size_t)n;
    seq_t *c = mem_new(seq_t, N + 1);
    c[0] = (seq_t)1;
    for (idx_t k = 1; k <= n; ++k) {
        idx_t b = (idx_t)A008480_a(k);
        for (idx_t m = n; m >= k; --m) {
            seq_t add = (seq_t)0;
            for (idx_t j = 1; j <= b && j * k <= m; ++j) {
                add += binomial(b, j) * c[(size_t)(m - j * k)];
            }
            c[(size_t)m] += add;
        }
    }
    seq_t r = c[N];
    mem_free(c);
    return r;
}
