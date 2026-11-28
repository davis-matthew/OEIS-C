/*
 * A052338  a(n) = A050443(n-th prime)/(n-th prime).
 * https://oeis.org/A052338
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = A050443(prime(n))/prime(n), where A050443(0)=4,
 *            A050443(1)=0, * A050443(2)=0, A050443(3)=3, A050443(m) =
 *            A050443(m-3) + A050443(m-4). * In fixed-width builds A050443(p)
 *            is computed mod 2^128 and the exact * quotient is recovered mod
 *            2^w by multiplying by p^{-1} mod 2^128 (p odd)
 * Range:     u8 n <= 15, u16 n <= 21, u32 n <= 32, u64 n <= 53, u128 n <= 91,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   nth_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/nth_prime.h"

static seq_t A050443_a(idx_t n)
{
    if (n == 0) return 4;
    if (n == 1) return 0;
    if (n == 2) return 0;
    if (n == 3) return 3;

    seq_t buf[4] = {4, 0, 0, 3};

    for (idx_t i = 4; i <= n; ++i) {
        seq_t val = buf[(i - 3) & 3] + buf[(i - 4) & 3];
        buf[i & 3] = val;
    }

    return buf[n & 3];
}

static unsigned __int128 A050443_mod2_128(uint64_t n)
{
    unsigned __int128 buf[4];
    buf[0] = 4; buf[1] = 0; buf[2] = 0; buf[3] = 3;
    if (n < 4) return buf[n];
    for (uint64_t i = 4; i <= n; ++i) {
        unsigned __int128 val = buf[(i - 3) & 3] + buf[(i - 4) & 3];
        buf[i & 3] = val;
    }
    return buf[n & 3];
}

/* Bit width of seq_t, or 0 if arbitrary precision. */
static int A052338_width(void)
{
    static int w = -1;
    if (w < 0) {
        seq_t x = 1;
        int k;
        w = 0;
        for (k = 1; k <= 200; ++k) {
            x = x + x;
            if (x == 0) { w = k; break; }
        }
    }
    return w;
}

seq_t a(idx_t n)
{
    uint64_t p = nth_prime(n);
    int w = A052338_width();

    if (w == 0) {
        seq_t v = A050443_a((idx_t)p);
        return v / (seq_t)p;
    }

    if (p == 2) return 0;  /* A050443(2) = 0 */

    {
        unsigned __int128 v = A050443_mod2_128(p);
        unsigned __int128 P = (unsigned __int128)p;
        unsigned __int128 inv = P;   /* correct to 3 bits for odd p */
        unsigned __int128 q;
        seq_t r = 0;
        int i;
        for (i = 0; i < 6; ++i)
            inv = inv * ((unsigned __int128)2 - P * inv);
        q = v * inv;  /* exact quotient mod 2^128 */
        for (i = w / 8 - 1; i >= 0; --i) {
            unsigned byte = (unsigned)((q >> (8 * i)) & 0xFF);
            r = (seq_t)(r << 8);
            r = r | (seq_t)byte;
        }
        return r;
    }
}
