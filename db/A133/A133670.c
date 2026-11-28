/*
 * A133670  Partial sums of A000016.
 * https://oeis.org/A133670
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A000016(k), where A000016(0)=1 and, for k>0,
 *            A000016(k) = Sum_{odd d | k} phi(d)*2^(k/d)/(2*k)
 * Range:     u8 n <= 11, u16 n <= 20, u32 n <= 34, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 34 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A133670_mul_s(seq_t a, seq_t b)
{
    return (seq_t)(1u * a * b);
}

static int A133670_seq_bits(void)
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

static unsigned long long A133670_phi(unsigned long long x)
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

static seq_t A000016_a(idx_t n)
{
    int bits;
    idx_t m, k, d;
    seq_t T = 0;

    if (n == 0) return 1;

    bits = A133670_seq_bits();
    m = n;
    k = 0;
    while ((m & 1) == 0) {
        m >>= 1;
        k++;
    }

    for (d = 1; d <= m; d++) {
        idx_t e;
        seq_t pw;
        if (m % d != 0) continue;
        e = n / d - k - 1;
        if (bits >= 0 && e >= (idx_t)bits) continue;
        pw = (seq_t)1 << e;
        T += A133670_mul_s((seq_t)A133670_phi((unsigned long long)d), pw);
    }

    if (bits < 0) {
        return T / (seq_t)m;
    } else {
        seq_t ms = (seq_t)m;
        seq_t inv = ms;
        int i;
        for (i = 0; i < 8; i++) {
            seq_t t = (seq_t)((seq_t)2 - A133670_mul_s(ms, inv));
            inv = A133670_mul_s(inv, t);
        }
        return A133670_mul_s(T, inv);
    }
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    idx_t k;
    for (k = 0; k <= n; k++) {
        s += A000016_a(k);
    }
    return s;
}
