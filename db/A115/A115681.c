/*
 * A115681  Brilliant numbers (A078972) whose digit reversal is the product of
 *          2 palindromes greater than 1.
 * https://oeis.org/A115681
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th Brilliant number (A078972) m such that reverse(m) =
 *            p*q with p, q palindromes > 1; found by search
 * Range:     u8 n <= 4, u16 n <= 19, u32 n <= 40, u64 n <= 40, u128 n <= 40,
 *            big any n
 * Validated: partial, pass, 40 terms through n = 40 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static int A078972_cmp_seq_t(const void *p1, const void *p2)
{
    const seq_t x = *(const seq_t *)p1;
    const seq_t y = *(const seq_t *)p2;
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}

static seq_t A078972_a(idx_t n)
{
    if (n < 1) return (seq_t)0;

    static seq_t *cache = NULL;
    static size_t cache_size = 0;
    static size_t cache_cap = 0;
    static int current_digit = 0;

    while (cache_size < (size_t)n) {
        ++current_digit;

        uint64_t pow10d = 1;
        for (int i = 0; i < current_digit; ++i) pow10d *= 10ULL;
        uint64_t min_val = pow10d / 10ULL;
        if (min_val < 2ULL) min_val = 2ULL;
        uint64_t limit = pow10d - 1ULL;

        char *is_composite = (char *)calloc(limit + 1, 1);
        if (!is_composite) abort();
        for (uint64_t p = 2; p * p <= limit; ++p) {
            if (!is_composite[p]) {
                for (uint64_t m = p * p; m <= limit; m += p)
                    is_composite[m] = 1;
            }
        }

        size_t pr_cnt = 0;
        for (uint64_t i = min_val; i <= limit; ++i)
            if (!is_composite[i]) ++pr_cnt;

        uint64_t *primes = (uint64_t *)malloc(pr_cnt * sizeof(uint64_t));
        if (!primes) abort();
        size_t idx = 0;
        for (uint64_t i = min_val; i <= limit; ++i)
            if (!is_composite[i]) primes[idx++] = i;

        size_t prod_cnt = pr_cnt * (pr_cnt + 1ULL) / 2ULL;
        seq_t *products = mem_new(seq_t, prod_cnt);
        if (!products) abort();
        size_t pidx = 0;
        for (size_t i = 0; i < pr_cnt; ++i) {
            for (size_t j = i; j < pr_cnt; ++j) {
                products[pidx++] = (seq_t)primes[i] * (seq_t)primes[j];
            }
        }

        mem_qsort(products, prod_cnt, sizeof(seq_t), A078972_cmp_seq_t);

        if (cache_cap < cache_size + prod_cnt) {
            size_t new_cap = (cache_cap == 0) ? (prod_cnt * 2) : (cache_cap * 2);
            if (new_cap < cache_size + prod_cnt) new_cap = cache_size + prod_cnt;
            seq_t *tmp = mem_resize(seq_t, cache, new_cap);
            if (!tmp) abort();
            cache = tmp;
            cache_cap = new_cap;
        }
        mem_copy(cache + cache_size, products, prod_cnt * sizeof(seq_t));
        cache_size += prod_cnt;

        mem_free(products);
        free(primes);
        free(is_composite);
    }

    return cache[n - 1];
}

static seq_t rev_digits_local(seq_t v)
{
    seq_t r = 0;
    while (v > 0) {
        r = r * 10 + v % 10;
        v /= 10;
    }
    return r;
}

static bool is_pal_local(seq_t v)
{
    return rev_digits_local(v) == v;
}

static bool product_of_two_palindromes(seq_t r)
{
    for (seq_t d = 2; d * d <= r; ++d) {
        if (r % d == 0 && is_pal_local(d) && is_pal_local(r / d))
            return true;
    }
    return false;
}

seq_t a(idx_t n)
{
    static seq_t *res = NULL;
    static size_t res_size = 0;
    static size_t res_cap = 0;
    static idx_t k = 0;

    if (n < 1) return (seq_t)0;

    while (res_size < (size_t)n) {
        ++k;
        seq_t v = A078972_a(k);
        seq_t r = rev_digits_local(v);
        if (r >= 4 && product_of_two_palindromes(r)) {
            if (res_size == res_cap) {
                size_t nc = res_cap ? res_cap * 2 : 64;
                seq_t *tmp = mem_resize(seq_t, res, nc);
                if (!tmp) abort();
                res = tmp;
                res_cap = nc;
            }
            res[res_size++] = v;
        }
    }
    return res[n - 1];
}
