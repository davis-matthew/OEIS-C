/*
 * A329108  First column of A027447.
 * https://oeis.org/A329108
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{p=1..n} Sum_{q=1..p} (L/p)*(L/q), where L =
 *            lcm(1..n); first column of A027447 (rows not reduced)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 11, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 21 (2026-11-21)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

seq_t a(idx_t n) {
    seq_t L = 1;
    for (idx_t d = 2; d <= n; ++d) {
        seq_t g = gcd(L, (seq_t)d);
        L = (L / g) * (seq_t)d;
    }
    seq_t total = 0;
    seq_t cum = 0;
    for (idx_t p = 1; p <= n; ++p) {
        seq_t val = L / (seq_t)p;
        cum += val;
        total += val * cum;
    }
    return total;
}
