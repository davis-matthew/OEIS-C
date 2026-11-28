/*
 * A181116  Triangle T(n,k) read by rows. T(n,k) = A046643(A126988).
 * https://oeis.org/A181116
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A046643(A126988(n,k)), read by rows; A126988(n,k) = n/k
 *            if k | n, else 0. A046643 is multiplicative with a(p^e) =
 *            (2e-1)!! / gcd((2e-1)!!, e!), and a(0) = 0 here
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t T181116_gcd(seq_t x, seq_t y)
{
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

static seq_t T181116_A046643(uint64_t m)
{
    if (m == 0) return 0;
    seq_t result = 1;
    uint64_t p;
    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            unsigned e = 0;
            while (m % p == 0) { m /= p; e++; }
            seq_t N = 1, F = 1;
            unsigned i;
            for (i = 1; i <= e; i++) {
                N *= (seq_t)(2 * i - 1);
                F *= (seq_t)i;
            }
            seq_t g = T181116_gcd(N, F);
            result *= (N / g);
        }
    }
    if (m > 1) {
        /* e = 1: N = 1, F = 1 */
    }
    return result;
}

seq_t a(idx_t n)
{
    uint64_t lo = 1, hi = (uint64_t)n;
    if (hi < 1) hi = 1;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 tri = (unsigned __int128)mid * (mid + 1) / 2;
        if (tri >= (unsigned __int128)n) hi = mid;
        else lo = mid + 1;
    }
    uint64_t r = lo;
    unsigned __int128 prev = (unsigned __int128)(r - 1) * r / 2;
    uint64_t c = (uint64_t)((unsigned __int128)n - prev);
    uint64_t v = 0;
    if (c != 0 && r % c == 0) v = r / c;
    return T181116_A046643(v);
}
