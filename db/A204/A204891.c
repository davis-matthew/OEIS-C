/*
 * A204891  Least k such that n divides A204890(k), the k-th difference of two
 *          primes.
 * https://oeis.org/A204891
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that n | A204890(k); found by search: with k
 *            = (j-2)(j-1)/2 + i for pairs 1<=i<j, A204890(k) =
 *            prime(j)-prime(i), so take the least j whose prime(j) shares a
 *            residue mod n with an earlier prime, then the least such i
 * Range:     u8 n <= 46, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

static uint64_t *a204891_pr = NULL;
static size_t a204891_sz = 0, a204891_cap = 0;

static uint64_t a204891_prime(size_t k) /* k-th prime, k>=1 */
{
    if (a204891_sz == 0) {
        a204891_cap = 64;
        a204891_pr = (uint64_t *)malloc(a204891_cap * sizeof(uint64_t));
        if (!a204891_pr) abort();
        a204891_pr[0] = 2;
        a204891_sz = 1;
    }
    while (a204891_sz < k) {
        uint64_t c = a204891_pr[a204891_sz - 1] + (a204891_sz == 1 ? 1 : 2);
        for (;; c += 2) {
            bool ok = true;
            for (size_t i = 0; i < a204891_sz; ++i) {
                uint64_t p = a204891_pr[i];
                if (p * p > c) break;
                if (c % p == 0) { ok = false; break; }
            }
            if (ok) break;
        }
        if (a204891_sz == a204891_cap) {
            a204891_cap *= 2;
            a204891_pr = (uint64_t *)realloc(a204891_pr, a204891_cap * sizeof(uint64_t));
            if (!a204891_pr) abort();
        }
        a204891_pr[a204891_sz++] = c;
    }
    return a204891_pr[k - 1];
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t *first = (idx_t *)calloc((size_t)n, sizeof(idx_t));
    if (!first) abort();
    first[(size_t)(a204891_prime(1) % n)] = 1;
    for (idx_t j = 2; ; ++j) {
        size_t r = (size_t)(a204891_prime((size_t)j) % n);
        if (first[r]) {
            idx_t i = first[r];
            idx_t k = (j - 2) * (j - 1) / 2 + i;
            free(first);
            return (seq_t)k;
        }
        first[r] = j;
    }
}
