/*
 * A362812  Number of minimal total dominating sets in the n-double cone
 *          graph.
 * https://oeis.org/A362812
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*n + A300738(n)^2, where A300738(n) = A300738(n-3) +
 *            A300738(n-4) + A300738(n-5) + A300738(n-6) - A300738(n-8) -
 *            A300738(n-9) (n > 9), with A300738(1..9) = 0, 0, 3, 4, 5, 9, 7,
 *            4, 12
 * Range:     u8 n <= 9, u16 n <= 19, u32 n <= 39, u64 n <= 78, u128 n <= 157,
 *            big any n
 * Validated: full, pass, 998 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

static seq_t A300738_a(idx_t n)
{
    seq_t w[9];
    w[0] = 0; w[1] = 0; w[2] = 3; w[3] = 4; w[4] = 5;
    w[5] = 9; w[6] = 7; w[7] = 4; w[8] = 12;
    if (n <= 9) {
        if (n == 0) return 0;
        return w[(size_t)(n - 1)];
    }
    for (idx_t i = 10; i <= n; ++i) {
        seq_t v = w[6] + w[5] + w[4] + w[3];
        v -= w[1];
        v -= w[0];
        for (int k = 0; k < 8; ++k) w[k] = w[k + 1];
        w[8] = v;
    }
    return w[8];
}

seq_t a(idx_t n)
{
    seq_t c = A300738_a(n);
    return (seq_t)2 * (seq_t)n + c * c;
}
