/*
 * A049042  Domain of A049041.
 * https://oeis.org/A049042
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime p such that p divides !k = Sum_{j=0..k-1} j!
 *            (A003422) for some k >= 1; found by a search, checking k <= p
 *            since k! == 0 mod p for k >= p
 * Range:     u8 n <= 30, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A049042_isprime(uint64_t x) {
    if (x < 2) return false;
    for (uint64_t d = 2; d * d <= x; d++)
        if (x % d == 0) return false;
    return true;
}

static bool A049042_divides_some(uint64_t p) {
    uint64_t s = 0, f = 1 % p;
    for (uint64_t k = 1; k <= p; k++) {
        s = (s + f) % p;          /* s = !k mod p */
        if (s == 0) return true;
        f = f * (k % p) % p;      /* f = k! mod p */
    }
    return false;
}

seq_t a(idx_t n) {
    idx_t count = 0;
    uint64_t p = 1;
    while (count < n) {
        p++;
        if (A049042_isprime(p) && A049042_divides_some(p)) count++;
    }
    return (seq_t)p;
}
