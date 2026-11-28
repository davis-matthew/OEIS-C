/*
 * A284913  Positions of 0 in A284912; complement of A284914.
 * https://oeis.org/A284913
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in A284912 (fixed point of 0->01,
 *            1->1010); computed by generating a prefix of length 2n+2, since
 *            2n - a(n) is in {0,1}
 * Range:     u8 n <= 127, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    idx_t L = 2 * n + 2;
    char *buf = (char *)malloc((size_t)(L + 8));
    if (!buf)
        return (seq_t)0;
    buf[0] = 0;
    buf[1] = 1;
    idx_t len = 2, j = 1;
    while (len < L) {
        if (buf[j] == 0) {
            buf[len++] = 0;
            buf[len++] = 1;
        } else {
            buf[len++] = 1;
            buf[len++] = 0;
            buf[len++] = 1;
            buf[len++] = 0;
        }
        j++;
    }
    idx_t cnt = 0, res = 0;
    for (idx_t i = 0; i < len; i++) {
        if (!buf[i]) {
            cnt++;
            if (cnt == n) {
                res = i + 1;
                break;
            }
        }
    }
    free(buf);
    return (seq_t)res;
}
