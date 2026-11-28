/*
 * A386410  Smallest k for which A385541(k) = n.
 * https://oeis.org/A386410
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = min{k : A385541(k) = n}, found by a segmented sieve
 *            search. Odd k have A385541(k)=1. For even k, A385541(k) = [k ==
 *            2 mod 4] + #{unitary divisors d of k with 2-part(k) | d and
 *            d^(d-1) == 1 (mod k/d)}
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 11, u64 n <= 11, u128 n <= 11,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 11 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static uint32_t *A386410_pr = 0;
static size_t A386410_pc = 0;
static uint64_t A386410_lim = 0;

static void A386410_ensure(uint64_t need)
{
    if (A386410_lim >= need) return;
    uint64_t L = need * 2 + 100;
    unsigned char *s = (unsigned char *)calloc((size_t)L + 1, 1);
    if (A386410_pr) free(A386410_pr);
    A386410_pr = (uint32_t *)malloc(sizeof(uint32_t) * ((size_t)L / 2 + 10));
    A386410_pc = 0;
    for (uint64_t i = 2; i <= L; i++)
    {
        if (!s[i])
        {
            A386410_pr[A386410_pc++] = (uint32_t)i;
            for (uint64_t j = i * i; j <= L; j += i) s[j] = 1;
        }
    }
    free(s);
    A386410_lim = L;
}

static uint64_t A386410_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    if (m <= 0xFFFFFFFFull)
    {
        while (e)
        {
            if (e & 1) r = r * b % m;
            b = b * b % m;
            e >>= 1;
        }
    }
    else
    {
        while (e)
        {
            if (e & 1) r = (uint64_t)((unsigned __int128)r * b % m);
            b = (uint64_t)((unsigned __int128)b * b % m);
            e >>= 1;
        }
    }
    return r;
}

/* true iff A385541(k) == n, for even k; ps = small prime factors (ps[0]=2),
   cof = remaining prime cofactor or 1 */
static bool A386410_is(uint64_t k, const uint32_t *ps, int np, uint64_t cof,
                       uint64_t n)
{
    uint64_t odd[24];
    int to = 0;
    uint64_t two = k & (~k + 1);
    for (int i = 0; i < np; i++)
    {
        uint64_t p = ps[i];
        if (p == 2) continue;
        uint64_t pw = p, r = k / p;
        while (r % p == 0) { r /= p; pw *= p; }
        odd[to++] = pw;
    }
    if (cof > 1) odd[to++] = cof;
    uint64_t total = (uint64_t)1 << to;
    uint64_t extra = (k % 4 == 2) ? 1 : 0;
    if (n < extra) return false;
    uint64_t need = n - extra;
    if (need > total) return false;
    uint64_t allowfail = total - need;
    uint64_t succ = 0, fail = 0;
    for (uint64_t mask = 0; mask < total; mask++)
    {
        uint64_t d = two;
        for (int i = 0; i < to; i++)
            if (mask >> i & 1) d *= odd[i];
        uint64_t m = k / d;
        if (m == 1 || A386410_powmod(d, d - 1, m) == 1)
        {
            if (++succ > need) return false;
        }
        else
        {
            if (++fail > allowfail) return false;
        }
    }
    return succ == need;
}

#define A386410_SLOTS 16

seq_t a(idx_t n)
{
    if (n == 1) return (seq_t)1;
    const uint64_t B = (uint64_t)1 << 16;
    uint64_t *rem = (uint64_t *)malloc(sizeof(uint64_t) * B);
    unsigned char *om = (unsigned char *)malloc(B);
    uint32_t *fac = (uint32_t *)malloc(sizeof(uint32_t) * B * A386410_SLOTS);
    uint64_t lo = 2;
    for (;;)
    {
        uint64_t hi = lo + B;
        uint64_t sq = 1;
        while (sq * sq <= hi) sq++;
        A386410_ensure(sq + 1);
        for (uint64_t i = 0; i < B; i++) { rem[i] = lo + i; om[i] = 0; }
        for (size_t pi = 0; pi < A386410_pc; pi++)
        {
            uint64_t p = A386410_pr[pi];
            if (p * p >= hi) break;
            uint64_t s = (lo + p - 1) / p * p;
            if (p == 2)
            {
                for (uint64_t x = s; x < hi; x += 2)
                {
                    uint64_t i = x - lo;
                    fac[i * A386410_SLOTS + om[i]] = 2;
                    om[i]++;
                    rem[i] >>= 1;
                    while ((rem[i] & 1) == 0) rem[i] >>= 1;
                }
                continue;
            }
            /* only even k matter */
            if (s % 2) s += p;
            for (uint64_t x = s; x < hi; x += 2 * p)
            {
                uint64_t i = x - lo;
                fac[i * A386410_SLOTS + om[i]] = (uint32_t)p;
                om[i]++;
                do { rem[i] /= p; } while (rem[i] % p == 0);
            }
        }
        for (uint64_t i = (lo % 2); i < B; i += 2)
        {
            uint64_t k = lo + i;
            unsigned w = om[i] + (rem[i] > 1 ? 1 : 0);
            uint64_t bound = ((uint64_t)1 << (w - 1)) + (k % 4 == 2 ? 1 : 0);
            if (bound < (uint64_t)n) continue;
            if (A386410_is(k, fac + i * A386410_SLOTS, om[i], rem[i], (uint64_t)n))
            {
                free(rem);
                free(om);
                free(fac);
                return (seq_t)k;
            }
        }
        lo = hi;
    }
}
