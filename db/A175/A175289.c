/*
 * A175289  Pisano period of A002605 modulo n.
 * https://oeis.org/A175289
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least period of A002605(k) mod n, where A002605(k) =
 *            2*(A002605(k-1) + A002605(k-2)), A002605(0) = 0, A002605(1) = 1;
 *            found by Brent cycle detection on the state pair mod n
 * Range:     u8 n <= 28, u16 n <= 200, u32 n <= 200, u64 n <= 200,
 *            u128 n <= 200, big any n
 * Validated: full, pass, 200 terms through n = 200 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    uint64_t m = (uint64_t)n;
    uint64_t tx = 0, ty = 1 % m;
    uint64_t hx = ty, hy = (2 * ((0 + ty) % m)) % m;
    uint64_t power = 1, lam = 1;
    while (tx != hx || ty != hy) {
        if (power == lam) {
            tx = hx; ty = hy;
            power *= 2;
            lam = 0;
        }
        uint64_t nx = hy;
        uint64_t ny = (2 * ((hx + hy) % m)) % m;
        hx = nx; hy = ny;
        lam++;
    }
    return (seq_t)lam;
}
