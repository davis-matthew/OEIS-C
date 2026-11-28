/*
 * A280502  a(n) = A280500(n, A280501(n)).
 * https://oeis.org/A280502
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A280500(n, A280501(n)) = n / gcd(n, A193231(n)) in
 *            GF(2)[x], where A193231(n) is the "blue" polynomial of n
 * Range:     u8 n <= 255, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A280502_blue(idx_t n)
{
    seq_t res = 0;
    seq_t mask = 1;
    idx_t t = n;
    while (t) {
        if (t & 1)
            res ^= mask;
        mask = (mask << 1) ^ mask;
        t >>= 1;
    }
    return res;
}

static unsigned A280502_deg(seq_t p)
{
    unsigned d = 0;
    while (p > 1) {
        p >>= 1;
        d++;
    }
    return d;
}

static seq_t A280502_mod(seq_t a, seq_t b)
{
    if (b == 0)
        return a;
    unsigned db = A280502_deg(b);
    while (a != 0) {
        unsigned da = A280502_deg(a);
        if (da < db)
            break;
        a ^= (b << (da - db));
    }
    return a;
}

static seq_t A280502_gcd(seq_t a, seq_t b)
{
    while (b != 0) {
        seq_t r = A280502_mod(a, b);
        a = b;
        b = r;
    }
    return a;
}

static seq_t A280502_div(seq_t R, seq_t C)
{
    seq_t q = 0;
    seq_t rem = R;
    if (C == 0)
        return 0;
    unsigned dc = A280502_deg(C);
    while (rem != 0) {
        unsigned dr = A280502_deg(rem);
        if (dr < dc)
            break;
        unsigned s = dr - dc;
        rem ^= (C << s);
        q ^= ((seq_t)1 << s);
    }
    return (rem == 0) ? q : 0;
}

seq_t a(idx_t n)
{
    seq_t x = (seq_t)n;
    seq_t g = A280502_gcd(x, A280502_blue(n));
    return A280502_div(x, g);
}
