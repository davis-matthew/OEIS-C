/*
 * A127143  Value of n where the first match occurs in A127141.
 * https://oeis.org/A127143
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m (m >= 0, increasing) for which the orbit of x_0 =
 *            1 under x -> 3x+(2m+1) (x odd), x -> x/2 (x even) returns to 1,
 *            i.e. the first repeated value is x_0 itself; found by search
 *            with Brent cycle detection
 * Range:     u8 n <= 4, u16 n <= 56, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A127143_returns_to_one(seq_t inc)
{
    seq_t tort = 1;
    seq_t hare = ((tort & 1) == 0) ? tort / 2 : tort * 3 + inc;
    unsigned long long power = 1, lam = 1;
    while (1) {
        if (hare == 1) return true;
        if (tort == hare) return false;
        if (power == lam) {
            tort = hare;
            power *= 2;
            lam = 0;
        }
        hare = ((hare & 1) == 0) ? hare / 2 : hare * 3 + inc;
        lam++;
    }
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (1) {
        seq_t inc = (seq_t)m * 2 + 1;
        if (A127143_returns_to_one(inc)) {
            if (count == n) return (seq_t)m;
            count++;
        }
        m++;
    }
}
