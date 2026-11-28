/*
 * A132423  a(m) is the smallest positive integer such that A132422(m,n) =
 *          A132422(m,n+a(m)) for all n > some value.
 * https://oeis.org/A132423
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(m) = eventual period of x(1)=1, x(k+1) = m-th positive integer
 *            coprime to x(k) (A132422 row m); found by Brent cycle detection
 * Range:     u8 n <= 83, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/gcd.h"

static seq_t A132423_next(seq_t cur, idx_t m)
{
    seq_t x = 1;
    idx_t cnt = 0;
    for (;;) {
        if (gcd(cur, x) == 1) {
            ++cnt;
            if (cnt == m) return x;
        }
        ++x;
    }
}

seq_t a(idx_t n)
{
    seq_t tortoise = 1;
    seq_t hare = A132423_next(tortoise, n);
    idx_t power = 1, lam = 1;
    while (tortoise != hare) {
        if (power == lam) {
            tortoise = hare;
            power *= 2;
            lam = 0;
        }
        hare = A132423_next(hare, n);
        ++lam;
    }
    return (seq_t)lam;
}
