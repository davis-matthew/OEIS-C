/*
 * A072800  Composition of A030101 and A014486. Binary encodings of
 *          parenthesizations, Dyck paths and other Catalan structures
 *          reversed.
 * https://oeis.org/A072800
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, frac, base, look
 * Formula:   a(n) = A030101(A014486(n)); the n-th Dyck word is found by
 *            unranking with ballot-path counts, then its bits are reversed
 * Range:     u8 n <= 22, u16 n <= 2055, u32 n <= 23713, u64 n <= 23713,
 *            u128 n <= 23713, big any n
 * Validated: full, pass, 23714 terms through n = 23713 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

#define DY_MAXL 66

static uint64_t dy_f[DY_MAXL + 2][DY_MAXL + 2];
static int dy_init = 0;

static void dy_build(void)
{
    int r, h;
    for (r = 0; r <= DY_MAXL + 1; r++)
        for (h = 0; h <= DY_MAXL + 1; h++)
            dy_f[r][h] = 0;
    dy_f[0][0] = 1;
    for (r = 1; r <= DY_MAXL; r++) {
        for (h = 0; h <= DY_MAXL; h++) {
            uint64_t v = dy_f[r - 1][h + 1];
            if (h > 0)
                v += dy_f[r - 1][h - 1];
            dy_f[r][h] = v;
        }
    }
    dy_init = 1;
}

seq_t a(idx_t n)
{
    if (!dy_init)
        dy_build();

    uint64_t idx = (uint64_t)n;
    int k = 0;
    while (2 * k <= DY_MAXL && idx >= dy_f[2 * k][0]) {
        idx -= dy_f[2 * k][0];
        k++;
    }
    if (k == 0)
        return (seq_t)0;

    int L = 2 * k;
    int h = 0;
    seq_t rev = 0;
    for (int i = 0; i < L; i++) {
        int r = L - i - 1;
        int bit;
        if (h > 0) {
            uint64_t c0 = dy_f[r][h - 1];
            if (idx < c0) {
                bit = 0;
                h--;
            } else {
                idx -= c0;
                bit = 1;
                h++;
            }
        } else {
            bit = 1;
            h++;
        }
        if (bit)
            rev |= ((seq_t)1 << i);
    }
    return rev;
}
