/*
 * A049768  a(n) = Sum_{k = 1..n} T(n,k), where array T is A049767.
 * https://oeis.org/A049768
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} ((k^2 mod n) + (n^2 mod k)), computed
 *            directly in O(n)
 * Range:     u8 n <= 20, u16 n <= 300, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t s = 0;
    if (n == 0) return s;
    for (idx_t k = 1; k <= n; k++) {
        unsigned __int128 k2 = (unsigned __int128)k * k;
        unsigned __int128 n2 = (unsigned __int128)n * n;
        idx_t p1 = (idx_t)(k2 % n);
        idx_t p2 = (idx_t)(n2 % k);
        s += (seq_t)p1;
        s += (seq_t)p2;
    }
    return s;
}
