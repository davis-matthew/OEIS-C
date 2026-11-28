/*
 * A371266  Inverse permutation to A371265.
 * https://oeis.org/A371266
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = index p with A371265(p) = n (inverse permutation);
 *            computed by reading the balanced-ternary runs of n to get the
 *            row, then ranking within the row
 * Range:     u8 n <= 158, u16 n <= 9841, u32 n <= 9841, u64 n <= 9841,
 *            u128 n <= 9841, big any n
 * Validated: full, pass, 9842 terms through n = 9841 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    if (n == 0) return 0;
    seq_t m = (seq_t)n;
    int dg[300];
    int D = 0;
    while (m != 0) {
        int r = (int)(m % 3);
        if (r == 0) { dg[D++] = 0; m = m / 3; }
        else if (r == 1) { dg[D++] = 1; m = (m - 1) / 3; }
        else { dg[D++] = -1; m = (m + 1) / 3; }
    }
    /* reverse to MSB first */
    for (int i = 0; i < D / 2; ++i) {
        int t = dg[i]; dg[i] = dg[D - 1 - i]; dg[D - 1 - i] = t;
    }
    /* bits of row index: run lengths of digits, bits alternate 1,0,1,... */
    int bits[300];
    int rb = 0;
    int runIdx = 0;
    for (int i = 0; i < D; ++i) {
        if (i > 0 && dg[i] != dg[i - 1]) runIdx++;
        bits[i] = (runIdx % 2 == 0) ? 1 : 0;
    }
    (void)rb;
    /* runs of prefix bits[0..i] */
    int runs[300];
    for (int i = 0; i < D; ++i) {
        if (i == 0) runs[i] = 1;
        else runs[i] = runs[i - 1] + (bits[i] != bits[i - 1] ? 1 : 0);
    }
    /* offset = 1 + sum_{l=0}^{D-2} 3^l + sum over i */
    seq_t offset = 1;
    {
        seq_t p = 1;
        for (int l = 0; l <= D - 2; ++l) { offset += p; p = p * 3; }
    }
    {
        seq_t pw = 1; /* 3^(D-1-i) */
        for (int i = D - 1; i >= 1; --i) {
            if (bits[i] == 1) {
                int rr = runs[i - 1] + (bits[i - 1] == 1 ? 1 : 0);
                seq_t w = 1;
                for (int t = 1; t < rr; ++t) w = w * 2;
                offset += w * pw;
            }
            pw = pw * 3;
        }
    }
    /* rank within row: first digit of each run (after the first) gives a bit */
    seq_t j = 0;
    int prev = dg[0];
    for (int i = 1; i < D; ++i) {
        if (dg[i] != dg[i - 1]) {
            int d = dg[i];
            int hi;
            if (prev == -1) hi = 1;
            else if (prev == 0) hi = 1;
            else hi = 0;
            j = j * 2 + (d == hi ? 1 : 0);
            prev = d;
        }
    }
    return offset + j;
}
