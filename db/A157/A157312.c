/*
 * A157312  G.f.: A(x) = exp(Sum_{n>=1} A157311(n)*x^n/n) = Product_{n>=1} (1
 *          + A157311(n-1)*x^n).
 * https://oeis.org/A157312
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f.: A(x) = Product_{n>=1} (1 + A157311(n-1)*x^n), with
 *            A157311(n) = Sum_{d|n} -d*(-A157311(d-1))^(n/d), A157311(0) = 1.
 *            The product expansion has no division, so it stays exact modulo
 *            2^bits
 * Range:     u8 n <= 6, u16 n <= 9, u32 n <= 14, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   ipow, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/ipow.h"
#include "../utils/mem.h"

static seq_t *A157311_cache = NULL;
static idx_t  A157311_cache_limit = 0;
static idx_t  A157311_last_computed = 0;

static void A157311_ensure_cache(idx_t n)
{
    if (n < A157311_cache_limit)
        return;

    seq_t *tmp = mem_resize(seq_t, A157311_cache, (n + 1));
    if (!tmp)
        abort();
    A157311_cache = tmp;

    for (idx_t i = A157311_cache_limit; i <= n; ++i)
        A157311_cache[i] = 0;

    A157311_cache_limit = n + 1;

    if (A157311_cache_limit > 0 && A157311_cache[0] == 0)
        A157311_cache[0] = 1;
}

static seq_t A157311_a(idx_t n)
{
    if (n == 0)
        return (seq_t)1;

    A157311_ensure_cache(n);

    for (idx_t i = A157311_last_computed + 1; i <= n; ++i) {
        seq_t sum = 0;

        for (idx_t d = 1; d * d <= i; ++d) {
            if (i % d)
                continue;

            {
                idx_t e = i / d;
                seq_t pw = ipow(A157311_cache[d - 1], (seq_t)e);
                if (e & 1ULL)
                    sum += (seq_t)d * pw;
                else
                    sum -= (seq_t)d * pw;
            }

            idx_t q = i / d;
            if (q != d) {
                idx_t e = d;
                seq_t pw = ipow(A157311_cache[q - 1], (seq_t)e);
                if (e & 1ULL)
                    sum += (seq_t)q * pw;
                else
                    sum -= (seq_t)q * pw;
            }
        }

        A157311_cache[i] = sum;
    }

    if (n > A157311_last_computed)
        A157311_last_computed = n;
    return A157311_cache[n];
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)1;

    seq_t *p = mem_new(seq_t, (size_t)(n + 1));
    if (!p)
        abort();

    p[0] = 1;
    for (idx_t k = 1; k <= n; ++k) {
        seq_t c = A157311_a(k - 1);
        for (idx_t j = n; j >= k; --j) {
            p[j] += c * p[j - k];
            if (j == k)
                break;
        }
    }

    seq_t res = p[n];
    mem_free(p);
    return res;
}
