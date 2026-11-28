/*
 * A279369  A mapping of rationals a/b (lowest form) to prime rationals p/q
 *          such that a/b = (p+1)/(q+1), where n (the sequence index) selects
 *          the rationals a/b from the triangle array A226314(n)/A054531(n)
 *          and a(n) selects the prime rationals p/q from the same array.
 * https://oeis.org/A279369
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index k of p/q in triangle A226314(k)/A054531(k), where
 *            A226314(n)/A054531(n)=a/b and x is the least x>=1 with p=a*x-1,
 *            q=b*x-1 both prime; found by search
 * Range:     u8 n <= 13, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t A279369_gcd(uint64_t a, uint64_t b) {
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

seq_t a(idx_t n) {
    if (n <= 1) return (seq_t)1;
    /* row i: smallest i with i(i+1)/2 >= n */
    uint64_t lo = 1, hi = (uint64_t)n;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if ((unsigned __int128)mid * (mid + 1) / 2 >= (unsigned __int128)n) hi = mid;
        else lo = mid + 1;
    }
    uint64_t i = lo;
    uint64_t j = (uint64_t)n - i * (i - 1) / 2;
    uint64_t g = A279369_gcd(i, j);
    uint64_t num = i - (i - j) / g;
    uint64_t den = i / g;

    uint64_t p = 0, q = 0;
    for (uint64_t x = 1;; x++) {
        p = num * x - 1;
        q = den * x - 1;
        if (p < 2 || q < 2) continue;
        if (is_prime_u64(p) && is_prime_u64(q)) break;
    }
    uint64_t d = A279369_gcd(p, q);
    uint64_t pa = p / d, qb = q / d;

    /* locate pa/qb in the triangle */
    uint64_t c, gg;
    if (qb == 1) { c = 1; gg = pa; }
    else { c = pa % qb; gg = pa / qb + 1; }
    uint64_t ri = qb * gg;
    uint64_t rj = c * gg;
    seq_t res = (seq_t)ri * ((seq_t)ri - 1) / 2 + (seq_t)rj;
    return res;
}
