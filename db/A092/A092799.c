/*
 * A092799  Denominator of partial products in an approximation to Pi/2.
 * https://oeis.org/A092799
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, frac
 * Formula:   a(n) = Product_{k=1..n+1} A122215(k)^(2^(n-k+1))
 * Range:     u8 n <= 3, u16 n <= 3, u32 n <= 4, u64 n <= 4, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 6 (2026-11-21)
 * Helpers:   build_primes_upto, factor_u64, ipow, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/build_primes_upto.h"
#include "../utils/factor_u64.h"
#include "../utils/ipow.h"
#include "../utils/mem.h"

static uint64_t *A122215_primes = NULL;
static size_t    A122215_prime_cnt = 0;
static idx_t     A122215_max_sieved = 0;
static int      *A122215_pmap = NULL;
static size_t    A122215_pmap_size = 0;

#define A122215_MAXP 2000
static seq_t A122215_even[A122215_MAXP];
static seq_t A122215_odd[A122215_MAXP];

static void A122215_ensure(idx_t n)
{
    if (n <= A122215_max_sieved)
        return;
    if (A122215_primes) free(A122215_primes);
    if (A122215_pmap) free(A122215_pmap);
    build_primes_upto(n, &A122215_primes, &A122215_prime_cnt);
    A122215_max_sieved = n;
    A122215_pmap_size = (size_t)n + 1;
    A122215_pmap = (int *)malloc(A122215_pmap_size * sizeof(int));
    if (!A122215_pmap) exit(EXIT_FAILURE);
    for (size_t i = 0; i < A122215_pmap_size; ++i)
        A122215_pmap[i] = -1;
    for (size_t i = 0; i < A122215_prime_cnt; ++i)
        A122215_pmap[A122215_primes[i]] = (int)i;
}

static seq_t A122215_a(idx_t n)
{
    if (n <= 2)
        return (seq_t)1;
    A122215_ensure(n);

    size_t prime_count = 0;
    while (prime_count < A122215_prime_cnt && A122215_primes[prime_count] <= (uint64_t)n)
        ++prime_count;

    for (size_t i = 0; i < prime_count; ++i) {
        A122215_even[i] = 0;
        A122215_odd[i] = 0;
    }

    seq_t C = 1;
    uint64_t pf[64];
    uint64_t ep[64];
    size_t pf_cnt;

    for (idx_t k = 1; k <= n; ++k) {
        factor_u64((uint64_t)k, pf, ep, &pf_cnt);
        for (size_t j = 0; j < pf_cnt; ++j) {
            int idx = A122215_pmap[(size_t)pf[j]];
            if (idx < 0)
                continue;
            seq_t mult = C * (seq_t)ep[j];
            if (k & 1U)
                A122215_odd[idx] += mult;
            else
                A122215_even[idx] += mult;
        }
        if (k < n) {
            seq_t num = C * (seq_t)(n - k);
            C = num / (seq_t)k;
        }
    }

    seq_t result = (seq_t)1;
    for (size_t i = 0; i < prime_count; ++i) {
        if (A122215_odd[i] > A122215_even[i]) {
            seq_t e = A122215_odd[i] - A122215_even[i];
            result = result * ipow((seq_t)A122215_primes[i], e);
        }
    }
    return result;
}

seq_t a(idx_t n)
{
    A122215_ensure(n + 1);
    seq_t r = (seq_t)1;
    for (idx_t k = 1; k <= n + 1; ++k) {
        r = r * r;
        r = r * A122215_a(k);
    }
    return r;
}
