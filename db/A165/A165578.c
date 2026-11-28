/*
 * A165578  Partial sums of A011627.
 * https://oeis.org/A165578
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, easy
 * Formula:   a(n) = Sum_{k=0..n} A011627(k), where A011627(k) is the Legendre
 *            symbol (k/229); the sum over a full period is 0, so a(n) = a(n
 *            mod 229) (period 229)
 * Range:     i8 n <= 229, i16 n <= 229, i32 n <= 229, i64 n <= 229,
 *            i128 n <= 229, big any n
 * Validated: full, pass, 230 terms through n = 229 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline uint64_t A011627_modpow(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t result = 1 % mod;
    base %= mod;
    while (exp) {
        if (exp & 1)
            result = (result * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}

static int A011627_leg(uint64_t k) {
    const uint64_t p = 229ULL;
    uint64_t m = k % p;
    if (m == 0)
        return 0;
    return (A011627_modpow(m, (p - 1) / 2, p) == 1) ? 1 : -1;
}

seq_t a(idx_t n) {
    uint64_t r = (uint64_t)n % 229ULL;
    seq_t s = 0;
    uint64_t k;
    for (k = 1; k <= r; k++) {
        s += (seq_t)A011627_leg(k);
    }
    return s;
}
