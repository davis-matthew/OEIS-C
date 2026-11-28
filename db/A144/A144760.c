/*
 * A144760  Trajectory of 6 under iteration of the map k -> A087712(k).
 * https://oeis.org/A144760
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 6, a(n) = A087712(a(n-1)); A087712(1)=1, A087712(k-th
 *            prime)=k, otherwise concatenate decimal ranks of prime factors
 *            in nondecreasing order (with multiplicity)
 * Range:     u8 n <= 2, u16 n <= 7, u32 n <= 34, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 34 (2026-11-21)
 * Helpers:   build_primes_upto, factor_u64, num_digits_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/build_primes_upto.h"
#include "../utils/factor_u64.h"
#include "../utils/num_digits_idx.h"

static seq_t A087712_pow10(idx_t e) {
    seq_t res = 1;
    while (e) {
        res *= 10;
        e--;
    }
    return res;
}

static uint64_t *A087712_prime_cache = NULL;
static size_t A087712_prime_cache_cnt = 0;
static idx_t A087712_prime_cache_limit = 0;

static size_t A087712_prime_index(uint64_t p) {
    size_t lo = 0, hi = A087712_prime_cache_cnt;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (A087712_prime_cache[mid] == p) return mid + 1;
        if (A087712_prime_cache[mid] < p) lo = mid + 1;
        else hi = mid;
    }
    return 0;
}

static seq_t A087712_a(idx_t n) {
    if (n == 1) return (seq_t)1;

    if (n > A087712_prime_cache_limit) {
        if (A087712_prime_cache) free(A087712_prime_cache);
        A087712_prime_cache = NULL;
        A087712_prime_cache_cnt = 0;
        build_primes_upto(n, &A087712_prime_cache, &A087712_prime_cache_cnt);
        A087712_prime_cache_limit = n;
    }

    size_t rank = A087712_prime_index((uint64_t)n);
    if (rank != 0) return (seq_t)rank;

    uint64_t facs[32];
    uint64_t exps[32];
    size_t fac_cnt;
    factor_u64((uint64_t)n, facs, exps, &fac_cnt);

    seq_t result = 0;
    for (size_t i = 0; i < fac_cnt; ++i) {
        size_t r = A087712_prime_index(facs[i]);
        int d = num_digits_idx((idx_t)r);
        seq_t pw = A087712_pow10((idx_t)d);
        for (uint64_t rep = 0; rep < exps[i]; ++rep) {
            result = result * pw + (seq_t)r;
        }
    }
    return result;
}

seq_t a(idx_t n) {
    seq_t v = 6;
    for (idx_t i = 0; i < n; ++i) {
        v = A087712_a((idx_t)v);
    }
    return v;
}
