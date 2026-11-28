/*
 * A325310  a(n) = A001511(A325315(n)), except when A325315(n) = 0, then a(n)
 *          = 0.
 * https://oeis.org/A325310
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001511(A325315(n)) if A325315(n) > 0, else 0; A325315(n)
 *            = |n - A048250(n)| XOR |n - A162296(n)|
 * Range:     u8 n <= 107, u16 n <= 18899, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t absdiff_A325315(seq_t x, seq_t y)
{
    return x >= y ? x - y : y - x;
}

static seq_t A325315_a(idx_t n)
{
    seq_t sigma = 1;
    seq_t sf = 1;
    idx_t t = n;

    for (idx_t p = 2; p <= t / p; ++p) {
        if (t % p == 0) {
            seq_t term = 1;
            seq_t pe = 1;
            while (t % p == 0) {
                t /= p;
                pe *= (seq_t)p;
                term += pe;
            }
            sigma *= term;
            sf *= ((seq_t)p + 1);
        }
    }
    if (t > 1) {
        sigma *= ((seq_t)t + 1);
        sf *= ((seq_t)t + 1);
    }

    seq_t nn = (seq_t)n;
    seq_t d1 = absdiff_A325315(nn, sf);
    seq_t d2 = absdiff_A325315(nn, sigma - sf);
    return d1 ^ d2;
}

static seq_t A001511_a(seq_t n)
{
    seq_t result = 1;
    while ((n & 1) == 0) {
        result++;
        n >>= 1;
    }
    return result;
}

seq_t a(idx_t n)
{
    seq_t v = A325315_a(n);
    if (v == 0) return 0;
    return A001511_a(v);
}
