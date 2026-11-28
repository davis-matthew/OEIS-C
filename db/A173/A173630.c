/*
 * A173630  Denominator of A002445(n)/A145979(n).
 * https://oeis.org/A173630
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, less, frac
 * Formula:   a(n) = denominator of A002445(n)/A145979(n) =
 *            A145979(n)/gcd(A002445(n), A145979(n)), where A002445(n) =
 *            product of primes p with (p-1) | 2n, A145979(n) =
 *            (2n+4)/gcd(n,4)
 * Range:     u8 n <= 7, u16 n <= 17, u32 n <= 29, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 29 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A002445_is_prime(uint64_t p) {
    if (p < 2) return false;
    if (p == 2) return true;
    if (p % 2 == 0) return false;
    if (p == 3) return true;
    if (p % 3 == 0) return false;
    for (uint64_t i = 5; i * i <= p; i += 6) {
        if (p % i == 0 || p % (i + 2) == 0) return false;
    }
    return true;
}

static seq_t A002445_a(idx_t n) {
    if (n == 0) return 1;
    idx_t two_n = 2 * n;
    seq_t result = 1;
    for (idx_t d = 1; d * d <= two_n; d++) {
        if (two_n % d == 0) {
            idx_t p = d + 1;
            if (A002445_is_prime(p)) result = result * (seq_t)p;
            if (d * d != two_n) {
                idx_t d2 = two_n / d;
                p = d2 + 1;
                if (A002445_is_prime(p)) result = result * (seq_t)p;
            }
        }
    }
    return result;
}

static seq_t A145979_a(idx_t n) {
    seq_t numerator = (seq_t)n * 2 + 4;
    seq_t g;
    if ((n & 3) == 0) g = 4;
    else if ((n & 1) == 0) g = 2;
    else g = 1;
    return numerator / g;
}

static seq_t A173630_gcd(seq_t x, seq_t y) {
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n) {
    seq_t num = A002445_a(n);
    seq_t den = A145979_a(n);
    seq_t g = A173630_gcd(num, den);
    return den / g;
}
