/*
 * A340087  a(n) = gcd(n-1, A091732(n)), where A091732 is an infinitary analog
 *          of Euler's phi function.
 * https://oeis.org/A340087
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, changed
 * Formula:   a(n) = gcd(n-1, A091732(n)), A091732(n) = Product_{p^e||n}
 *            Product_{bit j of e set} (p^(2^j) - 1)
 * Range:     u8 n <= 256, u16 n <= 65536, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

static seq_t A340087_iphi(idx_t n)
{
    seq_t res = 1;
    idx_t m = n;
    for (idx_t p = 2; p * p <= m; ++p)
    {
        if (m % p != 0)
            continue;
        idx_t e = 0;
        while (m % p == 0)
        {
            m /= p;
            ++e;
        }
        seq_t q = (seq_t)p;
        while (e)
        {
            if (e & 1)
                res *= (q - 1);
            e >>= 1;
            if (e)
                q *= q;
        }
    }
    if (m > 1)
        res *= ((seq_t)m - 1);
    return res;
}

seq_t a(idx_t n)
{
    if (n <= 1)
        return (seq_t)1;
    return gcd((seq_t)n - 1, A340087_iphi(n));
}
