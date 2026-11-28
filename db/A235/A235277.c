/*
 * A235277  Number of (n+1) X (7+1) 0..4 arrays with every 2 X 2 subblock
 *          having its diagonal sum differing from its antidiagonal sum by 5
 *          (constant-stress 1 X 1 tilings).
 * https://oeis.org/A235277
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = a(n-1) + 15a(n-2) - 15a(n-3) - 80a(n-4) + 80a(n-5) + 180a(n-6) - 180a(n-7)
 *            - 144a(n-8) + 144a(n-9) for n >= 10 (empirical, from the entry)
 * Range:     u8 none, u16 n <= 7, u32 n <= 22, u64 n <= 46, u128 n <= 96,
 *            big any n
 * Validated: full, pass, 210 terms through n = 210 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* sums and products only: exact mod 2^w in fixed widths */
seq_t a(idx_t n)
{
    seq_t w[10] = {0, 6208, 8012, 10088, 14672, 20440, 33464, 51800, 93992, 160888};
    if (n <= 9) return w[n];
    for (idx_t i = 10; i <= n; i++) {
        seq_t v = w[9] + (seq_t)15 * w[8] - (seq_t)15 * w[7] - (seq_t)80 * w[6] + (seq_t)80 * w[5]
                + (seq_t)180 * w[4] - (seq_t)180 * w[3] - (seq_t)144 * w[2] + (seq_t)144 * w[1];
        for (int j = 1; j < 9; j++) w[j] = w[j + 1];
        w[9] = v;
    }
    return w[9];
}
