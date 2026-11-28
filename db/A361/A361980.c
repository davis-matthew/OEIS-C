/*
 * A361980  a(n) is the n-th decimal digit of p(n)/q(n) where p(n) =
 *          A002260(n) and q(n) = A004736(n).
 * https://oeis.org/A361980
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, cons, easy, nonn
 * Formula:   a(n) = floor(p*10^(n-1)/q) mod 10 = floor(((p*10^(n-1)) mod
 *            10q)/q), p = A002260(n), q = A004736(n)
 * Range:     u8 n <= 106, u16 n <= 106, u32 n <= 106, u64 n <= 106,
 *            u128 n <= 106, big any n
 * Validated: partial, pass, 106 terms through n = 106 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A361980_isqrt(uint64_t x) {
    if (x == 0) return 0;
    uint64_t g = x, prev;
    while (1) {
        prev = g;
        g = (g + x / g) / 2;
        if (g >= prev) break;
    }
    return prev;
}

seq_t a(idx_t n) {
    uint64_t nn = (uint64_t)n;
    uint64_t m = (A361980_isqrt(8 * nn - 7) - 1) / 2;
    while (m > 0 && m * (m + 1) / 2 >= nn) m--;
    while ((m + 1) * (m + 2) / 2 < nn) m++;
    uint64_t p = nn - m * (m + 1) / 2;   /* A002260 */
    uint64_t q = m + 2 - p;              /* A004736 */
    uint64_t mod = 10 * q;
    uint64_t e = nn - 1;
    uint64_t base = 10 % mod, r = 1 % mod;
    while (e) {
        if (e & 1) r = r * base % mod;
        base = base * base % mod;
        e >>= 1;
    }
    r = r * (p % mod) % mod;
    return (seq_t)(r / q);
}
