/*
 * A167130  Primes of the form A002808(k) + A062502(k+1).
 * https://oeis.org/A167130
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime (with repetition) among c + bigomega(c) over
 *            composites c = A002808(k) in increasing order, since
 *            A062502(k+1) = bigomega(A002808(k)); computed by a direct search
 * Range:     u8 n <= 51, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A167130_is_prime(uint64_t x) {
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    if (x % 3 == 0) return x == 3;
    for (uint64_t i = 5; i <= x / i; i += 6) {
        if (x % i == 0 || x % (i + 2) == 0) return false;
    }
    return true;
}

static unsigned A167130_bigomega(uint64_t x) {
    unsigned c = 0;
    while (x % 2 == 0) { x /= 2; c++; }
    for (uint64_t p = 3; p <= x / p; p += 2) {
        while (x % p == 0) { x /= p; c++; }
    }
    if (x > 1) c++;
    return c;
}

seq_t a(idx_t n) {
    idx_t count = 0;
    uint64_t m = 3;
    for (;;) {
        m++;
        unsigned om = A167130_bigomega(m);
        if (om < 2) continue; /* prime, not composite */
        uint64_t s = m + om;
        if (A167130_is_prime(s)) {
            count++;
            if (count == n) return (seq_t)s;
        }
    }
}
