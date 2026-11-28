/*
 * A357983  Second MTF-transform of the primes (A000040). Replace prime(k)
 *          with prime(A064988(k)) in the prime factorization of n.
 * https://oeis.org/A357983
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, mult
 * Formula:   a(n) = Product_{prime(k)^e || n} prime(A064988(k))^e, where
 *            A064988 is multiplicative with A064988(p^e) = prime(p)^e
 * Range:     u8 n <= 44, u16 n <= 1322, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *t357983_pr = NULL;
static size_t t357983_cnt = 0;
static uint64_t t357983_lim = 0;

/* ensure the table has at least `need` primes and covers values up to `minv` */
static void t357983_ensure(uint64_t need, uint64_t minv)
{
    while (t357983_cnt < need || t357983_lim < minv) {
        uint64_t lim = t357983_lim < 1024 ? 1024 : t357983_lim * 2;
        unsigned char *comp = (unsigned char *)calloc((size_t)lim + 1, 1);
        uint64_t i, j;
        size_t c = 0, cap = 0;
        uint64_t *p;
        if (!comp) return;
        for (i = 2; i * i <= lim; i++)
            if (!comp[i])
                for (j = i * i; j <= lim; j += i) comp[j] = 1;
        for (i = 2; i <= lim; i++)
            if (!comp[i]) cap++;
        p = (uint64_t *)malloc(cap * sizeof(uint64_t));
        if (!p) { free(comp); return; }
        for (i = 2; i <= lim; i++)
            if (!comp[i]) p[c++] = i;
        free(comp);
        free(t357983_pr);
        t357983_pr = p;
        t357983_cnt = c;
        t357983_lim = lim;
    }
}

/* index of prime p in the table (1-based) */
static uint64_t t357983_index(uint64_t p)
{
    size_t lo = 0, hi = t357983_cnt;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (t357983_pr[mid] < p) lo = mid + 1; else hi = mid;
    }
    return (uint64_t)lo + 1;
}

/* A064988(k) as uint64 */
static uint64_t t357983_A064988(uint64_t k)
{
    uint64_t res = 1, d;
    for (d = 2; d * d <= k; d++) {
        if (k % d == 0) {
            uint64_t pq;
            t357983_ensure(d, 0);
            pq = t357983_pr[d - 1];
            while (k % d == 0) { k /= d; res *= pq; }
        }
    }
    if (k > 1) {
        t357983_ensure(k, 0);
        res *= t357983_pr[k - 1];
    }
    return res;
}

seq_t a(idx_t n)
{
    seq_t result = (seq_t)1;
    uint64_t m = (uint64_t)n, d;
    if (n < 1) return (seq_t)0;
    for (d = 2; d <= m; d++) {
        uint64_t e = 0;
        if (d * d > m) d = m; /* remaining m is prime */
        if (m % d != 0) continue;
        while (m % d == 0) { m /= d; e++; }
        {
            uint64_t k, mm, q;
            seq_t pv;
            t357983_ensure(0, d);
            k = t357983_index(d);
            mm = t357983_A064988(k);
            t357983_ensure(mm, 0);
            q = t357983_pr[mm - 1];
            pv = (seq_t)q;
            while (e--) result *= pv;
        }
    }
    return result;
}
