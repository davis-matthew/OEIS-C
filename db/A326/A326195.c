/*
 * A326195  Number of iterations of x -> A009195(x) needed to reach 1 when
 *          starting from x = n, where A009195(x) = gcd(x, phi(x)).
 * https://oeis.org/A326195
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 0 (n=1) else 1 + a(gcd(n,phi(n)))
 * Range:     u8 n <= 255, u16 n <= 65535, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-20)
 * Helpers:   gcd, totient
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* Uses the provided gcd and phi helpers. */

#include <stdint.h>
#include "../utils/gcd.h"
#include "../utils/totient.h"

seq_t a(idx_t n)
{
    if (n == 1)
        return 0;

    seq_t steps = 0;
    seq_t cur = (seq_t)n;

    while (cur != 1)
    {
        seq_t phi_val = totient((idx_t)cur);
        cur = gcd(cur, phi_val);
        ++steps;
    }

    return steps;
}
