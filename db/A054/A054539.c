/*
 * A054539  A000016 / 2.
 * https://oeis.org/A054539
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000016(n)/2 = (1/(2n)) * Sum_{odd d | n}
 *            phi(d)*2^(n/d)/2 ... i.e. with n = 2^k*m, m odd: a(n) =
 *            (Sum_{d|m} phi(d)*2^(n/d-k-2)) / m, for n >= 3
 * Range:     u8 n <= 13, u16 n <= 22, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 35 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A054539_mul(seq_t a, seq_t b)
{
    return (seq_t)(1u * a * b);
}

static int A054539_bits(void)
{
    static int bits = 0;
    if (bits == 0) {
        seq_t x = 1;
        int b = 0;
        while (x != 0 && b < 300) {
            x += x;
            b++;
        }
        bits = (b >= 300) ? -1 : b;
    }
    return bits;
}

static unsigned long long A054539_phi(unsigned long long x)
{
    unsigned long long r = x, p;
    for (p = 2; p * p <= x; p++) {
        if (x % p == 0) {
            while (x % p == 0) x /= p;
            r -= r / p;
        }
    }
    if (x > 1) r -= r / x;
    return r;
}

seq_t a(idx_t n)
{
    int bits = A054539_bits();
    idx_t m = n, k = 0, d;
    seq_t T = 0;

    while ((m & 1) == 0) {
        m >>= 1;
        k++;
    }

    for (d = 1; d <= m; d++) {
        long long e;
        unsigned long long ph;
        if (m % d != 0) continue;
        e = (long long)(n / d) - (long long)k - 2;
        ph = A054539_phi((unsigned long long)d);
        if (e < 0) {
            /* e == -1: phi(d) is even here */
            T += (seq_t)(ph / 2);
        } else {
            seq_t pw;
            if (bits >= 0 && e >= (long long)bits) continue;
            pw = (seq_t)1 << (int)e;
            T += A054539_mul((seq_t)ph, pw);
        }
    }

    if (bits < 0) {
        return T / (seq_t)m;
    } else {
        seq_t ms = (seq_t)m;
        seq_t inv = ms;
        int i;
        for (i = 0; i < 8; i++) {
            seq_t t = (seq_t)((seq_t)2 - A054539_mul(ms, inv));
            inv = A054539_mul(inv, t);
        }
        return A054539_mul(T, inv);
    }
}
