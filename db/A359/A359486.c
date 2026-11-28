/*
 * A359486  Indices of primes in A087712.
 * https://oeis.org/A359486
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A087712(k) is prime; found by scanning k
 *            upward and testing primality of A087712(k)
 * Range:     u8 n <= 9, u16 n <= 42, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   build_primes_upto, factor_u64, is_prime_seq, num_digits_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/build_primes_upto.h"
#include "../utils/factor_u64.h"
#include "../utils/num_digits_idx.h"
#include "../utils/is_prime_seq.h"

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

static idx_t *A359486_found = NULL;
static size_t A359486_cnt = 0;
static size_t A359486_cap = 0;
static idx_t A359486_scanned = 0;
static idx_t A359486_warm = 0;

seq_t a(idx_t n) {
    while (A359486_cnt < (size_t)n) {
        idx_t k = A359486_scanned + 1;
        if (k > A359486_warm) {
            A359486_warm = 2 * k + 1024;
            (void)A087712_a(A359486_warm);
        }
        seq_t v = A087712_a(k);
        A359486_scanned = k;
        if (is_prime_seq(v)) {
            if (A359486_cnt == A359486_cap) {
                A359486_cap = A359486_cap ? A359486_cap * 2 : 256;
                A359486_found = (idx_t *)realloc(A359486_found, A359486_cap * sizeof(idx_t));
            }
            A359486_found[A359486_cnt++] = k;
        }
    }
    return (seq_t)A359486_found[n - 1];
}
