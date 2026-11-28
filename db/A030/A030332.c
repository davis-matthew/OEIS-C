/*
 * A030332  Position of n-th 0 in A003137.
 * https://oeis.org/A030332
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in the base-3 Champernowne string
 *            A003137; computed by counting zeros per digit-length block and
 *            descending digit by digit
 * Range:     u8 n <= 65, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t P[80];
    P[0] = 1;
    for (int i = 1; i < 80; i++) P[i] = P[i - 1] * 3;

    seq_t z = (seq_t)n;
    seq_t pos = 0;
    int d = 1;
    for (;; d++) {
        seq_t cnt = 0;
        if (d >= 2) cnt = (seq_t)2 * (seq_t)(d - 1) * P[d - 2];
        if (z <= cnt) break;
        z -= cnt;
        pos += (seq_t)2 * (seq_t)d * P[d - 1];
    }

    int dig[80];
    seq_t zp = 0;
    seq_t m = 0;
    for (int k = 0; k < d; k++) {
        int rem = d - k - 1;
        for (int c = (k == 0 ? 1 : 0); c <= 2; c++) {
            seq_t zn = zp + (c == 0 ? 1 : 0);
            seq_t cnt = zn * P[rem];
            if (rem > 0) cnt += (seq_t)rem * P[rem - 1];
            if (z <= cnt || c == 2) {
                dig[k] = c;
                zp = zn;
                m = m * 3 + (seq_t)c;
                break;
            }
            z -= cnt;
        }
    }

    /* z is now the index of the zero within m */
    int idx = 0;
    seq_t zc = 0;
    for (int k = 0; k < d; k++) {
        if (dig[k] == 0) {
            zc++;
            if (zc == z) { idx = k + 1; break; }
        }
    }

    return pos + (m - P[d - 1]) * (seq_t)d + (seq_t)idx;
}
