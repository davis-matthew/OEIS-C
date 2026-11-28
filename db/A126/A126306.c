/*
 * A126306  a(n) = number of double-rises (UU-subsequences) in the n-th Dyck
 *          path encoded by A014486(n).
 * https://oeis.org/A126306
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000120(A048735(A014486(n))) = popcount(w & (w>>1)),
 *            where w = A014486(n) is the n-th Dyck word, found by
 *            ballot-number unranking
 * Range:     u8 n <= 36, u16 n <= 101, u32 n <= 101, u64 n <= 101,
 *            u128 n <= 101, big any n
 * Validated: partial, pass, 102 terms through n = 101 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 A126306_u128;

#define A126306_M 76

static A126306_u128 A126306_f[A126306_M + 1][A126306_M + 2];
static int A126306_ready = 0;

static void A126306_init(void)
{
    int m, h;
    if (A126306_ready) return;
    for (m = 0; m <= A126306_M; m++)
        for (h = 0; h <= A126306_M + 1; h++)
            A126306_f[m][h] = 0;
    A126306_f[0][0] = 1;
    for (m = 1; m <= A126306_M; m++) {
        for (h = 0; h <= A126306_M; h++) {
            A126306_u128 v = A126306_f[m - 1][h + 1];
            if (h > 0) v += A126306_f[m - 1][h - 1];
            A126306_f[m][h] = v;
        }
    }
    A126306_ready = 1;
}

seq_t a(idx_t n)
{
    A126306_u128 r;
    int k, pos, h, L;
    seq_t w, p, c;

    if (n == 0) return (seq_t)0;
    A126306_init();

    r = (A126306_u128)(n - 1);
    k = 1;
    while (k < 37 && r >= A126306_f[2 * k][0]) {
        r -= A126306_f[2 * k][0];
        k++;
    }

    L = 2 * k;
    w = 0;
    h = 0;
    for (pos = 0; pos < L; pos++) {
        int m = L - pos - 1;
        int placed_zero = 0;
        if (h > 0) {
            A126306_u128 cnt = A126306_f[m][h - 1];
            if (r < cnt) placed_zero = 1;
            else r -= cnt;
        }
        w <<= 1;
        if (placed_zero) {
            h--;
        } else {
            w |= 1;
            h++;
        }
    }

    p = w & (w >> 1);
    c = 0;
    while (p) {
        p &= p - 1;
        ++c;
    }
    return c;
}
