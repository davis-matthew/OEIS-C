/*
 * A176187  Least period of sequence {f^(m)(n)},m=1,2,3,..., where f^(m) is
 *          the m-th iteration of A002326 (f^(1)=f), after possibly dropping
 *          some finite number of iterations.
 * https://oeis.org/A176187
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least period of the eventually periodic orbit of n under
 *            f = A002326 (f(x) = multiplicative order of 2 mod 2x+1);
 *            computed by Brent cycle detection
 * Range:     u8 n <= 68, u16 n <= 76, u32 n <= 76, u64 n <= 76, u128 n <= 76,
 *            big any n
 * Validated: partial, pass, 77 terms through n = 76 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A176187_f(seq_t x) {
    seq_t p = x * 2 + 1;
    if (p == 1) return 1;
    seq_t power = 2 % p;
    seq_t m = 1;
    while (power != 1) {
        power = (power * 2) % p;
        m++;
    }
    return m;
}

seq_t a(idx_t n) {
    seq_t x0 = (seq_t)n;
    seq_t tortoise = x0;
    seq_t hare = A176187_f(x0);
    seq_t power = 1, lam = 1;
    while (tortoise != hare) {
        if (power == lam) {
            tortoise = hare;
            power = power * 2;
            lam = 0;
        }
        hare = A176187_f(hare);
        lam++;
    }
    return lam;
}
