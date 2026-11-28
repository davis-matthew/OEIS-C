/*
 * A378754  Dirichlet convolution of -A252748 and A323910.
 * https://oeis.org/A378754
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{d|n} -A252748(d)*A323910(n/d), where A252748(n) =
 *            A003961(n) - 2*n and A323910 is the Dirichlet inverse of A033879
 *            (deficiency)
 * Range:     i8 n <= 31, i16 n <= 1023, i32 n <= 20000, i64 n <= 20000,
 *            i128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   mem, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/next_prime.h"
#include "../utils/mem.h"

static seq_t A003961_a(idx_t n) {
    seq_t result = 1;
    uint64_t m = n;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t q = next_prime(p);
            while (m % p == 0) {
                m /= p;
                result *= (seq_t)q;
            }
        }
    }
    if (m > 1) {
        result *= (seq_t)next_prime(m);
    }
    return result;
}

static seq_t A252748_a(idx_t n) {
    return A003961_a(n) - (seq_t)2 * (seq_t)n;
}

static seq_t* A323910_sigma_arr = NULL;
static seq_t* A323910_a_arr     = NULL;
static idx_t  A323910_cap       = 0;

static void A323910_ensure(idx_t n)
{
    if (n <= A323910_cap) return;
    if (n < 1024) n = 1024;
    if (n < 2 * A323910_cap && A323910_cap > 0) n = 2 * A323910_cap;

    seq_t* ns = mem_new(seq_t, (size_t)n + 1);
    if (!ns) return;
    for (idx_t i = 1; i <= n; ++i)
        for (idx_t j = i; j <= n; j += i)
            ns[j] += (seq_t)i;

    seq_t* na = mem_new(seq_t, (size_t)n + 1);
    if (!na) { mem_free(ns); return; }
    na[1] = (seq_t)1;
    for (idx_t i = 2; i <= n; ++i) {
        seq_t sum = 0;
        for (idx_t d = 1; d * d <= i; ++d) {
            if (i % d) continue;
            idx_t k = i / d;
            if (d < i) {
                seq_t f = (seq_t)2 * (seq_t)k - ns[k];
                sum += f * na[d];
            }
            if (k < i && k != d) {
                seq_t f = (seq_t)2 * (seq_t)d - ns[d];
                sum += f * na[k];
            }
        }
        na[i] = -sum;
    }
    mem_free(A323910_sigma_arr);
    mem_free(A323910_a_arr);
    A323910_sigma_arr = ns;
    A323910_a_arr = na;
    A323910_cap = n;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    A323910_ensure(n);
    seq_t total = 0;
    for (idx_t d = 1; d * d <= n; ++d) {
        if (n % d) continue;
        idx_t k = n / d;
        total -= A252748_a(d) * A323910_a_arr[k];
        if (k != d)
            total -= A252748_a(k) * A323910_a_arr[d];
    }
    return total;
}
