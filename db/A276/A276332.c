/*
 * A276332  a(n) = number of terms of A001563 needed to sum to n when always
 *          choosing the largest term that divides the remaining n, a(0) = 0.
 * https://oeis.org/A276332
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 0; a(n) = 1 + a(n - A276330(n)), where A276330(n) is the
 *            largest k*k! dividing n (iterative)
 * Range:     u8 n <= 255, u16 n <= 4320, u32 n <= 4320, u64 n <= 4320,
 *            u128 n <= 4320, big any n
 * Validated: full, pass, 4321 terms through n = 4320 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    seq_t m = (seq_t)n;
    seq_t count = 0;
    while (m > 0) {
        seq_t best = 1;
        seq_t f = 1;
        for (unsigned k = 1; ; k++) {
            if (f > m / k) break;
            f *= k;
            if (f > m / k) break;
            seq_t term = f * k;
            if (m % term == 0) best = term;
        }
        m -= best;
        count++;
    }
    return count;
}
