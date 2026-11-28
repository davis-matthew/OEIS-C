/*
 * A195461  Primes in A195460.
 * https://oeis.org/A195461
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime of the form 2^(2*m+1) - 3*2^m - 1, m >= 1
 *            (search over m with Miller-Rabin)
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 5, u64 n <= 8, u128 n <= 8,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 13 (2026-11-21)
 * Helpers:   mulmod_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mulmod_seq.h"

static int A195461_width = -1;   /* bit width of seq_t, or 0 if arbitrary precision */

static void A195461_init_width(void)
{
    if (A195461_width >= 0) return;
    seq_t x = 1;
    int w = 0;
    while (w < 300) {
        x *= 2;
        w++;
        if (x == 0) { A195461_width = w; return; }
    }
    A195461_width = 0;
}

static seq_t A195461_mulmod(seq_t x, seq_t y, seq_t m)
{
    if (A195461_width == 0) return (x * y) % m;
    return mulmod_seq(x, y, m);
}

static seq_t A195461_powmod(seq_t b, seq_t e, seq_t m)
{
    seq_t r = 1;
    b %= m;
    while (e > 0) {
        if (e % 2 == 1) r = A195461_mulmod(r, b, m);
        e /= 2;
        if (e > 0) b = A195461_mulmod(b, b, m);
    }
    return r;
}

static bool A195461_is_prime(seq_t v)
{
    static const unsigned smallp[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37,
                                      41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97};
    const int np = (int)(sizeof(smallp) / sizeof(smallp[0]));
    int i;
    if (v < 2) return false;
    for (i = 0; i < np; i++) {
        seq_t p = (seq_t)smallp[i];
        if (v == p) return true;
        if (v % p == 0) return false;
    }
    seq_t d = v - 1;
    int s = 0;
    while (d % 2 == 0) { d /= 2; s++; }
    for (i = 0; i < np; i++) {
        seq_t x = A195461_powmod((seq_t)smallp[i], d, v);
        if (x == 1 || x == v - 1) continue;
        bool comp = true;
        int r;
        for (r = 1; r < s; r++) {
            x = A195461_mulmod(x, x, v);
            if (x == v - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    static idx_t found_m[256];
    static idx_t found_cnt = 0;
    static idx_t next_m = 1;

    A195461_init_width();
    if (n == 0) return 0;

    while (found_cnt < n) {
        if (found_cnt >= 256) return 0;
        idx_t m = next_m;
        if (A195461_width != 0 && (int)(2 * m + 1) >= A195461_width) return 0;
        seq_t p = 1;
        idx_t i;
        for (i = 0; i < m; i++) p *= 2;
        seq_t v = 2 * p * p - 3 * p - 1;
        if (A195461_is_prime(v)) found_m[found_cnt++] = m;
        next_m++;
    }

    idx_t m = found_m[n - 1];
    seq_t p = 1;
    idx_t i;
    for (i = 0; i < m; i++) p *= 2;
    return 2 * p * p - 3 * p - 1;
}
