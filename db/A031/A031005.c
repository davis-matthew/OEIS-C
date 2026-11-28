/*
 * A031005  Position of n-th 6 in A030998.
 * https://oeis.org/A031005
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (index, offset 0) of the n-th 6 in A030998
 *            (base-7 Champernowne digits of 0,1,2,...); computed by counting
 *            6s per digit-length block, then digit-by-digit descent
 * Range:     u8 n <= 28, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t pw[24];
    pw[0] = 1;
    for (int i = 1; i < 23; i++) pw[i] = pw[i - 1] * 7;

    idx_t r = n;
    idx_t start = 1;   /* index of first digit of the d-digit block */
    int d = 1;
    for (;;) {
        idx_t p7 = pw[d - 1];
        idx_t cnt = p7 + (d >= 2 ? (idx_t)(d - 1) * 6 * pw[d - 2] : 0);
        if (r <= cnt) break;
        r -= cnt;
        start += 6 * p7 * (idx_t)d;
        d++;
    }

    int digs[24];
    idx_t p = 0;
    for (int pos = 0; pos < d; pos++) {
        int m = d - 1 - pos;
        idx_t pm = pw[m];
        idx_t pm1 = m ? (idx_t)m * pw[m - 1] : 0;
        int c = (pos == 0) ? 1 : 0;
        for (; c <= 6; c++) {
            idx_t np = p + (c == 6 ? 1 : 0);
            idx_t cnt = np * pm + pm1;
            if (r <= cnt) { p = np; break; }
            r -= cnt;
        }
        digs[pos] = c;
    }

    idx_t number = 0;
    for (int i = 0; i < d; i++) number = number * 7 + (idx_t)digs[i];

    int where = 0;
    idx_t k = r;
    for (int i = 0; i < d; i++) {
        if (digs[i] == 6) {
            k--;
            if (k == 0) { where = i; break; }
        }
    }

    idx_t idx = number - pw[d - 1];
    idx_t res = start + idx * (idx_t)d + (idx_t)where;
    return (seq_t)res;
}
