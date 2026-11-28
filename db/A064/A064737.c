/*
 * A064737  Fibonacci sequence (A000045) mod 10 with carry.
 * https://oeis.org/A064737
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   t(n) = a(n-1) + a(n-2); c(n) = [t(n) >= 10]; a(n) = (t(n) mod
 *            10) + c(n-1), with a(0) = 0, a(1) = 1, c(0) = c(1) = 0
 * Range:     u8 n <= 101, u16 n <= 101, u32 n <= 101, u64 n <= 101,
 *            u128 n <= 101, big any n
 * Validated: partial, pass, 102 terms through n = 101 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    unsigned p = 0, q = 1;   /* p = a(i-2), q = a(i-1) */
    unsigned c = 0;          /* carry produced at step i-1 */
    idx_t i;
    if (n == 0) return 0;
    if (n == 1) return 1;
    for (i = 2; i <= n; i++) {
        unsigned t = p + q;
        unsigned nc = (t >= 10) ? 1u : 0u;
        unsigned v = t % 10 + c;
        c = nc;
        p = q;
        q = v;
    }
    return (seq_t)q;
}
