/*
 * A220424  Triangle read by rows: A007651 expanded into single digits.
 * https://oeis.org/A220424
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, tabf
 * Formula:   Row r of the triangle is the decimal digits of A007651(r), which
 *            has A005341(r) digits. A007651(1) = 1, and A007651(r+1) is the
 *            run-length description of A007651(r), written as digit then
 *            count. The code generates these rows and indexes into the
 *            concatenation
 * Range:     u8 n <= 4959, u16 n <= 4959, u32 n <= 4959, u64 n <= 4959,
 *            u128 n <= 4959, big any n
 * Validated: full, pass, 4959 terms through n = 4959 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n) {
    size_t len = 1;
    char *cur = (char *)malloc(2);
    cur[0] = '1';
    idx_t pos = n;
    while (pos > (idx_t)len) {
        pos -= (idx_t)len;
        char *nx = (char *)malloc(len * 2 + 16);
        size_t ol = 0, j = 0;
        while (j < len) {
            size_t r = 1;
            while (j + r < len && cur[j + r] == cur[j]) r++;
            nx[ol++] = cur[j];
            char d[24];
            int nd = 0;
            size_t t = r;
            while (t > 0) { d[nd++] = (char)('0' + t % 10); t /= 10; }
            while (nd > 0) nx[ol++] = d[--nd];
            j += r;
        }
        free(cur);
        cur = nx;
        len = ol;
    }
    seq_t res = (seq_t)(cur[pos - 1] - '0');
    free(cur);
    return res;
}
