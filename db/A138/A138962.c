/*
 * A138962  a(1) = 1, a(n) = the smallest prime divisor of A138793(n).
 * https://oeis.org/A138962
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A020639(A138793(n)), a(1) = 1; computed by searching the
 *            primes in increasing order (segmented sieve) for the first one
 *            that divides A138793(n), which is reduced modulo p in base 10^9
 * Range:     u8 n <= 9, u16 n <= 33, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big n <= 60
 * Validated: full, timeout, 309 terms through n = 309 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

#define A138962_BASE_LIM 140000u
#define A138962_SEG (1u << 17)
#define A138962_MAXP 18000000000ULL

static uint32_t A138962_bp[14000];
static size_t A138962_nbp = 0;
static unsigned char A138962_mark[A138962_SEG];
static uint64_t A138962_cand[A138962_SEG];

static void A138962_init(void)
{
    if (A138962_nbp) return;
    unsigned char *c = (unsigned char *)calloc(A138962_BASE_LIM + 1, 1);
    for (uint32_t i = 3; i <= A138962_BASE_LIM; i += 2)
    {
        if (!c[i])
        {
            A138962_bp[A138962_nbp++] = i;
            if ((uint64_t)i * i <= A138962_BASE_LIM)
                for (uint32_t j = i * i; j <= A138962_BASE_LIM; j += 2 * i) c[j] = 1;
        }
    }
    free(c);
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    A138962_init();

    /* digits of A138793(n), most significant first */
    size_t D = 0;
    for (idx_t k = n; k > 0; --k)
        for (idx_t t = k; t > 0; t /= 10) D++;
    size_t pad = (9 - D % 9) % 9;
    size_t tot = D + pad;
    unsigned char *dg = (unsigned char *)calloc(tot, 1);
    size_t pos = pad;
    for (idx_t k = n; k > 0; --k)
        for (idx_t t = k; t > 0; t /= 10) dg[pos++] = (unsigned char)(t % 10);
    size_t nch = tot / 9;
    uint64_t *cv = (uint64_t *)malloc(sizeof(uint64_t) * nch);
    for (size_t c = 0; c < nch; c++)
    {
        uint64_t v = 0;
        for (size_t i = c * 9; i < c * 9 + 9; i++) v = v * 10 + dg[i];
        cv[c] = v;
    }
    bool small = (D <= 19);
    uint64_t Ns = 0;
    if (small)
        for (size_t i = 0; i < tot; i++) Ns = Ns * 10 + dg[i];
    free(dg);

    if (cv[nch - 1] % 2 == 0) { free(cv); return (seq_t)2; }

    uint64_t lo = 3;
    uint64_t found = 0;
    bool done = false;
    while (!done && lo <= A138962_MAXP)
    {
        uint64_t hi = lo + 2ULL * A138962_SEG;
        memset(A138962_mark, 0, A138962_SEG);
        for (size_t b = 0; b < A138962_nbp; b++)
        {
            uint64_t q = A138962_bp[b];
            if (q * q >= hi) break;
            uint64_t s = q * q;
            if (s < lo)
            {
                s = ((lo + q - 1) / q) * q;
                if ((s & 1) == 0) s += q;
            }
            for (uint64_t j = s; j < hi; j += 2 * q)
                A138962_mark[(j - lo) >> 1] = 1;
        }
        size_t cnt = 0;
        bool stopsmall = false;
        for (size_t i = 0; i < A138962_SEG; i++)
        {
            if (A138962_mark[i]) continue;
            uint64_t p = lo + 2ULL * i;
            if (small && p > Ns / p) { stopsmall = true; break; }
            A138962_cand[cnt++] = p;
        }
        size_t k = 0;
        for (; k + 1 < cnt; k += 2)
        {
            uint64_t p1 = A138962_cand[k], p2 = A138962_cand[k + 1];
            uint64_t r1 = 0, r2 = 0;
            for (size_t c = 0; c < nch; c++)
            {
                r1 = (r1 * 1000000000ULL + cv[c]) % p1;
                r2 = (r2 * 1000000000ULL + cv[c]) % p2;
            }
            if (r1 == 0) { found = p1; done = true; break; }
            if (r2 == 0) { found = p2; done = true; break; }
        }
        if (!done && k < cnt)
        {
            uint64_t p1 = A138962_cand[k];
            uint64_t r1 = 0;
            for (size_t c = 0; c < nch; c++)
                r1 = (r1 * 1000000000ULL + cv[c]) % p1;
            if (r1 == 0) { found = p1; done = true; }
        }
        if (!done && stopsmall) { found = Ns; done = true; }
        lo = hi;
    }
    free(cv);
    return (seq_t)found;
}
