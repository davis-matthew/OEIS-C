/*
 * A349676  Iterated Pillai's arithmetical function: a(1) = 2, for n >= 2,
 *          a(n) = A018804(a(n-1)).
 * https://oeis.org/A349676
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 2, a(n) = A018804(a(n-1)); A018804 is multiplicative with
 *            A018804(p^e) = p^(e-1)*((e+1)*p - e), computed by trial-division
 *            factoring
 * Range:     u8 n <= 7, u16 n <= 9, u32 n <= 12, u64 n <= 16, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 21 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A349676_pillai(seq_t x)
{
    if (x == 0) return 0;
    seq_t result = 1;
    const unsigned LIMIT = 200000;
    for (unsigned d = 2; d <= LIMIT; d = (d == 2 ? 3 : d + 2))
    {
        seq_t p = (seq_t)d;
        if (p * p > x) break;
        if (x % p != 0) continue;
        unsigned e = 0;
        seq_t pe1 = 1;
        while (x % p == 0)
        {
            x /= p;
            if (e > 0) pe1 *= p;
            ++e;
        }
        result *= pe1 * (((seq_t)e + 1) * p - (seq_t)e);
    }
    if (x > 1)
    {
        /* remaining cofactor treated as a prime */
        result *= 2 * x - 1;
    }
    return result;
}

seq_t a(idx_t n)
{
    seq_t v = 2;
    for (idx_t i = 2; i <= n; ++i)
    {
        v = A349676_pillai(v);
    }
    return v;
}
