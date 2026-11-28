/*
 * A279104  Irregular triangle read by rows in which the n-th row lists the
 *          number of legs in the parts of the symmetric representation of
 *          sigma(n).
 * https://oeis.org/A279104
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   row n of A279104 lists the legs of the parts of the symmetric
 *            representation of sigma(n). Take the maximal blocks of nonzero
 *            entries in row n of A249223, where the entries are T(n,k) =
 *            Sum_{j=1..k} (-1)^(j+1)*A237048(n,j). A block that does not
 *            reach the end of the row is a part with legs = block...
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 104 terms through n = 104 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static idx_t A279104_buf[100000];

static void A279104_row(idx_t r, idx_t *nb, idx_t *mid)
{
    idx_t m = 0;
    while ((m + 1) * (m + 2) / 2 <= r) m++;
    long long s = 0;
    idx_t start = 0, cnt = 0;
    int inblock = 0;
    for (idx_t j = 1; j <= m; j++) {
        idx_t st = j * (j + 1) / 2;
        if (r >= st && (r - st) % j == 0) {
            if (j & 1) s++; else s--;
        }
        if (s != 0) {
            if (!inblock) { inblock = 1; start = j; }
        } else if (inblock) {
            A279104_buf[cnt++] = j - start;
            inblock = 0;
        }
    }
    *nb = cnt;
    *mid = inblock ? 2 * (m - start + 1) : 0;
}

seq_t a(idx_t n)
{
    idx_t r = 0, cum = 0;
    for (;;) {
        r++;
        idx_t nb, mid;
        A279104_row(r, &nb, &mid);
        idx_t total = 2 * nb + (mid ? 1 : 0);
        if (cum + total >= n) {
            idx_t k = n - cum;
            if (k <= nb) return (seq_t)A279104_buf[k - 1];
            if (mid && k == nb + 1) return (seq_t)mid;
            idx_t kk = total + 1 - k;
            return (seq_t)A279104_buf[kk - 1];
        }
        cum += total;
    }
}
