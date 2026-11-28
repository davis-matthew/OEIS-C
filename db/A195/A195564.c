/*
 * A195564  Hypotenuses of primitive Pythagorean triples in A195561 and
 *          A195562.
 * https://oeis.org/A195564
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 66*a(n-3) - a(n-6) for n > 6, with a(1)=1, a(2)=25,
 *            a(3)=41, a(4)=65, a(5)=1649, a(6)=2705
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 16, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>

seq_t a(idx_t n) {
    static const seq_t init[6] = {1, 25, 41, 65, 1649, 2705};
    if (n < 1) return 0;
    if (n <= 6) return init[n - 1];
    seq_t w[6];
    for (int i = 0; i < 6; ++i) w[i] = init[i];
    /* w[k % 6] holds a(k+1) for the latest 6 terms */
    for (idx_t k = 7; k <= n; ++k) {
        int cur = (int)((k - 1) % 6);
        /* a(k-3) and a(k-6): a(k-6) is currently stored in slot cur */
        int p3 = (int)((k - 4) % 6);
        w[cur] = (seq_t)66 * w[p3] - w[cur];
    }
    return w[(int)((n - 1) % 6)];
}
