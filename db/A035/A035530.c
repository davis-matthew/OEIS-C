/*
 * A035530  Binomial transform of A003603.
 * https://oeis.org/A035530
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} binomial(n,k)*A003603(k+1), where A003603(m)
 *            = row of the Wythoff array containing m
 * Range:     u8 n <= 7, u16 n <= 14, u32 n <= 28, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 28 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static uint64_t A003603_a(uint64_t n) {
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
    seq_t c = 1, sum = 0;
    idx_t k;
    for (k = 0; k <= n; k++) {
        sum += c * (seq_t)A003603_a((uint64_t)k + 1);
        c = c * (seq_t)(n - k) / (seq_t)(k + 1);
    }
    return sum;
}
