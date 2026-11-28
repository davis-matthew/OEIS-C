/*
 * A188078  Positions of 1 in A188076; complement of A188077.
 * https://oeis.org/A188078
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A188076(m)=1, where A188076(m) =
 *            floor(m*r) - floor(5*r) - floor(m*r-5*r), r = sqrt(3). Computed
 *            by a linear scan using exact integer arithmetic
 * Range:     u8 n <= 79, u16 n <= 79, u32 n <= 79, u64 n <= 79, u128 n <= 79,
 *            big any n
 * Validated: partial, pass, 79 terms through n = 79 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* floor(k*sqrt(3)) from floor((k-1)*sqrt(3)) = f */
static seq_t A188078_step(seq_t f, seq_t k)
{
    seq_t t = f + 2;
    if (t * t <= (seq_t)3 * k * k) return f + 2;
    return f + 1;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    /* m = 1..4: value = f(m) + f(5-m) - 7 */
    if (n == 1) return (seq_t)2;
    count = 1;
    if (n == 2) return (seq_t)3;
    count = 2;
    /* m = 5 gives 0; start at m = 5 with F = f(5) = 8, G = f(0) = 0 */
    seq_t F = 8, G = 0;
    seq_t m = 5;
    while (1) {
        m = m + 1;
        F = A188078_step(F, m);
        G = A188078_step(G, m - 5);
        if (F - G - 8 == 1) {
            count++;
            if (count == n) return m;
        }
    }
}
