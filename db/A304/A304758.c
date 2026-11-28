/*
 * A304758  Restricted growth sequence transform of A304759(n), formed from
 *          1-digits in ternary representation of A048673(n).
 * https://oeis.org/A304758
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of A304759: each
 *            distinct value of A304759(m), m=1..n, is numbered 1,2,3,... in
 *            order of first appearance. A304759(n) = A289813(A048673(n)),
 *            A048673(n) = (A003961(n)+1)/2
 * Range:     u8 n <= 47, u16 n <= 1535, u32 n <= 33859, u64 n <= 33629,
 *            u128 n <= 30207, big n <= 12424
 * Validated: full, timeout, 12424 terms through n = 12424 (2026-11-26)
 * Helpers:   factor_u64, mem, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/next_prime.h"
#include "../utils/mem.h"

static seq_t A304758_A048673(idx_t n)
{
    if (n == 1)
        return (seq_t)1;

    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt = 0;

    factor_u64((uint64_t)n, primes, exps, &cnt);

    seq_t prod = (seq_t)1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t np = next_prime(primes[i]);
        for (uint64_t k = 0; k < exps[i]; ++k)
            prod = prod * (seq_t)np;
    }
    return (prod + (seq_t)1) / (seq_t)2;
}

static seq_t A304758_A289813(seq_t x)
{
    if (x == 0)
        return 0;
    seq_t r = A304758_A289813(x / 3);
    if (x % 3 == 1)
        return (r << 1) | 1;
    return r << 1;
}

static seq_t A304758_A304759(idx_t n)
{
    return A304758_A289813(A304758_A048673(n));
}

seq_t a(idx_t n)
{
    size_t cap = 64;
    size_t cnt = 0;
    seq_t *distinct = mem_new(seq_t, cap);
    seq_t result = (seq_t)1;

    for (idx_t m = 1; m <= n; ++m) {
        seq_t v = A304758_A304759(m);
        size_t pos = cnt;
        for (size_t i = 0; i < cnt; ++i) {
            if (distinct[i] == v) {
                pos = i;
                break;
            }
        }
        if (pos == cnt) {
            if (cnt == cap) {
                cap *= 2;
                distinct = mem_resize(seq_t, distinct, cap);
            }
            distinct[cnt++] = v;
        }
        if (m == n)
            result = (seq_t)(pos + 1);
    }

    mem_free(distinct);
    return result;
}
