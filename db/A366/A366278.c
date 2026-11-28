/*
 * A366278  Perfect powers k such that A052409(k) is equal to
 *          A052409(A366275(k)).
 * https://oeis.org/A366278
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th perfect power k with A052409(k) =
 *            A052409(A366275(k)); computed by search over perfect powers,
 *            using the exponent vector of A366275(k) = p(r)*Product
 *            p(i)^(b_i-b_{i-1}-1)
 * Range:     u8 n <= 1, u16 n <= 14, u32 n <= 408, u64 n <= 408,
 *            u128 n <= 408, big any n
 * Validated: full, pass, 408 terms through n = 408 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A366278_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

/* A052409 for k >= 2: gcd of prime exponents */
static uint64_t A366278_g(uint64_t x)
{
    uint64_t g = 0, cnt = 0;
    while ((x & 1ULL) == 0) { ++cnt; x >>= 1; }
    if (cnt) g = cnt;
    for (uint64_t p = 3; p <= x / p; p += 2) {
        cnt = 0;
        while (x % p == 0) { ++cnt; x /= p; }
        if (cnt) g = g ? A366278_gcd(g, cnt) : cnt;
    }
    if (x > 1) g = g ? A366278_gcd(g, 1ULL) : 1ULL;
    return g;
}

/* gcd of exponents of A366275(k), k >= 1 */
static uint64_t A366278_g2(uint64_t k)
{
    unsigned tz = 0;
    while (((k >> tz) & 1ULL) == 0ULL) ++tz;
    uint64_t m = k >> tz, rev = 0;
    while (m) { rev = (rev << 1) | (m & 1ULL); m >>= 1; }
    rev <<= tz;
    if (rev == 0) return 0;
    uint64_t g = 0;
    unsigned prev = 0, bitpos = 1, lastE = 0;
    while (rev) {
        if (rev & 1ULL) {
            lastE = bitpos - prev - 1;
            if (lastE) g = g ? A366278_gcd(g, lastE) : lastE;
            prev = bitpos;
        }
        ++bitpos;
        rev >>= 1;
    }
    /* extra factor p(r): its exponent is lastE + 1 instead of lastE */
    /* recompute properly: gcd of all exponents with last one incremented */
    {
        uint64_t t = k >> tz, r2 = 0;
        while (t) { r2 = (r2 << 1) | (t & 1ULL); t >>= 1; }
        r2 <<= tz;
        uint64_t gg = 0;
        unsigned pv = 0, bp = 1;
        uint64_t cur = r2;
        unsigned cntBits = 0;
        uint64_t tmp = r2;
        while (tmp) { if (tmp & 1ULL) ++cntBits; tmp >>= 1; }
        unsigned seen = 0;
        while (cur) {
            if (cur & 1ULL) {
                ++seen;
                uint64_t e = bp - pv - 1;
                if (seen == cntBits) e += 1;
                if (e) gg = gg ? A366278_gcd(gg, e) : e;
                pv = bp;
            }
            ++bp;
            cur >>= 1;
        }
        return gg;
    }
}

static int A366278_cmp(const void *a, const void *b)
{
    uint64_t x = *(const uint64_t *)a, y = *(const uint64_t *)b;
    return (x > y) - (x < y);
}

seq_t a(idx_t n)
{
    uint64_t L = 1ULL << 20;
    for (;;) {
        size_t cap = 1024, cnt = 0;
        uint64_t *v = (uint64_t *)malloc(cap * sizeof(uint64_t));
        for (unsigned e = 2; e < 63; ++e) {
            for (uint64_t b = 2;; ++b) {
                uint64_t p = 1;
                bool ok = true;
                for (unsigned i = 0; i < e; ++i) {
                    if (p > L / b) { ok = false; break; }
                    p *= b;
                }
                if (!ok) break;
                if (cnt == cap) {
                    cap *= 2;
                    v = (uint64_t *)realloc(v, cap * sizeof(uint64_t));
                }
                v[cnt++] = p;
            }
        }
        qsort(v, cnt, sizeof(uint64_t), A366278_cmp);
        uint64_t found = 0;
        uint64_t last = 0;
        bool have = false;
        uint64_t res = 0;
        for (size_t i = 0; i < cnt; ++i) {
            if (v[i] == last) continue;
            last = v[i];
            uint64_t k = v[i];
            uint64_t g2 = A366278_g2(k);
            if (g2 < 2) continue;
            if (A366278_g(k) == g2) {
                ++found;
                if (found == (uint64_t)n) { res = k; have = true; break; }
            }
        }
        free(v);
        if (have) return (seq_t)res;
        if (L >= (1ULL << 62)) return (seq_t)0;
        L <<= 1;
    }
}
