/*
 * A205851  Positions of multiples of 5 in A204922 (differences of Fibonacci
 *          numbers).
 * https://oeis.org/A205851
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position in A204922 of the n-th multiple of 5, where
 *            A204922(row,col) = F(row+2)-F(col+1), 1<=col<=row; computed by
 *            scanning rows and counting columns with F(col+1) == F(row+2)
 *            (mod 5)
 * Range:     u8 n <= 42, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A205851_fm(idx_t m) {
    static const int t[20] = {0,1,1,2,3,0,3,3,1,4,0,4,4,3,2,0,2,2,4,1};
    return t[m % 20];
}

seq_t a(idx_t n) {
    idx_t cnt[5] = {0, 0, 0, 0, 0};
    idx_t k = n;
    for (idx_t r = 1; ; ++r) {
        cnt[A205851_fm(r + 1)]++;
        int target = A205851_fm(r + 2);
        idx_t m = cnt[target];
        if (k <= m) {
            for (idx_t c = 1; c <= r; ++c) {
                if (A205851_fm(c + 1) == target) {
                    if (--k == 0) {
                        return (seq_t)(r * (r - 1) / 2 + c);
                    }
                }
            }
        }
        k -= m;
    }
}
