/*
 * A191260  Positions of 2 in A191258.
 * https://oeis.org/A191260
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 2 in A191258, the fixed point of
 *            0->01, 1->02, 2->03, 3->001; computed by descending the
 *            substitution tree with per-depth length and count-of-2 tables
 * Range:     u8 n <= 34, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    static const int kids[4][3] = { {0, 1, -1}, {0, 2, -1}, {0, 3, -1}, {0, 0, 1} };
    static const int nk[4] = { 2, 2, 2, 3 };

    seq_t len[256][4];
    seq_t c2[256][4];
    int depth = 0;
    for (int s = 0; s < 4; s++) {
        len[0][s] = (seq_t)1;
        c2[0][s] = (seq_t)(s == 2 ? 1 : 0);
    }
    seq_t target = (seq_t)n;

    while (c2[depth][0] < target && depth < 255) {
        depth++;
        for (int s = 0; s < 4; s++) {
            seq_t l = (seq_t)0, c = (seq_t)0;
            for (int k = 0; k < nk[s]; k++) {
                int ch = kids[s][k];
                l += len[depth - 1][ch];
                c += c2[depth - 1][ch];
            }
            len[depth][s] = l;
            c2[depth][s] = c;
        }
    }

    int symbol = 0;
    seq_t pos = (seq_t)0;
    for (int d = depth; d > 0; --d) {
        for (int k = 0; k < nk[symbol]; k++) {
            int ch = kids[symbol][k];
            if (target <= c2[d - 1][ch]) {
                symbol = ch;
                break;
            }
            target -= c2[d - 1][ch];
            pos += len[d - 1][ch];
        }
    }
    return pos + (seq_t)1;
}
