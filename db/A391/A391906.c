/*
 * A391906  Numerators of the convergents given by treating A390946 as
 *          continued fraction coefficients after the leading 0.
 * https://oeis.org/A391906
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = c(n)*a(n-1) + a(n-2), a(0) = 0, a(-1) = 1 (so a(1) = 1,
 *            a(2) = 2), where c = A390946 (partial quotients of [0; c(1),
 *            c(2), ...])
 * Range:     u8 n <= 8, u16 n <= 14, u32 n <= 25, u64 n <= 48, u128 n <= 92,
 *            big any n
 * Validated: full, pass, 1999 terms through n = 1999 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A391906_cache = NULL;
static size_t A391906_cache_len = 0;
static size_t A391906_cache_cap = 0;

static uint32_t *A391906_primes = NULL;
static size_t A391906_primes_len = 0;
static size_t A391906_primes_cap = 0;

static size_t A391906_next_d = 1;
static size_t A391906_next_i = 0;

static void A391906_add_next_prime(void)
{
    uint32_t candidate = (A391906_primes_len == 0) ? 2U : A391906_primes[A391906_primes_len - 1] + 1U;
    for (;; ++candidate) {
        bool prime = true;
        for (size_t p = 0; p < A391906_primes_len; ++p) {
            uint32_t pr = A391906_primes[p];
            uint64_t pr2 = (uint64_t)pr * (uint64_t)pr;
            if (pr2 > candidate) break;
            if (candidate % pr == 0) {
                prime = false;
                break;
            }
        }
        if (prime) {
            if (A391906_primes_len == A391906_primes_cap) {
                size_t new_cap = A391906_primes_cap ? A391906_primes_cap * 2 : 16;
                uint32_t *tmp = (uint32_t*)realloc(A391906_primes, new_cap * sizeof(uint32_t));
                if (!tmp) abort();
                A391906_primes = tmp;
                A391906_primes_cap = new_cap;
            }
            A391906_primes[A391906_primes_len++] = candidate;
            return;
        }
    }
}

static void A391906_ensure_prime_index(size_t need)
{
    while (A391906_primes_len <= need) A391906_add_next_prime();
}

static void A391906_push_term(uint64_t q)
{
    if (A391906_cache_len >= A391906_cache_cap) {
        size_t new_cap = A391906_cache_cap ? A391906_cache_cap * 2 : 8;
        seq_t *tmp = mem_resize(seq_t, A391906_cache, new_cap);
        if (!tmp) abort();
        A391906_cache = tmp;
        A391906_cache_cap = new_cap;
    }
    A391906_cache[A391906_cache_len++] = (seq_t)q;
}

static seq_t A390946_a(idx_t n)
{
    if (n == 0) return 0;
    if (A391906_cache_len >= (size_t)n) return A391906_cache[n - 1];

    if (A391906_primes_len == 0) {
        A391906_primes_cap = 16;
        A391906_primes = (uint32_t*)malloc(A391906_primes_cap * sizeof(uint32_t));
        if (!A391906_primes) abort();
        A391906_primes[0] = 2U;
        A391906_primes_len = 1;
    }

    while (A391906_cache_len < (size_t)n) {
        A391906_ensure_prime_index(A391906_next_d);
        uint64_t num = A391906_primes[A391906_next_i];
        uint64_t den = A391906_primes[A391906_next_d];
        while (num > 0) {
            uint64_t q = den / num;
            uint64_t r = den % num;
            A391906_push_term(q);
            den = num;
            num = r;
        }
        ++A391906_next_i;
        if (A391906_next_i == A391906_next_d) {
            A391906_next_i = 0;
            ++A391906_next_d;
        }
    }
    return A391906_cache[n - 1];
}

/* P[k] = numerator of k-th convergent, P[0] = 0 */
static seq_t *A391906_P = NULL;
static size_t A391906_P_len = 0;
static size_t A391906_P_cap = 0;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (A391906_P_len == 0) {
        A391906_P_cap = 16;
        A391906_P = mem_new(seq_t, A391906_P_cap);
        if (!A391906_P) abort();
        A391906_P[0] = 0;
        A391906_P_len = 1;
    }
    while (A391906_P_len <= (size_t)n) {
        size_t k = A391906_P_len;
        if (k >= A391906_P_cap) {
            size_t new_cap = A391906_P_cap * 2;
            seq_t *tmp = mem_resize(seq_t, A391906_P, new_cap);
            if (!tmp) abort();
            A391906_P = tmp;
            A391906_P_cap = new_cap;
        }
        seq_t c = A390946_a((idx_t)k);
        seq_t prev2 = (k >= 2) ? A391906_P[k - 2] : (seq_t)1;
        A391906_P[k] = c * A391906_P[k - 1] + prev2;
        A391906_P_len++;
    }
    return A391906_P[n];
}
