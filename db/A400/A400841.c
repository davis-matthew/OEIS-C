/*
 * A400841  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A360121(i) = A360121(j), for all i, j >= 1, where A360121 is
 *          Dirichlet convolution of A342001 with A342002.
 * https://oeis.org/A400841
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = restricted growth sequence transform of A360121, where
 *            A360121(n) = Sum_{d|n} A342001(n/d) * A342002(d); computed by
 *            scanning k = 1..n and assigning each new A360121 value the next
 *            unused class id
 * Range:     u8 n <= 365, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

static uint64_t A400841_d1(uint64_t n)
{
    if (n <= 1) return 0;
    uint64_t pr[64];
    uint64_t ex[64];
    size_t f = 0;
    uint64_t t = n;
    for (uint64_t p = 2; p <= t / p; ++p) {
        if (t % p == 0) {
            uint64_t e = 0;
            while (t % p == 0) { t /= p; ++e; }
            if (f < 64) { pr[f] = p; ex[f] = e; ++f; }
        }
    }
    if (t > 1 && f < 64) { pr[f] = t; ex[f] = 1; ++f; }
    uint64_t rad = 1;
    for (size_t i = 0; i < f; ++i) rad *= pr[i];
    uint64_t res = 0;
    for (size_t i = 0; i < f; ++i)
        res += ex[i] * (rad / pr[i]);
    return res;
}

static const unsigned A400841_primes[] = {
    2u, 3u, 5u, 7u, 11u, 13u, 17u, 19u, 23u, 29u,
    31u, 37u, 41u, 43u, 47u, 53u, 59u, 61u, 67u, 71u,
    73u, 79u, 83u, 89u, 97u, 101u, 103u, 107u, 109u, 113u
};

static uint64_t A400841_d2(uint64_t n)
{
    if (n == 0) return 0;
    uint64_t tmp = n;
    uint64_t rad = 1;
    unsigned digits[64] = {0};
    size_t idx = 0;
    while (tmp > 0) {
        if (idx >= 30) break;
        unsigned p = A400841_primes[idx];
        unsigned d = (unsigned)(tmp % p);
        digits[idx] = d;
        tmp /= p;
        if (d > 0) rad *= (uint64_t)p;
        ++idx;
    }
    uint64_t res = 0;
    for (size_t j = 0; j < idx; ++j) {
        if (digits[j] == 0) continue;
        res += (rad / (uint64_t)A400841_primes[j]) * (uint64_t)digits[j];
    }
    return res;
}

static uint64_t A400841_conv(uint64_t n)
{
    uint64_t total = 0;
    for (uint64_t d = 1; d <= n / d; ++d) {
        if (n % d != 0) continue;
        uint64_t e = n / d;
        total += A400841_d1(e) * A400841_d2(d);
        if (e != d)
            total += A400841_d1(d) * A400841_d2(e);
    }
    return total;
}

static uint64_t *A400841_vals = NULL;  /* sorted distinct A360121 values */
static uint64_t *A400841_ids = NULL;   /* class id of each sorted value */
static uint64_t *A400841_res = NULL;   /* res[k] = a(k) */
static size_t A400841_cap = 0;
static size_t A400841_cnt = 0;
static size_t A400841_done = 0;

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    size_t nn = (size_t)n;
    if (nn >= A400841_cap) {
        size_t nc = A400841_cap ? A400841_cap : 1024;
        while (nc <= nn) nc *= 2;
        uint64_t *nv = (uint64_t *)realloc(A400841_vals, nc * sizeof(uint64_t));
        if (!nv) return (seq_t)0;
        A400841_vals = nv;
        uint64_t *ni = (uint64_t *)realloc(A400841_ids, nc * sizeof(uint64_t));
        if (!ni) return (seq_t)0;
        A400841_ids = ni;
        uint64_t *nr = (uint64_t *)realloc(A400841_res, nc * sizeof(uint64_t));
        if (!nr) return (seq_t)0;
        A400841_res = nr;
        A400841_cap = nc;
    }
    while (A400841_done < nn) {
        size_t k = A400841_done + 1;
        uint64_t v = A400841_conv((uint64_t)k);
        size_t lo = 0, hi = A400841_cnt;
        while (lo < hi) {
            size_t mid = lo + (hi - lo) / 2;
            if (A400841_vals[mid] < v) lo = mid + 1; else hi = mid;
        }
        uint64_t id;
        if (lo < A400841_cnt && A400841_vals[lo] == v) {
            id = A400841_ids[lo];
        } else {
            id = (uint64_t)A400841_cnt + 1;
            for (size_t i = A400841_cnt; i > lo; --i) {
                A400841_vals[i] = A400841_vals[i - 1];
                A400841_ids[i] = A400841_ids[i - 1];
            }
            A400841_vals[lo] = v;
            A400841_ids[lo] = id;
            ++A400841_cnt;
        }
        A400841_res[k] = id;
        A400841_done = k;
    }
    return (seq_t)A400841_res[nn];
}
