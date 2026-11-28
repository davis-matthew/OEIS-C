/*
 * A173396  a(n) = A046161(n) + A001803(n).
 * https://oeis.org/A173396
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A046161(n) + A001803(n), where A046161(n) = 2^(2n -
 *            popcount(n)) and A001803(n) = A001803(n-1)*(2n+1)/oddpart(n),
 *            A001803(0) = 1
 * Range:     u8 n <= 3, u16 n <= 7, u32 n <= 15, u64 n <= 31, u128 n <= 63,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   gcd_u64, pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/pow2.h"
#include "../utils/gcd_u64.h"

static seq_t A046161_a(idx_t n)
{
    unsigned int pc = 0;
    idx_t t = n;
    while (t) {
        t &= t - 1;
        ++pc;
    }
    idx_t e = 2 * n - pc;
    return pow2(e);
}

static seq_t A001803_a(idx_t n)
{
    seq_t r = 1;
    idx_t k;
    for (k = 1; k <= n; k++) {
        uint64_t o = (uint64_t)k;
        uint64_t m, g, q, t;
        while ((o & 1) == 0) o >>= 1;
        m = (uint64_t)(r % (seq_t)o);
        g = gcd_u64(o, m);
        q = o / g;
        t = (2 * (uint64_t)k + 1) / q;
        r = r / (seq_t)g;
        r = r * (seq_t)t;
    }
    return r;
}

seq_t a(idx_t n)
{
    return A046161_a(n) + A001803_a(n);
}
