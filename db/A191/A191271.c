/*
 * A191271  Positions of 2 in A191269.
 * https://oeis.org/A191271
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 2 in the fixed point of 0->001,
 *            1->02, 2->01 (A191269); found by descending the expansion tree
 *            using per-letter length and count-of-2 tables
 * Range:     u8 n <= 27, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t L[3][64], C[3][64];
    int depth = 0;
    L[0][0] = L[1][0] = L[2][0] = 1;
    C[0][0] = 0; C[1][0] = 0; C[2][0] = 1;
    while (C[0][depth] < n && depth < 63) {
        int d = depth + 1;
        L[0][d] = 2 * L[0][depth] + L[1][depth];
        L[1][d] = L[0][depth] + L[2][depth];
        L[2][d] = L[0][depth] + L[1][depth];
        C[0][d] = 2 * C[0][depth] + C[1][depth];
        C[1][d] = C[0][depth] + C[2][depth];
        C[2][d] = C[0][depth] + C[1][depth];
        depth = d;
    }
    static const int kids[3][3] = { {0, 0, 1}, {0, 2, -1}, {0, 1, -1} };
    int letter = 0;
    idx_t rem = n;
    idx_t pos = 0;
    for (int d = depth; d > 0; --d) {
        int chosen = -1;
        for (int k = 0; k < 3; ++k) {
            int c = kids[letter][k];
            if (c < 0) break;
            if (C[c][d - 1] >= rem) { chosen = c; break; }
            rem -= C[c][d - 1];
            pos += L[c][d - 1];
        }
        if (chosen < 0) break;
        letter = chosen;
    }
    return (seq_t)(pos + 1);
}
