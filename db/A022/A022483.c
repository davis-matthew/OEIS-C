/*
 * A022483  Length of n-th term of A022482.
 * https://oeis.org/A022483
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of digits of A022482(n), where A022482(1) = 2 and
 *            A022482(k+1) describes A022482(k) read from the right (run
 *            count, then digit)
 * Range:     u8 n <= 17, u16 n <= 37, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n)
{
    size_t len = 1;
    char *prev = (char *)malloc(2);
    char *curr;
    idx_t i;
    if (!prev) return 0;
    prev[0] = '2';
    prev[1] = '\0';
    for (i = 2; i <= n; ++i) {
        size_t out = 0, pos = len;
        curr = (char *)malloc(2 * len + 8);
        if (!curr) { free(prev); return 0; }
        while (pos > 0) {
            char d = prev[pos - 1];
            size_t cnt = 0;
            char tmp[24];
            int t = 0;
            while (pos > 0 && prev[pos - 1] == d) { cnt++; pos--; }
            while (cnt) { tmp[t++] = (char)('0' + cnt % 10); cnt /= 10; }
            while (t) curr[out++] = tmp[--t];
            curr[out++] = d;
        }
        curr[out] = '\0';
        free(prev);
        prev = curr;
        len = out;
    }
    free(prev);
    return (seq_t)len;
}
