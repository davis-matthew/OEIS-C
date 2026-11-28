/*
 * A336155  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A007814(1+i) = A007814(1+j) and A335915(i) = A335915(j), for
 *          all i, j >= 1.
 * https://oeis.org/A336155
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of the pair
 *            [A007814(1+n), A335915(n)], computed by a sieve-like scan over
 *            1..n. A335915(n) is compared exactly through its prime
 *            factorization: it is completely multiplicative with f(2) = 1 and
 *            f(p) = A000265(p-1)*A000265(p+1), so all its prime factors...
 * Range:     u8 n <= 516, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#define A336155_MAXF 1024

typedef struct {
    uint64_t q[A336155_MAXF];
    uint64_t e[A336155_MAXF];
    size_t cnt;
} A336155_fac_t;

static void A336155_addq(A336155_fac_t *F, uint64_t q, uint64_t e)
{
    size_t j;
    for (j = 0; j < F->cnt; j++) {
        if (F->q[j] == q) { F->e[j] += e; return; }
    }
    if (F->cnt < A336155_MAXF) {
        F->q[F->cnt] = q;
        F->e[F->cnt] = e;
        F->cnt++;
    }
}

/* Add the prime factorization of odd_part(x)^e to F. */
static void A336155_addf(A336155_fac_t *F, uint64_t x, uint64_t e)
{
    uint64_t p;
    if (x == 0) return;
    while ((x & 1) == 0) x >>= 1;
    for (p = 3; p <= x / p; p += 2) {
        if (x % p == 0) {
            uint64_t k = 0;
            while (x % p == 0) { x /= p; k++; }
            A336155_addq(F, p, k * e);
        }
    }
    if (x > 1) A336155_addq(F, x, e);
}

/* Build the key [ctz(i+1), q1, e1, q2, e2, ...] into buf; return its length. */
static size_t A336155_key(uint64_t i, uint64_t *buf, A336155_fac_t *F)
{
    uint64_t m = i, p, t;
    uint64_t v = 0;
    size_t j, k, len;

    t = i + 1;
    while (t != 0 && (t & 1) == 0) { v++; t >>= 1; }

    F->cnt = 0;
    for (p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) { m /= p; e++; }
            if (p != 2) {
                A336155_addf(F, p - 1, e);
                A336155_addf(F, p + 1, e);
            }
        }
    }
    if (m > 1 && m != 2) {
        A336155_addf(F, m - 1, 1);
        A336155_addf(F, m + 1, 1);
    }
    /* insertion sort by prime */
    for (j = 1; j < F->cnt; j++) {
        uint64_t q = F->q[j], e = F->e[j];
        k = j;
        while (k > 0 && F->q[k - 1] > q) {
            F->q[k] = F->q[k - 1];
            F->e[k] = F->e[k - 1];
            k--;
        }
        F->q[k] = q;
        F->e[k] = e;
    }
    buf[0] = v;
    len = 1;
    for (j = 0; j < F->cnt; j++) {
        buf[len++] = F->q[j];
        buf[len++] = F->e[j];
    }
    return len;
}

static uint64_t A336155_hash(const uint64_t *k, size_t len)
{
    uint64_t h = 1469598103934665603ULL;
    size_t j;
    for (j = 0; j < len; j++) {
        uint64_t x = k[j];
        int b;
        for (b = 0; b < 8; b++) {
            h ^= (x & 0xFF);
            h *= 1099511628211ULL;
            x >>= 8;
        }
    }
    h ^= (uint64_t)len;
    h *= 1099511628211ULL;
    return h;
}

static size_t A336155_limit = 0;
static uint64_t *A336155_res = NULL;

static void A336155_build(size_t limit)
{
    size_t tsize = 1, i, ncls = 0;
    size_t *table;
    uint64_t *pool = NULL;
    size_t pool_len = 0, pool_cap = 0;
    size_t *cls_off, *cls_len;
    uint64_t *res;
    uint64_t buf[2 * A336155_MAXF + 2];
    A336155_fac_t *F = (A336155_fac_t *)malloc(sizeof(A336155_fac_t));

    while (tsize < 2 * limit + 2) tsize <<= 1;
    table = (size_t *)calloc(tsize, sizeof(size_t));
    cls_off = (size_t *)malloc((limit + 1) * sizeof(size_t));
    cls_len = (size_t *)malloc((limit + 1) * sizeof(size_t));
    res = (uint64_t *)malloc((limit + 1) * sizeof(uint64_t));
    pool_cap = 16 * (limit + 1);
    pool = (uint64_t *)malloc(pool_cap * sizeof(uint64_t));

    for (i = 1; i <= limit; i++) {
        size_t len = A336155_key((uint64_t)i, buf, F);
        size_t h = (size_t)(A336155_hash(buf, len) & (uint64_t)(tsize - 1));
        size_t found = 0;
        while (table[h] != 0) {
            size_t c = table[h] - 1;
            if (cls_len[c] == len &&
                memcmp(pool + cls_off[c], buf, len * sizeof(uint64_t)) == 0) {
                found = c + 1;
                break;
            }
            h = (h + 1) & (tsize - 1);
        }
        if (found == 0) {
            size_t c = ncls++;
            if (pool_len + len > pool_cap) {
                while (pool_len + len > pool_cap) pool_cap *= 2;
                pool = (uint64_t *)realloc(pool, pool_cap * sizeof(uint64_t));
            }
            memcpy(pool + pool_len, buf, len * sizeof(uint64_t));
            cls_off[c] = pool_len;
            cls_len[c] = len;
            pool_len += len;
            table[h] = c + 1;
            found = c + 1;
        }
        res[i] = (uint64_t)found;
    }

    free(table);
    free(pool);
    free(cls_off);
    free(cls_len);
    free(F);
    if (A336155_res) free(A336155_res);
    A336155_res = res;
    A336155_limit = limit;
}

seq_t a(idx_t n)
{
    if ((size_t)n > A336155_limit) {
        size_t lim = A336155_limit ? A336155_limit : 1024;
        while (lim < (size_t)n) lim *= 2;
        A336155_build(lim);
    }
    return (seq_t)A336155_res[(size_t)n];
}
