/*
 * A400155  Numbers k that are multiples of A342002(k), where A342002(k) =
 *          A342001(A276086(k)).
 * https://oeis.org/A400155
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 0 with A342002(k) | k (k = 0 included), found
 *            by scanning k in increasing order. Write k = L + 30030*H, where
 *            L holds the primorial-base digits for the primes 2..13 and H
 *            holds the digits for the primes 17, 19, ... Then A342002(k) =
 *            rad(H)*A342002(L) + rad(L)*v(H), where v(H) = r...
 * Range:     u8 n <= 25, u16 n <= 118, u32 n <= 1025, u64 n <= 1025,
 *            u128 n <= 1025, big any n
 * Validated: full, pass, 1025 terms through n = 1025 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

#define LOWP 30030u   /* 2*3*5*7*11*13 */

static const unsigned a400155_hp[] = {
    17u, 19u, 23u, 29u, 31u, 37u, 41u, 43u, 47u, 53u, 59u, 61u, 67u, 71u,
    73u, 79u, 83u, 89u, 97u, 101u, 103u, 107u, 109u, 113u
};

static uint32_t *a400155_vL = NULL;
static uint32_t *a400155_rL = NULL;

static void a400155_build_low(void)
{
    static const unsigned lp[6] = {2u, 3u, 5u, 7u, 11u, 13u};
    a400155_vL = (uint32_t *)malloc(LOWP * sizeof(uint32_t));
    a400155_rL = (uint32_t *)malloc(LOWP * sizeof(uint32_t));
    if (!a400155_vL || !a400155_rL) abort();
    for (uint32_t L = 0; L < LOWP; ++L) {
        unsigned d[6];
        uint32_t t = L, rad = 1;
        for (int i = 0; i < 6; ++i) {
            d[i] = t % lp[i];
            t /= lp[i];
            if (d[i]) rad *= lp[i];
        }
        uint32_t v = 0;
        for (int i = 0; i < 6; ++i)
            if (d[i]) v += (rad / lp[i]) * d[i];
        a400155_vL[L] = v;
        a400155_rL[L] = rad;
    }
}

seq_t a(idx_t n)
{
    static uint64_t *terms = NULL;
    static size_t sz = 0, cap = 0;
    static uint64_t nextH = 0;

    if (n < 1) return (seq_t)0;
    if (!a400155_vL) a400155_build_low();
    if (sz == 0) {
        cap = 1024;
        terms = (uint64_t *)malloc(cap * sizeof(uint64_t));
        if (!terms) abort();
        terms[sz++] = 0;   /* a(1) = 0 */
    }

    while (sz < (size_t)n) {
        uint64_t H = nextH++;
        /* digits of H in mixed radix 17, 19, 23, ... */
        unsigned d[24];
        unsigned cnt = 0;
        uint64_t t = H, radH = 1;
        while (t > 0 && cnt < 24) {
            unsigned p = a400155_hp[cnt];
            d[cnt] = (unsigned)(t % p);
            t /= p;
            if (d[cnt]) radH *= p;
            ++cnt;
        }
        uint64_t vH = 0;
        for (unsigned i = 0; i < cnt; ++i)
            if (d[i]) vH += (radH / a400155_hp[i]) * d[i];

        uint64_t base = H * (uint64_t)LOWP;
        for (uint32_t L = 0; L < LOWP; ++L) {
            uint64_t k = base + L;
            uint64_t v = radH * (uint64_t)a400155_vL[L]
                       + (uint64_t)a400155_rL[L] * vH;
            if (v == 0 || v > k) continue;
            if (k % v == 0) {
                if (sz == cap) {
                    cap *= 2;
                    terms = (uint64_t *)realloc(terms, cap * sizeof(uint64_t));
                    if (!terms) abort();
                }
                terms[sz++] = k;
            }
        }
    }
    return (seq_t)terms[(size_t)n - 1];
}
