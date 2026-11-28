/*
 * A360413  Irregular table T(n, k), n >= 0, k = 1..A002487(n+1), read by
 *          rows; the n-th row lists the numbers k such that A065361(k) = n.
 * https://oeis.org/A360413
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, tabf
 * Formula:   flat table T(n,k): row r lists, in increasing order, the k with
 *            A065361(k) = r (row length A002487(r+1)); code enumerates
 *            ternary digit strings d_i in {0,1,2} with Sum d_i*2^i = r and
 *            sorts them
 * Range:     u8 n <= 173, u16 n <= 9841, u32 n <= 9841, u64 n <= 9841,
 *            u128 n <= 9841, big any n
 * Validated: full, pass, 9842 terms through n = 9841 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static idx_t T360413_stern(idx_t m) {
    idx_t x = 1, y = 0;
    while (m > 0) {
        if (m & 1) y += x; else x += y;
        m >>= 1;
    }
    return y;
}

static void T360413_gen(idx_t r, seq_t p3, seq_t cur, seq_t *out, size_t *cnt) {
    if (r == 0) {
        out[*cnt] = cur;
        (*cnt)++;
        return;
    }
    for (idx_t d = 0; d <= 2; d++) {
        if (d <= r && ((r - d) % 2) == 0) {
            T360413_gen((r - d) / 2, p3 * 3, cur + (seq_t)d * p3, out, cnt);
        }
    }
}

seq_t a(idx_t n) {
    idx_t r = 0;
    idx_t len = T360413_stern(1);
    while (n >= len) {
        n -= len;
        r++;
        len = T360413_stern(r + 1);
    }
    seq_t *buf = mem_new(seq_t, (size_t)len + 1);
    size_t cnt = 0;
    T360413_gen(r, (seq_t)1, (seq_t)0, buf, &cnt);
    for (size_t i = 1; i < cnt; i++) {
        seq_t v = buf[i];
        size_t j = i;
        while (j > 0 && buf[j - 1] > v) {
            buf[j] = buf[j - 1];
            j--;
        }
        buf[j] = v;
    }
    seq_t res = buf[(size_t)n];
    mem_free(buf);
    return res;
}
