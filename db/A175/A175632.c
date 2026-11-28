/*
 * A175632  Maximal run length of primes of the form A025584(n), A025584(n)+2,
 *          A025584(n)+4, ...
 * https://oeis.org/A175632
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = maximal k such that p, p+2, ..., p+2(k-1) are all prime,
 *            where p = A025584(n) (the n-th prime with p-2 not prime, plus 2
 *            and 3); computed by direct search
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/is_prime.h"

seq_t a(idx_t n)
{
    if (n < 1) return 0;

    idx_t count = 0;
    idx_t p = 2;
    for (;; p = (p == 2) ? 3 : p + 2)
    {
        if (!is_prime(p))
            continue;
        bool ok = (p == 2 || p == 3) ? true : !is_prime(p - 2);
        if (!ok)
            continue;
        count++;
        if (count == n)
        {
            idx_t k = 0;
            idx_t q = p;
            while (is_prime(q))
            {
                k++;
                q += 2;
            }
            return (seq_t)k;
        }
    }
}
