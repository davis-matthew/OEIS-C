/*
 * A243065  Permutation of natural numbers, the odd bisection of A241909
 *          halved; equally, a composition of A064216 and A241909: a(n) =
 *          A241909(A064216(n)).
 * https://oeis.org/A243065
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A241909(A064216(n)); A064216(n) replaces each prime p of
 *            2n-1 by prevprime(p), A241909 maps prime p_i -> 2^i and n =
 *            p_i1*...*p_ik (i1<=...<=ik) ->
 *            2^(i1-1)*3^(i2-i1)*...*p_k^(1+ik-i_{k-1})
 * Range:     u8 n <= 11, u16 n <= 29, u32 n <= 68, u64 n <= 156,
 *            u128 n <= 363, big any n
 * Validated: full, pass, 512 terms through n = 512 (2026-11-26)
 * Helpers:   factor_u64, ipow_idx, prime_pi
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stddef.h>
#include "../utils/factor_u64.h"
#include "../utils/ipow_idx.h"
#include "../utils/prime_pi.h"

static uint32_t A243065_get_prime(idx_t k)
{
    static uint32_t *pr = NULL;
    static size_t sz   = 0;
    static size_t cap  = 0;
    static uint32_t cand = 3;

    if (sz == 0) {
        cap = 8;
        pr = (uint32_t *)realloc(pr, cap * sizeof(uint32_t));
        if (!pr) abort();
        sz = 0;
    }
    while (sz < (size_t)k) {
        if (sz == 0) {
            pr[sz++] = 2;
            continue;
        }
        uint32_t p = cand;
        bool ok = true;
        for (size_t i = 0; i < sz; ++i) {
            uint32_t prime = pr[i];
            if ((uint64_t)prime * prime > (uint64_t)p) break;
            if (p % prime == 0) { ok = false; break; }
        }
        if (!ok) {
            cand += 2;
            continue;
        }
        if (sz == cap) {
            cap <<= 1;
            pr = (uint32_t *)realloc(pr, cap * sizeof(uint32_t));
            if (!pr) abort();
        }
        pr[sz++] = p;
        cand = p + 2;
    }
    return pr[(size_t)k - 1];
}

static int A243065_is_prime(uint64_t x)
{
    if (x < 2) return 0;
    if (x == 2) return 1;
    if ((x & 1) == 0) return 0;
    for (uint64_t d = 3; d <= x / d; d += 2)
        if (x % d == 0) return 0;
    return 1;
}

static uint64_t A243065_prevprime(uint64_t p)
{
    for (uint64_t q = p - 1; q >= 2; --q)
        if (A243065_is_prime(q)) return q;
    return 2;
}

/* A064216(n) as a native integer (value <= 2n-1) */
static uint64_t A243065_A064216(uint64_t n)
{
    uint64_t t = 2ULL * n - 1ULL;
    if (t <= 1ULL) return 1;
    uint64_t pr[64], ex[64];
    size_t cnt;
    factor_u64(t, pr, ex, &cnt);
    uint64_t result = 1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t prev = A243065_prevprime(pr[i]);
        for (uint64_t e = 0; e < ex[i]; ++e) result *= prev;
    }
    return result;
}

static seq_t A243065_A241909(uint64_t n)
{
    if (n == 1) return (seq_t)1;
    if (n == 2) return (seq_t)2;

    uint64_t pr[64], ex[64];
    size_t cnt;
    factor_u64(n, pr, ex, &cnt);

    if (cnt == 1 && ex[0] == 1) {
        idx_t pi = (idx_t)prime_pi(pr[0]);
        return ipow_idx((seq_t)2, pi);
    }

    size_t total = 0;
    for (size_t i = 0; i < cnt; ++i) total += (size_t)ex[i];

    idx_t *indices = (idx_t *)malloc(total * sizeof(idx_t));
    if (!indices) return (seq_t)0;

    size_t pos = 0;
    for (size_t i = 0; i < cnt; ++i) {
        idx_t pi = (idx_t)prime_pi(pr[i]);
        for (uint64_t e = 0; e < ex[i]; ++e) indices[pos++] = pi;
    }

    seq_t result = (seq_t)1;
    for (size_t j = 0; j < total; ++j) {
        uint32_t curr_prime = A243065_get_prime((idx_t)(j + 1));
        idx_t exp;
        if (j == 0) {
            exp = indices[0] - (idx_t)1;
        } else if (j == total - 1) {
            exp = (idx_t)1 + indices[j] - indices[j - 1];
        } else {
            exp = indices[j] - indices[j - 1];
        }
        result = result * ipow_idx((seq_t)curr_prime, exp);
    }
    free(indices);
    return result;
}

seq_t a(idx_t n)
{
    return A243065_A241909(A243065_A064216((uint64_t)n));
}
