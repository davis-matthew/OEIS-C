/*
 * A325633  a(n) = gcd(A009194(n), A325634(n)) = gcd(A009194(n), A091255(n,
 *          sigma(n))).
 * https://oeis.org/A325633
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(gcd(n, sigma(n)), polygcd_GF2(n, sigma(n))), where
 *            polygcd_GF2 is A091255(n, sigma(n))
 * Range:     u8 n <= 107, u16 n <= 17639, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

static int A325633_deg(seq_t p)
{
    int d = -1;
    while (p != 0) {
        p >>= 1;
        d++;
    }
    return d;
}

static seq_t A325633_pmod(seq_t a, seq_t b)
{
    int db = A325633_deg(b);
    int da = A325633_deg(a);
    while (a != 0 && da >= db) {
        a ^= (b << (da - db));
        da = A325633_deg(a);
    }
    return a;
}

static seq_t A325633_pgcd(seq_t a, seq_t b)
{
    while (b != 0) {
        seq_t r = A325633_pmod(a, b);
        a = b;
        b = r;
    }
    return a;
}

static seq_t A325633_sigma(idx_t n)
{
    seq_t result = 1;
    uint64_t m = (uint64_t)n;
    uint64_t p;
    for (p = 2; p * p <= m; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            seq_t term = 1;
            seq_t pw = 1;
            while (m % p == 0) {
                m /= p;
                pw *= (seq_t)p;
                term += pw;
            }
            result *= term;
        }
    }
    if (m > 1)
        result *= ((seq_t)m + 1);
    return result;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    seq_t s = A325633_sigma(n);
    seq_t g1 = gcd((seq_t)n, s);
    seq_t g2 = A325633_pgcd((seq_t)n, s);
    return gcd(g1, g2);
}
