/*
 * A163543  The relative direction (0=straight ahead, 1=turn right, 2=turn
 *          left) taken by the type I Hilbert's Hamiltonian walk A163359 at
 *          the step n.
 * https://oeis.org/A163543
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A163241((A163541(n+1)-A163541(n)) modulo 4)
 * Range:     u8 n <= 4096, u16 n <= 4096, u32 n <= 4096, u64 n <= 4096,
 *            u128 n <= 4096, big any n
 * Validated: full, pass, 4096 terms through n = 4096 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static void A163541_hilbert_xy(idx_t d, idx_t *x, idx_t *y)
{
    idx_t t = d;
    idx_t rx, ry;
    idx_t s = 1;

    *x = *y = 0;

    for (s = 1; s < (((idx_t)1) << 32); s <<= 1) {
        rx = (t >> 1) & 1;
        ry = (t ^ rx) & 1;

        if (ry == 0) {
            if (rx == 1) {
                *x = s - 1 - *x;
                *y = s - 1 - *y;
            }
            idx_t tmp = *x;
            *x = *y;
            *y = tmp;
        }

        *x += s * rx;
        *y += s * ry;

        t >>= 2;
    }
}

static int A163541_a(idx_t n)
{
    if (n < 1) return 0;

    idx_t idx = n - 1;
    idx_t x0, y0, x1, y1;

    A163541_hilbert_xy(idx,   &x0, &y0);
    A163541_hilbert_xy(idx+1, &x1, &y1);

    long long dx = (long long)x1 - (long long)x0;
    long long dy = (long long)y1 - (long long)y0;

    int dir_norm;
    if (dx ==  1 && dy ==  0) dir_norm = 0;
    else if (dx ==  0 && dy == -1) dir_norm = 1;
    else if (dx == -1 && dy ==  0) dir_norm = 2;
    else if (dx ==  0 && dy ==  1) dir_norm = 3;
    else dir_norm = 0;

    return (dir_norm + 1) & 3;
}

seq_t a(idx_t n)
{
    int d0 = A163541_a(n);
    int d1 = A163541_a(n + 1);
    int diff = (d1 - d0 + 4) & 3;
    /* A163241: swap base-4 digits 2 <-> 3 */
    if (diff == 2) diff = 3;
    else if (diff == 3) diff = 2;
    return (seq_t)diff;
}
