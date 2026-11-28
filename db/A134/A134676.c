/*
 * A134676  Triangle read by rows: A127172 * A127648 as infinite lower
 *          triangular matrices.
 * https://oeis.org/A134676
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = k*A007425(n/k) if k divides n, else 0, where A007425 is
 *            multiplicative with A007425(p^e) = C(e+2,2); a(n) reads T row by
 *            row (n>=k>=1)
 * Range:     u8 n <= 1275, u16 n <= 1275, u32 n <= 1275, u64 n <= 1275,
 *            u128 n <= 1275, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A134676_d3(idx_t m)
{
    seq_t result = 1;
    idx_t temp = m;
    for (idx_t p = 2; p * p <= temp; ++p) {
        if (temp % p == 0) {
            idx_t e = 0;
            while (temp % p == 0) {
                temp /= p;
                ++e;
            }
            result *= (seq_t)((e + 2) * (e + 1) / 2);
        }
    }
    if (temp > 1) result *= (seq_t)3;
    return result;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    idx_t r = 1;
    idx_t accum = 1;
    while (accum < n) {
        ++r;
        accum += r;
    }
    idx_t k = n - (accum - r);
    if (r % k != 0) return (seq_t)0;
    return (seq_t)k * A134676_d3(r / k);
}
