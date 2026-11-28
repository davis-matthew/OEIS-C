/*
 * A144915  Trajectory of 16 under iteration of the map k -> A087712(k).
 * https://oeis.org/A144915
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 16, a(n) = A087712(a(n-1)); A087712(1)=1, A087712(k-th
 *            prime)=k, otherwise concatenate the prime ranks of the prime
 *            factors of n in nondecreasing order. Computed by direct
 *            iteration
 * Range:     u8 n <= 0, u16 n <= 81, u32 n <= 81, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: partial, pass, 82 terms through n = 81 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A144915_isprime(uint64_t x) {
    if (x < 2) return false;
    for (uint64_t d = 2; d * d <= x; d++)
        if (x % d == 0) return false;
    return true;
}

static uint64_t A144915_rank(uint64_t p) {
    uint64_t c = 0;
    for (uint64_t q = 2; q <= p; q++)
        if (A144915_isprime(q)) c++;
    return c;
}

static seq_t A144915_step(seq_t m) {
    uint64_t x = (uint64_t)(unsigned long long)m;
    if (x <= 1) return (seq_t)1;
    seq_t result = 0;
    uint64_t p = 2;
    while (x > 1) {
        if (p * p > x) p = x;
        while (x % p == 0) {
            x /= p;
            uint64_t r = A144915_rank(p);
            seq_t pw = 1;
            uint64_t t = r;
            while (t) { pw *= 10; t /= 10; }
            result = result * pw + (seq_t)r;
        }
        p++;
    }
    return result;
}

seq_t a(idx_t n) {
    seq_t x = 16;
    for (idx_t i = 0; i < n; i++) {
        if (x == 1) break;
        x = A144915_step(x);
    }
    return x;
}
