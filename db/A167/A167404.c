/*
 * A167404  Complete lower trim array of the Wythoff fractal sequence,
 *          A003603, read by descending antidiagonals.
 * https://oeis.org/A167404
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,c) = A003603(m) - (r-1), where m is the index of the c-th
 *            term of A003603 with value >= r; a(n) reads T by descending
 *            antidiagonals (row 1 first, then down-left)
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static uint64_t A167404_w(uint64_t n) {
    uint64_t F[100];
    int k, top, idx[100], cnt = 0, L, i;
    uint64_t rem = n, x = 0;
    unsigned __int128 y, s;
    F[0] = 0; F[1] = 1; F[2] = 1;
    top = 2;
    while (top < 93 && F[top] + F[top - 1] <= n) {
        F[top + 1] = F[top] + F[top - 1];
        top++;
    }
    for (k = top; k >= 2 && rem > 0; k--) {
        if (F[k] <= rem) {
            rem -= F[k];
            idx[cnt++] = k;
            k--;
        }
    }
    L = idx[cnt - 1];
    for (i = 0; i < cnt; i++) x += F[idx[i] - (L - 1)];
    y = (unsigned __int128)x + 1;
    s = isqrt_u128(5 * y * y);
    return (uint64_t)((s - y) / 2);
}

seq_t a(idx_t n) {
    uint64_t nn = (uint64_t)n;
    uint64_t d = (uint64_t)isqrt_u128((unsigned __int128)2 * nn);
    uint64_t p, r, c, m, cntv = 0, v;
    if (d < 1) d = 1;
    while (d * (d + 1) / 2 < nn) d++;
    while (d > 1 && d * (d - 1) / 2 >= nn) d--;
    p = nn - d * (d - 1) / 2;
    r = p;
    c = d + 1 - p;
    for (m = 1;; m++) {
        v = A167404_w(m);
        if (v >= r) {
            cntv++;
            if (cntv == c) break;
        }
    }
    return (seq_t)(v - (r - 1));
}
