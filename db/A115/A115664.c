/*
 * A115664  Brilliant numbers (A078972) whose digit reversal is a prime
 *          number.
 * https://oeis.org/A115664
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th term of A078972 (brilliant numbers) whose digit
 *            reversal is prime; computed by sieve and search, grouped by
 *            factor digit length
 * Range:     u8 n <= 2, u16 n <= 42, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 42 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static int a115664_cmp(const void *p1, const void *p2)
{
    uint64_t x = *(const uint64_t *)p1, y = *(const uint64_t *)p2;
    return (x < y) ? -1 : (x > y) ? 1 : 0;
}

static uint64_t a115664_mulmod(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)(((unsigned __int128)a * b) % m);
}

static uint64_t a115664_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1;
    b %= m;
    while (e) {
        if (e & 1) r = a115664_mulmod(r, b, m);
        b = a115664_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

static int a115664_isprime(uint64_t n)
{
    static const uint64_t bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    if (n < 2) return 0;
    for (int i = 0; i < 12; ++i) {
        if (n == bases[i]) return 1;
        if (n % bases[i] == 0) return 0;
    }
    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    for (int i = 0; i < 12; ++i) {
        uint64_t x = a115664_powmod(bases[i], d, n);
        if (x == 1 || x == n - 1) continue;
        int comp = 1;
        for (int r = 1; r < s; ++r) {
            x = a115664_mulmod(x, x, n);
            if (x == n - 1) { comp = 0; break; }
        }
        if (comp) return 0;
    }
    return 1;
}

static uint64_t a115664_rev(uint64_t v)
{
    uint64_t r = 0;
    while (v) { r = r * 10 + v % 10; v /= 10; }
    return r;
}

seq_t a(idx_t n)
{
    static uint64_t *cache = NULL;
    static size_t cache_size = 0, cache_cap = 0;
    static int cur_d = 0;

    if (n < 1) return (seq_t)0;

    while (cache_size < (size_t)n) {
        ++cur_d;
        if (cur_d > 9) abort();
        uint64_t pw = 1;
        for (int i = 0; i < cur_d; ++i) pw *= 10ULL;
        uint64_t lo = pw / 10ULL;
        if (lo < 2) lo = 2;
        uint64_t hi = pw - 1;

        char *comp = (char *)calloc((size_t)hi + 1, 1);
        if (!comp) abort();
        for (uint64_t p = 2; p * p <= hi; ++p)
            if (!comp[p])
                for (uint64_t m = p * p; m <= hi; m += p) comp[m] = 1;

        size_t cnt = 0;
        for (uint64_t i = lo; i <= hi; ++i) if (!comp[i]) ++cnt;
        uint64_t *pr = (uint64_t *)malloc((cnt ? cnt : 1) * sizeof(uint64_t));
        if (!pr) abort();
        size_t k = 0;
        for (uint64_t i = lo; i <= hi; ++i) if (!comp[i]) pr[k++] = i;
        free(comp);

        size_t tcap = 1024, tn = 0;
        uint64_t *tmp = (uint64_t *)malloc(tcap * sizeof(uint64_t));
        if (!tmp) abort();
        for (size_t i = 0; i < cnt; ++i) {
            for (size_t j = i; j < cnt; ++j) {
                uint64_t v = pr[i] * pr[j];
                if (a115664_isprime(a115664_rev(v))) {
                    if (tn == tcap) {
                        tcap *= 2;
                        tmp = (uint64_t *)realloc(tmp, tcap * sizeof(uint64_t));
                        if (!tmp) abort();
                    }
                    tmp[tn++] = v;
                }
            }
        }
        free(pr);
        qsort(tmp, tn, sizeof(uint64_t), a115664_cmp);

        if (cache_cap < cache_size + tn) {
            size_t nc = (cache_size + tn) * 2 + 16;
            cache = (uint64_t *)realloc(cache, nc * sizeof(uint64_t));
            if (!cache) abort();
            cache_cap = nc;
        }
        for (size_t i = 0; i < tn; ++i) cache[cache_size + i] = tmp[i];
        cache_size += tn;
        free(tmp);
    }
    return (seq_t)cache[(size_t)(n - 1)];
}
