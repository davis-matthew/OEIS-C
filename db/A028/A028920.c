/*
 * A028920  Pit harvesting sequence for winning solitaire Tchoukaillon (or
 *          Mancala).
 * https://oeis.org/A028920
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = pass k in which n is removed by the sieve: start with
 *            position p = n+1 in the list of integers; in pass k remove
 *            positions p == 1 (mod k+1), the others move to p -
 *            floor((p-1)/(k+1)) - 1. a(n) = that k
 * Range:     u8 n <= 3280, u16 n <= 3280, u32 n <= 3280, u64 n <= 3280,
 *            u128 n <= 3280, big any n
 * Validated: full, pass, 3281 terms through n = 3280 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t p = n + 1;
    idx_t k = 1;
    for (;;) {
        idx_t q = (p - 1) / (k + 1);
        if ((p - 1) % (k + 1) == 0) {
            return (seq_t)k;
        }
        p -= q + 1;
        k++;
    }
}
