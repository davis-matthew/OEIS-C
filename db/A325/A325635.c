/*
 * A325635  a(n) = A091255(2n, sigma(n)).
 * https://oeis.org/A325635
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A091255(2n, sigma(n)), the GCD over GF(2)[x] of the
 *            polynomials whose coefficients are the binary digits of 2n and
 *            of sigma(n)
 * Range:     u8 n <= 107, u16 n <= 17639, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A325635_sigma(idx_t n)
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
    if (m > 1) result *= ((seq_t)m + 1);
    return result;
}

static unsigned int A325635_deg(seq_t p)
{
    unsigned int d = 0;
    while (p > 1) {
        p >>= 1;
        d++;
    }
    return d;
}

static seq_t A325635_pmod(seq_t a, seq_t b)
{
    unsigned int db = A325635_deg(b);
    while (a != 0) {
        unsigned int da = A325635_deg(a);
        if (da < db) break;
        a ^= (b << (da - db));
    }
    return a;
}

static seq_t A325635_pgcd(seq_t a, seq_t b)
{
    while (b != 0) {
        seq_t r = A325635_pmod(a, b);
        a = b;
        b = r;
    }
    return a;
}

seq_t a(idx_t n)
{
    seq_t x = (seq_t)n * 2;
    seq_t s = A325635_sigma(n);
    return A325635_pgcd(x, s);
}
