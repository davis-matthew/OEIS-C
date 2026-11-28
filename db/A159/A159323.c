/*
 * A159323  Triangle read by rows: T(n,k) = A129178(n,k) * (n*(n-1)/2 - k).
 * https://oeis.org/A159323
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A129178(n,k) * (n*(n-1)/2 - k), read by rows;
 *            A129178(n,.) are the coefficients of P[n](t), with P[2]=2,
 *            P[n]=P[n-1]*(2+t+...+t^(n-2)); rows 0 and 1 are 0
 * Range:     u8 n <= 15, u16 n <= 48, u32 n <= 248, u64 n <= 1213,
 *            u128 n <= 5685, big any n
 * Validated: full, pass, 19651 terms through n = 19650 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0, acc = 0;
    while (1) {
        idx_t len = (r < 2) ? 1 : 1 + (r - 1) * (r - 2) / 2;
        if (acc + len > n) break;
        acc += len;
        ++r;
    }
    size_t k = (size_t)(n - acc);
    if (r < 2) return (seq_t)0;
    if (r == 2) return (seq_t)2;

    seq_t *prev = mem_new(seq_t, 1);
    prev[0] = (seq_t)2;
    size_t len_prev = 1;

    for (idx_t row = 3; row <= r; ++row) {
        size_t deg = (size_t)(row - 2);
        size_t new_len = len_prev + deg;
        seq_t *cur = mem_new(seq_t, new_len);
        seq_t w = 0;
        for (size_t i = 0; i < new_len; ++i) {
            if (i >= 1 && i - 1 < len_prev) w += prev[i - 1];
            if (i >= deg + 1 && i - deg - 1 < len_prev) w -= prev[i - deg - 1];
            seq_t v = w;
            if (i < len_prev) v += prev[i] * (seq_t)2;
            cur[i] = v;
        }
        mem_free(prev);
        prev = cur;
        len_prev = new_len;
    }

    seq_t coef = prev[k];
    mem_free(prev);
    seq_t weight = (seq_t)r * ((seq_t)r - 1) / 2 - (seq_t)k;
    return coef * weight;
}
