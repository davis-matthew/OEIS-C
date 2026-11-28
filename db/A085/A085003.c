/*
 * A085003  Partial sums of A085002.
 * https://oeis.org/A085003
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A085002(k), where A085002(k) = floor(phi*k)
 *            mod 2 and floor(phi*k) = floor((k + floor(sqrt(5k^2)))/2)
 * Range:     u8 n <= 508, u16 n <= 10946, u32 n <= 10946, u64 n <= 10946,
 *            u128 n <= 10946, big any n
 * Validated: full, pass, 10946 terms through n = 10946 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    unsigned __int128 m = 0;      /* floor(k*sqrt(5)), updated incrementally */
    unsigned __int128 sum = 0;
    for (idx_t k = 1; k <= n; k++) {
        unsigned __int128 kk = k;
        unsigned __int128 t = kk * kk * 5;
        m += 2;
        while ((m + 1) * (m + 1) <= t)
            m++;
        unsigned __int128 L = (kk + m) / 2;   /* floor(phi*k) */
        sum += (L & 1);
    }
    return (seq_t)sum;
}
