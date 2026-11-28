/*
 * A168483  Terms of A123239 which are primes in Z(sqrt(5)).
 * https://oeis.org/A168483
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th term p of A123239 (primes not dividing 3^k - 2 for
 *            any k) with p == 2 or 3 (mod 5), i.e. p inert in
 *            Z[(1+sqrt(5))/2]; computed by search
 * Range:     u8 n <= 12, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "../utils/mem.h"

static uint64_t A168483_modpow(uint64_t base, uint64_t exp, uint64_t mod)
{
    uint64_t result = 1 % mod;
    uint64_t b = base % mod;
    while (exp) {
        if (exp & 1)
            result = (uint64_t)((unsigned __int128)result * b % mod);
        b = (uint64_t)((unsigned __int128)b * b % mod);
        exp >>= 1;
    }
    return result;
}

struct A168483_pair {
    uint64_t v;
    uint64_t j;
};

static int A168483_cmp_pair(const void *p1, const void *p2)
{
    const struct A168483_pair *x = (const struct A168483_pair *)p1;
    const struct A168483_pair *y = (const struct A168483_pair *)p2;
    if (x->v < y->v) return -1;
    if (x->v > y->v) return 1;
    return 0;
}

static bool A168483_has_k(uint64_t p)
{
    if (p == 2 || p == 3)
        return false;

    uint64_t m = 0;
    while ((m + 1) * (m + 1) <= p - 1)
        ++m;
    ++m;

    static struct A168483_pair tbl[4096];
    uint64_t val = 1;
    tbl[0].v = 1;
    tbl[0].j = 0;
    for (uint64_t j = 1; j < m; ++j) {
        val = (uint64_t)((unsigned __int128)val * 3 % p);
        tbl[j].v = val;
        tbl[j].j = j;
    }
    qsort(tbl, (size_t)m, sizeof(struct A168483_pair), A168483_cmp_pair);

    uint64_t factor = A168483_modpow(3, (p - 1) - m, p);
    uint64_t cur = 2 % p;
    for (uint64_t i = 0; i < m; ++i) {
        int64_t lo = 0, hi = (int64_t)m - 1;
        while (lo <= hi) {
            int64_t mid = (lo + hi) >> 1;
            if (tbl[mid].v == cur)
                return true;
            if (tbl[mid].v < cur)
                lo = mid + 1;
            else
                hi = mid - 1;
        }
        cur = (uint64_t)((unsigned __int128)cur * factor % p);
    }
    return false;
}

static uint64_t *A168483_primes = NULL;
static size_t A168483_primes_len = 0, A168483_primes_cap = 0;
static uint64_t A168483_next_cand = 5;

static void A168483_add_prime(uint64_t p)
{
    if (A168483_primes_len == A168483_primes_cap) {
        size_t nc = A168483_primes_cap ? A168483_primes_cap * 2 : 16;
        uint64_t *tmp = (uint64_t *)realloc(A168483_primes, nc * sizeof(uint64_t));
        if (!tmp) exit(1);
        A168483_primes = tmp;
        A168483_primes_cap = nc;
    }
    A168483_primes[A168483_primes_len++] = p;
}

static bool A168483_isprime_trial(uint64_t n)
{
    for (size_t i = 0; i < A168483_primes_len; ++i) {
        uint64_t q = A168483_primes[i];
        if (q * q > n)
            break;
        if (n % q == 0)
            return false;
    }
    return true;
}

static uint64_t A168483_next_prime(void)
{
    if (A168483_primes_len == 0) { A168483_add_prime(2); return 2; }
    if (A168483_primes_len == 1) { A168483_add_prime(3); return 3; }
    while (true) {
        uint64_t c = A168483_next_cand;
        A168483_next_cand += 2;
        if (A168483_isprime_trial(c)) {
            A168483_add_prime(c);
            return c;
        }
    }
}

/* memoized list of A123239 terms (as uint64) that are inert in Z[phi] */
static uint64_t *A168483_res = NULL;
static size_t A168483_res_len = 0, A168483_res_cap = 0;

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    while (A168483_res_len < (size_t)n) {
        uint64_t p = A168483_next_prime();
        if (A168483_has_k(p))
            continue;
        uint64_t r = p % 5;
        if (r != 2 && r != 3)
            continue;
        if (A168483_res_len == A168483_res_cap) {
            size_t nc = A168483_res_cap ? A168483_res_cap * 2 : 16;
            uint64_t *tmp = (uint64_t *)realloc(A168483_res, nc * sizeof(uint64_t));
            if (!tmp) exit(1);
            A168483_res = tmp;
            A168483_res_cap = nc;
        }
        A168483_res[A168483_res_len++] = p;
    }
    return (seq_t)A168483_res[n - 1];
}
