/*
 * A373248  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => gcd(i,A181819(i)) = gcd(j,A181819(j)) and gcd(i,A276086(i)) =
 *          gcd(j,A276086(j)), for all i, j >= 1, where A181819 is the prime
 *          shadow of n, and A276086 is the primorial base exp-function.
 * https://oeis.org/A373248
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of the pairs
 *            [A324198(n), A373246(n)]: a(n) = 1 + index of first occurrence
 *            (in order of appearance) of the pair; computed by scanning 1..n
 *            with memoization
 * Range:     u8 n <= 6467, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/factor_u64.h"

static uint64_t RG_kth_prime(uint64_t k)
{
    uint64_t c = 1, cnt = 0;
    while (cnt < k) {
        c++;
        bool ok = true;
        for (uint64_t d = 2; d * d <= c; ++d)
            if (c % d == 0) { ok = false; break; }
        if (ok) cnt++;
    }
    return c;
}

/* A324198(m) = gcd(m, A276086(m)) */
static uint64_t RG_g1(uint64_t m)
{
    static const uint64_t sp[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    uint64_t prim[16];
    int maxk = 0;
    prim[0] = 1;
    for (int k = 1; k < 16; ++k) {
        if (prim[k-1] > UINT64_MAX / sp[k-1]) break;
        prim[k] = prim[k-1] * sp[k-1];
        if (prim[k] > m) break;
        maxk = k;
    }
    uint64_t res = 1;
    for (int k = 0; k <= maxk; ++k) {
        uint64_t d = (m / prim[k]) % sp[k];
        if (d == 0) continue;
        uint64_t p = sp[k];
        uint64_t t = m, e = 0;
        while (t % p == 0 && e < d) { t /= p; e++; }
        for (uint64_t i = 0; i < e; ++i) res *= p;
    }
    return res;
}

/* A373246(m) = gcd(m, A181819(m)) */
static uint64_t RG_g2(uint64_t n)
{
    uint64_t pr[64], ex[64];
    size_t cnt = 0;
    uint64_t result = 1;
    if (n <= 1) return result;
    factor_u64(n, pr, ex, &cnt);
    for (size_t i = 0; i < cnt; ++i) {
        bool seen = false;
        for (size_t j = 0; j < i; ++j)
            if (ex[j] == ex[i]) { seen = true; break; }
        if (seen) continue;
        uint64_t c = 0;
        for (size_t j = 0; j < cnt; ++j)
            if (ex[j] == ex[i]) c++;
        uint64_t q = RG_kth_prime(ex[i]);
        for (size_t j = 0; j < cnt; ++j) {
            if (pr[j] == q) {
                uint64_t m = ex[j] < c ? ex[j] : c;
                for (uint64_t t = 0; t < m; ++t) result *= q;
                break;
            }
        }
    }
    return result;
}

seq_t a(idx_t n)
{
    static uint64_t *ids = NULL;
    static uint64_t *pa = NULL, *pb = NULL;
    static size_t cnt = 0, cap = 0, dcnt = 0, dcap = 0;

    if (n == 0) return (seq_t)0;
    if ((size_t)n > cap) {
        size_t nc = cap ? cap : 1024;
        while (nc < (size_t)n) nc *= 2;
        ids = (uint64_t *)realloc(ids, (nc + 1) * sizeof(uint64_t));
        if (!ids) abort();
        cap = nc;
    }
    while (cnt < (size_t)n) {
        uint64_t m = (uint64_t)cnt + 1;
        uint64_t x = RG_g1(m), y = RG_g2(m);
        size_t f = dcnt;
        for (size_t i = 0; i < dcnt; ++i)
            if (pa[i] == x && pb[i] == y) { f = i; break; }
        if (f == dcnt) {
            if (dcnt == dcap) {
                dcap = dcap ? dcap * 2 : 1024;
                pa = (uint64_t *)realloc(pa, dcap * sizeof(uint64_t));
                pb = (uint64_t *)realloc(pb, dcap * sizeof(uint64_t));
                if (!pa || !pb) abort();
            }
            pa[dcnt] = x; pb[dcnt] = y; dcnt++;
        }
        ids[m] = (uint64_t)f + 1;
        cnt++;
    }
    return (seq_t)ids[n];
}
