/*
 * A348940  a(n) = gcd(n, A326042(n)), where A326042 is multiplicative
 *          function A064989(sigma(A003961(n))).
 * https://oeis.org/A348940
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(n, A326042(n)), A326042 = A064989(sigma(A003961(n)));
 *            computed multiplicatively via prime exponents
 * Range:     u8 n <= 8799, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   factor_u64, is_prime, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/is_prime.h"
#include "../utils/next_prime.h"

static uint64_t A348940_prev_prime(uint64_t n)
{
    uint64_t p = n - 1;
    for (;; --p)
    {
        if (is_prime((idx_t)p)) return p;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;

    uint64_t pr[64];
    uint64_t ex[64];
    uint64_t mex[64];
    size_t cnt = 0;

    factor_u64((uint64_t)n, pr, ex, &cnt);
    for (size_t i = 0; i < cnt; ++i) mex[i] = 0;

    for (size_t i = 0; i < cnt; ++i)
    {
        uint64_t q = next_prime(pr[i]);
        uint64_t s = 1, term = 1;
        for (uint64_t k = 0; k < ex[i]; ++k)
        {
            term *= q;
            s += term;
        }

        uint64_t pr2[64];
        uint64_t ex2[64];
        size_t c2 = 0;
        factor_u64(s, pr2, ex2, &c2);

        for (size_t j = 0; j < c2; ++j)
        {
            if (pr2[j] == 2) continue;
            uint64_t t = A348940_prev_prime(pr2[j]);
            for (size_t m = 0; m < cnt; ++m)
            {
                if (pr[m] == t)
                {
                    mex[m] += ex2[j];
                    break;
                }
            }
        }
    }

    seq_t result = 1;
    for (size_t i = 0; i < cnt; ++i)
    {
        uint64_t e = ex[i] < mex[i] ? ex[i] : mex[i];
        for (uint64_t k = 0; k < e; ++k)
            result *= (seq_t)pr[i];
    }
    return result;
}
