/*
 * A187949  Positions of 0 in A187948; complement of A187953.
 * https://oeis.org/A187949
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with floor((k+6)*phi) - floor(k*phi) - 9 = 0,
 *            phi=(1+sqrt(5))/2 (positions of 0 in A187948); found by a linear
 *            scan with incremental integer arithmetic
 * Range:     u8 n <= 32, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t ring[7];
    seq_t s = 0;      /* floor(m*sqrt5) */
    idx_t count = 0;
    idx_t m;
    int i;
    for (i = 0; i < 7; i++) ring[i] = 0;
    for (m = 1;; m++) {
        seq_t mm = (seq_t)m;
        seq_t t = s + 3;
        if (t * t <= (seq_t)5 * mm * mm)
            s = t;
        else
            s = s + 2;
        seq_t f = (mm + s) / 2;
        ring[m % 7] = f;
        if (m >= 7) {
            idx_t p = m - 6;
            if (f - ring[p % 7] == (seq_t)9) {
                count++;
                if (count == n)
                    return (seq_t)p;
            }
        }
    }
}
