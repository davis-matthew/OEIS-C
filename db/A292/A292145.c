/*
 * A292145  A permutation of the natural numbers: A292144(A013929(n)).
 * https://oeis.org/A292145
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A292144(A013929(n)); for the n-th non-squarefree m =
 *            s*d^2 (s squarefree), a(n) = s*(d-1)^2. Found by a linear scan
 * Range:     u8 n <= 111, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A013929_nonsqfree(uint64_t m)
{
    for (uint64_t d = 2; d * d <= m; d++) {
        if (m % (d * d) == 0) return true;
    }
    return false;
}

seq_t a(idx_t n)
{
    uint64_t cnt = 0, m = 3;
    while (cnt < (uint64_t)n) {
        m++;
        if (A013929_nonsqfree(m)) cnt++;
    }
    /* decompose m = s * d^2 */
    uint64_t s = 1, d = 1, r = m;
    for (uint64_t p = 2; p * p <= r; p++) {
        if (r % p == 0) {
            int e = 0;
            while (r % p == 0) { r /= p; e++; }
            if (e & 1) s *= p;
            for (int i = 0; i < e / 2; i++) d *= p;
        }
    }
    if (r > 1) s *= r;
    seq_t dm = (seq_t)(d - 1);
    return (seq_t)s * dm * dm;
}
