/*
 * A179410  The number of columns with alive cells in the n-th generation of
 *          cyclic sequence of patterns given in A179409, played in Conway's
 *          Game of Life on the 8x8 toroidal grid.
 * https://oeis.org/A179410
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   simulation. Run Conway's Game of Life on the 8x8 torus. The
 *            cyclic sequence of A179409 has period 48, and a(2) is the
 *            stairstep hexomino with 3 columns and 4 rows. So the pattern for
 *            a(n) is the hexomino advanced (n - 2) mod 48 generations. a(n)
 *            is the number of columns that hold at least one liv...
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static void A179410_step(uint8_t g[8])
{
    uint8_t nx[8];
    int r, c, dr, dc;
    for (r = 0; r < 8; r++) {
        uint8_t row = 0;
        for (c = 0; c < 8; c++) {
            int cnt = 0;
            int alive;
            for (dr = -1; dr <= 1; dr++)
                for (dc = -1; dc <= 1; dc++) {
                    if (dr == 0 && dc == 0) continue;
                    cnt += (g[(r + dr + 8) & 7] >> ((c + dc + 8) & 7)) & 1;
                }
            alive = (g[r] >> c) & 1;
            if (cnt == 3 || (cnt == 2 && alive)) row |= (uint8_t)(1u << c);
        }
        nx[r] = row;
    }
    for (r = 0; r < 8; r++) g[r] = nx[r];
}

seq_t a(idx_t n)
{
    /* Stairstep hexomino, 3 columns wide and 4 rows tall: this is a(2). */
    uint8_t g[8] = {0x01, 0x03, 0x06, 0x04, 0, 0, 0, 0};
    int steps = (int)((n % (idx_t)48 + 46) % 48);
    int i, r, cols;
    uint8_t any = 0;
    for (i = 0; i < steps; i++) A179410_step(g);
    for (r = 0; r < 8; r++) any |= g[r];
    cols = 0;
    for (i = 0; i < 8; i++) cols += (any >> i) & 1;
    return (seq_t)cols;
}
