/*
 * A360529  a(n) is the smallest k > A024619(n) such that rad(k) =
 *          rad(A024619(n)), where rad(n) = A007947(n).
 * https://oeis.org/A360529
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest k > m with rad(k) = rad(m), where m = A024619(n)
 *            is the n-th non-prime-power; computed by search
 * Range:     u8 n <= 29, u16 n <= 1458, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool a360529_is_pp(seq_t x)
{
    if (x < 2) return true;
    seq_t p;
    for (p = 2; p <= x / p; p++) {
        if (x % p == 0) {
            while (x % p == 0) x /= p;
            return x == 1;
        }
    }
    return true; /* x is prime */
}

static seq_t a360529_gcd(seq_t a, seq_t b)
{
    while (b != 0) {
        seq_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static seq_t a360529_rad(seq_t m)
{
    seq_t r = 1, p;
    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            r *= p;
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1) r *= m;
    return r;
}

seq_t a(idx_t n)
{
    seq_t m = 5;
    idx_t cnt = 0;
    while (cnt < n) {
        m++;
        if (!a360529_is_pp(m)) cnt++;
    }
    seq_t r = a360529_rad(m);
    seq_t k = (m / r + 1) * r;
    for (;; k += r) {
        seq_t t = k;
        seq_t g = a360529_gcd(t, r);
        while (g > 1) {
            t /= g;
            g = a360529_gcd(t, r);
        }
        if (t == 1) return k;
    }
}
