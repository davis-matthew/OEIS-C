/*
 * A033854  Numbers k such that j(k)*ud(k)=phi(k), j(n) = A033831, ud(n) =
 *          number of unitary divisors of n (A034444).
 * https://oeis.org/A033854
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  more, nonn
 * Formula:   a(n) = n-th k such that A033831(k)*A034444(k) = phi(k); found by
 *            direct search over k
 * Range:     u8 n <= 11, u16 n <= 14, u32 n <= 14, u64 n <= 14, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 14 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

static uint64_t A033854_j(uint64_t n)
{
    uint64_t count = 0, i;
    for (i = 1; i <= n / i; ++i)
    {
        if (n % i == 0)
        {
            uint64_t d1 = i, d2 = n / i;
            if (d1 >= 3 && d2 + 2 <= d1)
                ++count;
            if (d2 != d1 && d2 >= 3 && d1 + 2 <= d2)
                ++count;
        }
    }
    return count;
}

static void A033854_phi_ud(uint64_t n, uint64_t *phi, uint64_t *ud)
{
    uint64_t ph = n, u = 1, p;
    for (p = 2; p * p <= n; ++p)
    {
        if (n % p == 0)
        {
            while (n % p == 0)
                n /= p;
            ph = ph / p * (p - 1);
            u *= 2;
        }
    }
    if (n > 1)
    {
        ph = ph / n * (n - 1);
        u *= 2;
    }
    *phi = ph;
    *ud = u;
}

seq_t a(idx_t n)
{
    uint64_t k = 0;
    uint64_t found = 0;
    uint64_t target = (uint64_t)n;
    while (found < target)
    {
        uint64_t ph, ud;
        ++k;
        A033854_phi_ud(k, &ph, &ud);
        if (A033854_j(k) * ud == ph)
            ++found;
    }
    return (seq_t)k;
}
