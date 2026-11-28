/*
 * A340083  a(n) = (n-1) / gcd(n-1, A003958(n)).
 * https://oeis.org/A340083
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (n-1) / gcd(n-1, A003958(n)), A003958 multiplicative with
 *            A003958(p^e) = (p-1)^e
 * Range:     u8 n <= 257, u16 n <= 8191, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8191 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A340083_mulmod(idx_t a, idx_t b, idx_t m) {
    return (idx_t)(((unsigned __int128)a * b) % m);
}

seq_t a(idx_t n) {
    if (n <= 1) return (seq_t)0;
    if (n == 2) return (seq_t)1;
    idx_t m = n - 1;
    idx_t r = 1 % m;
    idx_t temp = n;
    for (idx_t p = 2; p * p <= temp; p++) {
        if (temp % p == 0) {
            idx_t f = (p - 1) % m;
            while (temp % p == 0) {
                temp /= p;
                r = A340083_mulmod(r, f, m);
            }
        }
    }
    if (temp > 1) {
        r = A340083_mulmod(r, (temp - 1) % m, m);
    }
    idx_t x = m, y = r;
    while (y != 0) {
        idx_t t = x % y;
        x = y;
        y = t;
    }
    return (seq_t)(m / x);
}
