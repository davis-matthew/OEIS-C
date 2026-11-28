/*
 * A396933  Decimal expansion of the sum of the reciprocals of A202689.
 * https://oeis.org/A396933
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, cons
 * Formula:   a(n) = n-th decimal digit of Sum_{k>=0} 1/A202689(k) =
 *            hypergeom([], [1/2, 2], 1) = 2.11486...; term ratio t(k)/t(k-1)
 *            = 2/(k*(2k-1)*(k+1)), t(0) = 1, summed in base-10^9 fixed point
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t
a(idx_t n)
{
    const uint64_t BASE = 1000000000ULL;
    size_t frac_digits = (size_t)(n - 1);
    size_t L = 1 + (frac_digits + 24) / 9 + 1;
    uint32_t *sum = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *t = (uint32_t *)calloc(L, sizeof(uint32_t));
    t[0] = 1;
    sum[0] = 1;
    for (uint64_t k = 1;; ++k)
    {
        /* multiply by 2 */
        uint64_t carry = 0;
        for (size_t i = L; i-- > 0;)
        {
            uint64_t cur = (uint64_t)t[i] * 2 + carry;
            t[i] = (uint32_t)(cur % BASE);
            carry = cur / BASE;
        }
        uint64_t divs[3];
        divs[0] = k;
        divs[1] = 2 * k - 1;
        divs[2] = k + 1;
        for (int j = 0; j < 3; ++j)
        {
            uint64_t d = divs[j], rem = 0;
            for (size_t i = 0; i < L; ++i)
            {
                uint64_t cur = rem * BASE + t[i];
                t[i] = (uint32_t)(cur / d);
                rem = cur % d;
            }
        }
        int nonzero = 0;
        carry = 0;
        for (size_t i = L; i-- > 0;)
        {
            if (t[i]) nonzero = 1;
            uint64_t cur = (uint64_t)sum[i] + t[i] + carry;
            sum[i] = (uint32_t)(cur % BASE);
            carry = cur / BASE;
        }
        if (!nonzero) break;
    }
    int digit;
    if (n == 1)
    {
        digit = (int)sum[0];
    }
    else
    {
        size_t p = (size_t)(n - 1);
        size_t limb = 1 + (p - 1) / 9;
        int pos = (int)((p - 1) % 9);
        uint64_t v = sum[limb];
        for (int i = 0; i < 8 - pos; ++i) v /= 10;
        digit = (int)(v % 10);
    }
    free(sum);
    free(t);
    return (seq_t)digit;
}
