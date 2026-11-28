/*
 * A167237  Lower trim of the Wythoff fractal sequence, A003603.
 * https://oeis.org/A167237
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(m) = A003603(k) - 1, where k is the m-th positive integer that
 *            is not a Fibonacci number (k = 4, 6, 7, 9, ...). The code finds
 *            k, then takes the Wythoff-array row of k via its Zeckendorf form
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static uint64_t A003603_row(uint64_t n) {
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
    uint64_t F[100];
    uint64_t k = (uint64_t)n;
    int i;
    F[1] = 1; F[2] = 1;
    for (i = 3; i < 93; i++) F[i] = F[i - 1] + F[i - 2];
    /* skip Fibonacci numbers 1,2,3,5,8,... */
    for (i = 2; i < 93; i++) {
        if (F[i] <= k) k++;
        else break;
    }
    return (seq_t)(A003603_row(k) - 1);
}
