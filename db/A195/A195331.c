/*
 * A195331  A080670 applied to A195330(n).
 * https://oeis.org/A195331
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   search: for k = 2, 3, ... compute A080670(k) (concatenate the
 *            prime factors of k in increasing order, each followed by its
 *            exponent when > 1); keep it when A080670(k) < k; a(n) is the
 *            n-th value kept
 * Range:     u8 n <= 10, u16 n <= 1371, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stddef.h>

static uint64_t *A195331_res = 0;
static size_t A195331_cnt = 0;
static size_t A195331_cap = 0;
static uint64_t A195331_limit = 0;

static void A195331_push(uint64_t v)
{
    if (A195331_cnt == A195331_cap) {
        size_t nc = A195331_cap ? A195331_cap * 2 : 1024;
        uint64_t *p = (uint64_t *)realloc(A195331_res, nc * sizeof(uint64_t));
        if (!p) abort();
        A195331_res = p;
        A195331_cap = nc;
    }
    A195331_res[A195331_cnt++] = v;
}

static unsigned __int128 A195331_concat(unsigned __int128 res, uint64_t num)
{
    uint64_t t = num;
    do { res *= 10; t /= 10; } while (t);
    return res + num;
}

static void A195331_extend(uint64_t newlimit)
{
    uint32_t *spf = (uint32_t *)calloc((size_t)newlimit + 1, sizeof(uint32_t));
    if (!spf) abort();
    for (uint64_t i = 2; i <= newlimit; ++i) {
        if (spf[i] == 0) {
            for (uint64_t j = i; j <= newlimit; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    A195331_cnt = 0;
    for (uint64_t k = 2; k <= newlimit; ++k) {
        unsigned __int128 res = 0;
        uint64_t m = k;
        bool big = false;
        while (m > 1) {
            uint64_t p = spf[m];
            uint64_t e = 0;
            while (m % p == 0) { m /= p; ++e; }
            res = A195331_concat(res, p);
            if (e > 1)
                res = A195331_concat(res, e);
            if (res >= (unsigned __int128)k) { big = true; break; }
        }
        if (!big && res < (unsigned __int128)k)
            A195331_push((uint64_t)res);
    }
    free(spf);
    A195331_limit = newlimit;
}

seq_t a(idx_t n)
{
    if (A195331_limit == 0)
        A195331_extend((uint64_t)1 << 16);
    while ((uint64_t)A195331_cnt < (uint64_t)n)
        A195331_extend(A195331_limit * 2);
    return (seq_t)A195331_res[n - 1];
}
