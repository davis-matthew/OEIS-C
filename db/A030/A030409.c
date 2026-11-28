/*
 * A030409  Length of n-th run of digit 2 in A030401.
 * https://oeis.org/A030409
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 2 in the
 *            concatenation of base-4 representations of 1,3,5,7,...
 *            (A030401); computed by scanning the digit stream
 * Range:     u8 n <= 87, u16 n <= 87, u32 n <= 87, u64 n <= 87, u128 n <= 87,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 87 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t runs = 0;
    uint64_t cur = 0;
    uint64_t m;
    for (m = 1;; m += 2) {
        uint64_t p = 1;
        while (p <= m / 4) p *= 4;
        for (; p > 0; p /= 4) {
            unsigned d = (unsigned)((m / p) % 4);
            if (d == 2) {
                cur++;
            } else if (cur > 0) {
                runs++;
                if (runs == (uint64_t)n) return (seq_t)cur;
                cur = 0;
            }
        }
    }
}
