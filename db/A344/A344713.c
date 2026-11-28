/*
 * A344713  a(n) is the number of iterations needed for n to reach 0 under the
 *          mapping x -> A055212(x).
 * https://oeis.org/A344713
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = a(A055212(n)) + 1 for n > 0, with a(0) = 0, where
 *            A055212(n) = tau(n) - omega(n) - 1; computed by iterating until
 *            reaching 0
 * Range:     u8 n <= 110, u16 n <= 110, u32 n <= 110, u64 n <= 110,
 *            u128 n <= 110, big any n
 * Validated: partial, pass, 110 terms through n = 110 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A344713_comp_divs(idx_t n)
{
    idx_t tau = 1, om = 0;
    idx_t tmp = n;
    idx_t p;
    for (p = 2; p * p <= tmp; p++) {
        if (tmp % p == 0) {
            idx_t e = 0;
            om++;
            while (tmp % p == 0) {
                tmp /= p;
                e++;
            }
            tau *= (e + 1);
        }
    }
    if (tmp > 1) {
        om++;
        tau *= 2;
    }
    return tau - om - 1;
}

seq_t a(idx_t n)
{
    idx_t x = n;
    unsigned long long cnt = 0;
    while (x > 0) {
        x = A344713_comp_divs(x);
        cnt++;
    }
    return (seq_t)cnt;
}
