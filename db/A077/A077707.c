/*
 * A077707  a(n) = A077706(n+1)/A077706(n).
 * https://oeis.org/A077707
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = A077706(n+1)/A077706(n), where A077706(1) = 7 and
 *            A077706(n) is the smallest multiple k*A077706(n-1), k >= 2, not
 *            ending in 0, whose digit multiset contains that of A077706(n-1).
 *            Computed by searching multiples k, with the terms held as
 *            base-1000 limb arrays so nothing overflows seq_t
 * Range:     u8 n <= 3, u16 n <= 15, u32 n <= 34, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 34 terms through n = 34 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

/* packed digit counts: digits 0..4 in lo, 5..9 in hi, 12 bits per field */
static uint64_t A077707_tlo[1000], A077707_thi[1000];
static bool A077707_tinit = false;

static void A077707_init_tables(void)
{
    for (int v = 0; v < 1000; ++v) {
        int ds[3];
        ds[0] = v % 10; ds[1] = (v / 10) % 10; ds[2] = v / 100;
        uint64_t lo = 0, hi = 0;
        for (int j = 0; j < 3; ++j) {
            int d = ds[j];
            if (d < 5) lo += (uint64_t)1 << (12 * d);
            else hi += (uint64_t)1 << (12 * (d - 5));
        }
        A077707_tlo[v] = lo;
        A077707_thi[v] = hi;
    }
    A077707_tinit = true;
}

static uint32_t *A077707_cur = NULL;   /* current A077706 term, base-1000 limbs, little-endian */
static size_t A077707_curlen = 0;
static uint64_t *A077707_rat = NULL;   /* computed ratios */
static idx_t A077707_nrat = 0;
static idx_t A077707_ratcap = 0;

static int A077707_pad(uint32_t top)
{
    return top < 10 ? 2 : (top < 100 ? 1 : 0);
}

static void A077707_step(void)
{
    const uint32_t *p = A077707_cur;
    size_t plen = A077707_curlen;
    uint64_t Hlo = 0, Hhi = 0;
    for (int i = 0; i < 5; ++i) {
        Hlo |= (uint64_t)2048 << (12 * i);
        Hhi |= (uint64_t)2048 << (12 * i);
    }
    uint64_t reqlo = 0, reqhi = 0;
    for (size_t i = 0; i < plen; ++i) {
        reqlo += A077707_tlo[p[i]];
        reqhi += A077707_thi[p[i]];
    }
    reqlo -= (uint64_t)A077707_pad(p[plen - 1]);

    size_t cap = plen + 8;
    uint32_t *c = (uint32_t *)calloc(cap, sizeof(uint32_t));
    for (size_t i = 0; i < plen; ++i) c[i] = p[i];
    size_t clen = plen;
    uint64_t k = 1;
    for (;;) {
        ++k;
        uint32_t carry = 0;
        size_t i = 0;
        for (; i < plen; ++i) {
            uint32_t s = c[i] + p[i] + carry;
            if (s >= 1000) { s -= 1000; carry = 1; } else carry = 0;
            c[i] = s;
        }
        while (carry) {
            if (i >= cap) {
                size_t nc = cap * 2;
                uint32_t *t = (uint32_t *)calloc(nc, sizeof(uint32_t));
                for (size_t j = 0; j < cap; ++j) t[j] = c[j];
                free(c);
                c = t;
                cap = nc;
            }
            uint32_t s = c[i] + carry;
            if (s >= 1000) { s -= 1000; carry = 1; } else carry = 0;
            c[i] = s;
            ++i;
        }
        if (i > clen) clen = i;
        if (c[0] % 10 == 0) continue;
        uint64_t lo = 0, hi = 0;
        for (size_t j = 0; j < clen; ++j) {
            lo += A077707_tlo[c[j]];
            hi += A077707_thi[c[j]];
        }
        uint64_t rlo = reqlo + (uint64_t)A077707_pad(c[clen - 1]);
        if (((lo + Hlo - rlo) & Hlo) == Hlo && ((hi + Hhi - reqhi) & Hhi) == Hhi)
            break;
    }

    if (A077707_nrat >= A077707_ratcap) {
        idx_t nc = A077707_ratcap ? A077707_ratcap * 2 : 32;
        uint64_t *r = (uint64_t *)malloc((size_t)nc * sizeof(uint64_t));
        for (idx_t j = 0; j < A077707_nrat; ++j) r[j] = A077707_rat[j];
        free(A077707_rat);
        A077707_rat = r;
        A077707_ratcap = nc;
    }
    A077707_rat[A077707_nrat++] = k;
    free(A077707_cur);
    A077707_cur = c;
    A077707_curlen = clen;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (!A077707_tinit) A077707_init_tables();
    if (A077707_cur == NULL) {
        A077707_cur = (uint32_t *)calloc(1, sizeof(uint32_t));
        A077707_cur[0] = 7;
        A077707_curlen = 1;
    }
    while (A077707_nrat < n) A077707_step();
    return (seq_t)A077707_rat[n - 1];
}
