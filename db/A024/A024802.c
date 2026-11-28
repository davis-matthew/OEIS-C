/*
 * A024802  a(n) = position of n^2 + (n+1)^2 + (n+2)^2 in A000408.
 * https://oeis.org/A024802
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = V - #{m <= V : m = 4^k*(8j+7), or m = 4^k*e with e in
 *            {1,2,5,10,13,25,37,58,85,130}}, where V = n^2+(n+1)^2+(n+2)^2 =
 *            3n^2+6n+5. This is the number of terms of A000408 that are <= V,
 *            which is the position of V in A000408
 * Range:     u8 n <= 8, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    static const int ex[10] = {1, 2, 5, 10, 13, 25, 37, 58, 85, 130};
    seq_t N = (seq_t)n;
    seq_t V = 3 * N * N + 6 * N + 5;
    seq_t bad = 0;
    seq_t t = V;
    while (t > 0) {
        bad += (t + 1) / 8;
        for (int i = 0; i < 10; i++) {
            if (t >= (seq_t)ex[i]) bad++;
        }
        t /= 4;
    }
    return V - bad;
}
