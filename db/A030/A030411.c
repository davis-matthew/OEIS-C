/*
 * A030411  a(n)=(# 1's)-(# 0's) in first n terms of A030401.
 * https://oeis.org/A030411
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (#1's) - (#0's) among the first n base-4 digits of the
 *            concatenation of 1,3,5,7,... (A030401)
 * Range:     u8 n <= 68, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A030411_p4(unsigned e)
{
    seq_t r = 1;
    while (e--) r *= 4;
    return r;
}

/* count of digit c at all d positions (zero padded) over numbers in [0,x) */
static seq_t A030411_G(seq_t x, unsigned d, int c)
{
    seq_t total = 0;
    seq_t w = 1;
    for (unsigned i = 0; i < d; i++) {
        seq_t high = x / (w * 4);
        int cur = (int)((x / w) % 4);
        seq_t low = x % w;
        total += high * w;
        if (cur > c) total += w;
        else if (cur == c) total += low;
        w *= 4;
    }
    return total;
}

static void A030411_digits(seq_t t, unsigned r, seq_t *ones, seq_t *zeros)
{
    for (unsigned i = 0; i < r; i++) {
        int dg = (int)(t % 4);
        t /= 4;
        if (dg == 1) (*ones)++;
        else if (dg == 0) (*zeros)++;
    }
}

seq_t a(idx_t n)
{
    seq_t pos = (seq_t)n;
    seq_t ones = 0, zeros = 0;
    if (pos == 0) return 0;
    ones = 1;               /* digit 1 of number 1 */
    if (pos == 1) return ones;
    pos -= 2;               /* digits 1,3 */
    for (unsigned L = 2; pos > 0; L++) {
        seq_t count = (seq_t)6 * A030411_p4(L - 2);
        seq_t digs = count * L;
        seq_t k, p;
        unsigned r;
        int partial;
        if (pos >= digs) {
            k = count; r = 0; partial = 0;
            pos -= digs;
        } else {
            k = pos / L; r = (unsigned)(pos % L); partial = 1;
            pos = 0;
        }
        p = k / 2;
        int odd = (int)(k % 2);
        unsigned d = L - 1;
        seq_t qlow = A030411_p4(L - 2);
        seq_t x = qlow + p;
        seq_t o = A030411_G(x, d, 1) - A030411_G(qlow, d, 1);
        seq_t z = A030411_G(x, d, 0) - A030411_G(qlow, d, 0);
        ones += 2 * o;
        zeros += 2 * z;
        if (odd) A030411_digits(x, d, &ones, &zeros);
        ones += p + (seq_t)odd;
        if (partial && r > 0) {
            seq_t m = A030411_p4(L - 1) + 1 + (seq_t)2 * k;
            seq_t t = m / A030411_p4(L - r);
            A030411_digits(t, r, &ones, &zeros);
        }
    }
    return ones - zeros;
}
