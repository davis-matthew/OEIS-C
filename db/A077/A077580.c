/*
 * A077580  Duplicate of A069213.
 * https://oeis.org/A077580
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n-th positive integer relatively prime to n; with
 *            phi=phi(n), k=(n-1)/phi, a(n) = k*n + (the (n-k*phi)-th integer
 *            in 1..n coprime to n)
 * Range:     i8 n <= 25, i16 n <= 25, i32 n <= 25, i64 n <= 25, i128 n <= 25,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 25 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A077580_gcd(uint64_t a, uint64_t b)
{
    while (b != 0) {
        uint64_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static uint64_t A077580_phi(uint64_t n)
{
    uint64_t m = n, phi = n;
    for (uint64_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            while (m % p == 0) m /= p;
            phi = phi / p * (p - 1);
        }
    }
    if (m > 1) phi = phi / m * (m - 1);
    return phi;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t nn = (uint64_t)n;
    uint64_t phi = A077580_phi(nn);
    uint64_t k = (nn - 1) / phi;
    uint64_t pos = nn - k * phi;   /* 1 <= pos <= phi */

    uint64_t count = 0, residue = 1;
    for (uint64_t r = 1; r <= nn; ++r) {
        if (A077580_gcd(r, nn) == 1) {
            ++count;
            if (count == pos) {
                residue = r;
                break;
            }
        }
    }
    return (seq_t)k * (seq_t)n + (seq_t)residue;
}
