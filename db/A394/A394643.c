/*
 * A394643  Total number of cells under all symmetric Dyck paths of semilength
 *          n in the first quadrant of the square grid.
 * https://oeis.org/A394643
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = (A057571(n) + A001405(n)*n^2)/2, with A001405(n) =
 *            binomial(n, floor(n/2)); a(0)=0, a(1)=1
 * Range:     u8 n <= 5, u16 n <= 11, u32 n <= 25, u64 n <= 56, u128 n <= 92,
 *            big any n
 * Validated: full, pass, 3306 terms through n = 3305 (2026-11-26)
 * Helpers:   gcd_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"
#include "../utils/gcd_u64.h"

enum { A057571_SEQ_T_SIZE = sizeof(seq_t) };

static seq_t A057571_a(idx_t n)
{
    static seq_t *cache = NULL;
    static idx_t  cache_cap = 0;
    static idx_t  cache_max = 0;

    if (!cache)
    {
        cache_cap = 8;
        cache = mem_new(seq_t, cache_cap);
        cache[0] = (seq_t)0;
        cache[1] = (seq_t)1;
        cache[2] = (seq_t)6;
        cache[3] = (seq_t)19;
        cache_max = 3;
    }

    if (n >= cache_cap)
    {
        idx_t new_cap = cache_cap;
        while (new_cap <= n) new_cap <<= 1;
        cache = mem_resize(seq_t, cache, new_cap);
        cache_cap = new_cap;
    }

    if (n <= cache_max) return cache[n];

    for (idx_t i = cache_max + 1; i <= n; ++i)
    {
        if (i < 4)
            continue;

        seq_t result;
#ifdef __SIZEOF_INT128__
        if (A057571_SEQ_T_SIZE <= 8)
        {
            typedef unsigned __int128 u128;
            u128 ii  = (u128)i;
            u128 c1  = 8*ii*ii*ii - 48*ii*ii + 52*ii + 27;
            u128 c2  = 2*ii - 1;
            u128 c3  = 4*ii*ii*ii - 24*ii*ii + 29*ii + 18;
            u128 c4  = 2*ii - 3;
            u128 c5  = 2*ii*ii - 8*ii - 1;
            u128 c6  = ii - 3;
            u128 c7  = 4*ii*ii*ii - 16*ii*ii + 11*ii + 4;
            u128 denom_coef = 4*ii*ii*ii - 28*ii*ii + 55*ii - 27;
            u128 denom = (ii + 1) * denom_coef;

            u128 term1 = 2 * c1 * (u128)cache[i-1];
            u128 term2 = 4 * c2 * c3 * (u128)cache[i-2];
            u128 term3 = 16 * c4 * c5 * (u128)cache[i-3];
            u128 term4 = 16 * c6 * c7 * (u128)cache[i-4];

            u128 sum34 = term3 + term4;
            u128 numer = term1 + term2;
            numer -= sum34;

            result = (seq_t)(numer / denom);
        }
        else
#endif
        {
            seq_t ii   = (seq_t)i;
            seq_t c1   = 8*ii*ii*ii - 48*ii*ii + 52*ii + 27;
            seq_t c2   = 2*ii - 1;
            seq_t c3   = 4*ii*ii*ii - 24*ii*ii + 29*ii + 18;
            seq_t c4   = 2*ii - 3;
            seq_t c5   = 2*ii*ii - 8*ii - 1;
            seq_t c6   = ii - 3;
            seq_t c7   = 4*ii*ii*ii - 16*ii*ii + 11*ii + 4;
            seq_t denom_coef = 4*ii*ii*ii - 28*ii*ii + 55*ii - 27;
            seq_t denom = (ii + 1) * denom_coef;

            seq_t term1 = 2 * c1 * cache[i-1];
            seq_t term2 = 4 * c2 * c3 * cache[i-2];
            seq_t term3 = 16 * c4 * c5 * cache[i-3];
            seq_t term4 = 16 * c6 * c7 * cache[i-4];

            seq_t sum34 = term3 + term4;
            seq_t numer = term1 + term2;
            numer -= sum34;

            result = numer / denom;
        }

        cache[i] = result;
    }

    cache_max = n;
    return cache[n];
}

static seq_t A001405_a(idx_t n)
{
    idx_t k = n / 2;
    idx_t base = n - k;
    seq_t result = 1;
    idx_t i;

    for (i = 1; i <= k; i++) {
        uint64_t num = (uint64_t)(base + i);
        uint64_t den = (uint64_t)i;
        uint64_t g = gcd_u64(num, den);
        num /= g;
        den /= g;
        result = (result / (seq_t)den) * (seq_t)num;
    }

    return result;
}

seq_t a(idx_t n)
{
    seq_t A = A057571_a(n);
    seq_t C = A001405_a(n);
    seq_t N = (seq_t)n;
    seq_t h;      /* floor(B/2), B = C*n^2 */
    seq_t bbit;   /* B mod 2 */

    if ((n & 1) == 0) {
        h = C * (N / 2) * N;
        bbit = 0;
    } else if ((C & 1) == 0) {
        h = (C / 2) * N * N;
        bbit = 0;
    } else {
        h = C * ((N * N - 1) / 2) + (C - 1) / 2;
        bbit = 1;
    }

    seq_t carry = (A & 1) & bbit;
    return (A >> 1) + h + carry;
}
