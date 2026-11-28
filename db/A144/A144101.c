/*
 * A144101  Characteristic sequence for A144100.
 * https://oeis.org/A144101
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = 1 if n > f(n) else 0, where f(n) = 1 if n is prime,
 *            2*rad(n) if 4 | n, rad(n) otherwise (characteristic function of
 *            A144100); computed by trial division
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    uint64_t k = (uint64_t)n;
    if (k < 2) return (seq_t)0;
    uint64_t x = k, rad = 1;
    for (uint64_t p = 2; p * p <= x; ++p) {
        if (x % p == 0) {
            rad *= p;
            while (x % p == 0) x /= p;
        }
    }
    if (x > 1) rad *= x;
    if (rad == k) {
        /* squarefree: prime gives f=1; otherwise f=rad (or 2*rad if 4|k, impossible) */
        return (seq_t)(k > 2 ? 1 : 1) * (seq_t)((rad == k && x == k) ? 1 : 0);
    }
    if ((k & 3u) == 0)
        return (seq_t)((k / 2 > rad) ? 1 : 0);
    return (seq_t)((k > rad) ? 1 : 0);
}
