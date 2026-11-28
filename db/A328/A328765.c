/*
 * A328765  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => f(i) = f(j), where f(n) = A328763(n), except for odd numbers >
 *          1, f(n) = 0.
 * https://oeis.org/A328765
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth filter of f(n), where f(n) = A328763(n)
 *            for n = 0, 1 and even n, and f(n) = 0 for odd n > 1; A328763(n) =
 *            A328613(A276086(n)).  f is evaluated exactly (bignum), the first-occurrence
 *            ids are kept in a hash table across calls, so a(0..n) costs O(n)
 * Range:     u8 n <= 2229, u16 n <= 32768, u32 n <= 32768, u64 n <= 32768,
 *            u128 n <= 32768, big any n
 * Validated: full, pass, 32769 terms through n = 32768 (2026-11-26)
 * Helpers:   bignum, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/bignum.h"
#include "../utils/next_prime.h"

static uint32_t *A328765_rg = NULL;      /* a(m) for m < done */
static idx_t A328765_done = 0, A328765_rgcap = 0;
static bn *A328765_hk = NULL;            /* hash table of f values -> id */
static uint32_t *A328765_hv = NULL;      /* id (0 = empty slot) */
static uint64_t A328765_hcap = 0, A328765_hcnt = 0;

static uint64_t A328765_hash(const bn *x)
{
    uint64_t h = 1469598103934665603ULL ^ (uint64_t)x->n;
    for (int i = 0; i < x->n; i++) { h ^= x->d[i]; h *= 1099511628211ULL; }
    return h ^ (h >> 29);
}

static int A328765_eq(const bn *x, const bn *y)
{
    return x->n == y->n && (x->n == 0 || memcmp(x->d, y->d, sizeof(uint32_t) * (size_t)x->n) == 0);
}

static uint32_t A328765_lookup(const bn *x, int insert);

static void A328765_rehash(void)
{
    uint64_t oc = A328765_hcap;
    bn *ok = A328765_hk;
    uint32_t *ov = A328765_hv;
    A328765_hcap = oc ? 2 * oc : 1024;
    A328765_hk = (bn *)calloc((size_t)A328765_hcap, sizeof(bn));
    A328765_hv = (uint32_t *)calloc((size_t)A328765_hcap, sizeof(uint32_t));
    if (!A328765_hk || !A328765_hv) abort();
    for (uint64_t i = 0; i < oc; i++) {
        if (!ov[i]) continue;
        uint64_t m = A328765_hcap - 1, j = A328765_hash(&ok[i]) & m;
        while (A328765_hv[j]) j = (j + 1) & m;
        A328765_hk[j] = ok[i]; A328765_hv[j] = ov[i];
    }
    free(ok); free(ov);
}

/* id of x; a new id (count + 1) if absent */
static uint32_t A328765_lookup(const bn *x, int insert)
{
    if (2 * (A328765_hcnt + 1) > A328765_hcap) A328765_rehash();
    uint64_t m = A328765_hcap - 1, j = A328765_hash(x) & m;
    while (A328765_hv[j]) {
        if (A328765_eq(&A328765_hk[j], x)) return A328765_hv[j];
        j = (j + 1) & m;
    }
    if (!insert) return 0;
    bn c = {0};
    bn_copy(&c, x);
    A328765_hk[j] = c;
    A328765_hv[j] = (uint32_t)++A328765_hcnt;
    return A328765_hv[j];
}

/* f(m) as a bignum: 0 for odd m > 1, else A328613(A276086(m)) */
static void A328765_f(bn *res, idx_t m)
{
    if (m > 1 && (m & 1)) { res->n = 0; return; }
    bn x = {0};
    bn_set_u64(&x, 1);
    idx_t r = m;
    uint64_t q = 2;
    while (r > 0) {
        idx_t d = r % q;
        r /= q;
        for (idx_t i = 0; i < d; ++i) bn_mul_u32(&x, (uint32_t)q);
        q = next_prime(q);
    }
    bn_set_u64(res, 1);
    uint64_t p = 2;
    while (!bn_is_zero(&x)) {
        bn t = {0};
        bn_copy(&t, &x);
        while (bn_mod_u32(&t, (uint32_t)p) == 0) { bn_divmod_u32(&t, (uint32_t)p); bn_mul_u32(res, (uint32_t)p); }
        bn_free(&t);
        bn_divmod_u32(&x, (uint32_t)p);
        p = next_prime(p);
    }
    bn_mul_u32(res, (uint32_t)p);
    bn_free(&x);
}

seq_t a(idx_t n)
{
    if (n >= A328765_done) {
        if (n >= A328765_rgcap) {
            idx_t nc = A328765_rgcap ? A328765_rgcap : 1024;
            while (nc <= n) nc *= 2;
            A328765_rg = (uint32_t *)realloc(A328765_rg, sizeof(uint32_t) * (size_t)nc);
            if (!A328765_rg) abort();
            A328765_rgcap = nc;
        }
        bn v = {0};
        for (idx_t m = A328765_done; m <= n; m++) {
            A328765_f(&v, m);
            A328765_rg[m] = A328765_lookup(&v, 1);
        }
        bn_free(&v);
        A328765_done = n + 1;
    }
    return (seq_t)A328765_rg[n];
}
